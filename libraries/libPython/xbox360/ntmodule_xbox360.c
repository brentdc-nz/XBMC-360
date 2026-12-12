/*
 * 'nt' module for Xbox 360 - the low level interface to the file system.
 *
 * Python 3's _frozen_importlib requires either 'posix' or 'nt' as a builtin
 * module and calls stat(), getcwd() and listdir() on it; os.py then does
 * "from nt import *". The results therefore have to match the real module:
 * stat() has to return an os.stat_result (not a plain tuple) and listdir()
 * has to really enumerate the directory, or nothing can be imported from disk.
 */

#include "Python.h"
#include "structseq.h"
#include <xtl.h>
#include <direct.h>
#include <fcntl.h>
#include <io.h>
#include <malloc.h>
#include <math.h>
#include <string.h>
#include <errno.h>

/* winerror.h is not pulled in by xtl.h */
#ifndef ERROR_FILE_NOT_FOUND
#define ERROR_FILE_NOT_FOUND             2L
#endif
#ifndef ERROR_PATH_NOT_FOUND
#define ERROR_PATH_NOT_FOUND             3L
#endif
#ifndef ERROR_ACCESS_DENIED
#define ERROR_ACCESS_DENIED              5L
#endif
#ifndef ERROR_NO_MORE_FILES
#define ERROR_NO_MORE_FILES              18L
#endif
#ifndef ERROR_ALREADY_EXISTS
#define ERROR_ALREADY_EXISTS             183L
#endif

/* ====================================================================== */
/* stat_result                                                             */
/* ====================================================================== */

static PyTypeObject StatResultType;

static PyStructSequence_Field stat_result_fields[] = {
    {"st_mode",    "protection bits"},
    {"st_ino",     "inode"},
    {"st_dev",     "device"},
    {"st_nlink",   "number of hard links"},
    {"st_uid",     "user ID of owner"},
    {"st_gid",     "group ID of owner"},
    {"st_size",    "total size, in bytes"},
    /* Replaced with PyStructSequence_UnnamedField in PyInit_nt() */
    {NULL,         "integer time of last access"},
    {NULL,         "integer time of last modification"},
    {NULL,         "integer time of last change"},
    {"st_atime",   "time of last access"},
    {"st_mtime",   "time of last modification"},
    {"st_ctime",   "time of last change"},
    {0}
};

static PyStructSequence_Desc stat_result_desc = {
    "os.stat_result",
    "stat_result: Result from stat or lstat.\n\n"
    "This object may be accessed either as a tuple of\n"
    "  (mode, ino, dev, nlink, uid, gid, size, atime, mtime, ctime)\n"
    "or via the attributes st_mode, st_ino, st_dev, st_nlink, st_uid, and so on.",
    stat_result_fields,
    10
};

/* Seconds between 1601-01-01 (FILETIME epoch) and 1970-01-01 (Unix epoch) */
#define SEC_1970_TO_1601  11644473600ULL

/* Every item has to be set exactly once on a fresh struct-sequence, so a
   failed conversion is only reported afterwards through PyErr_Occurred() */
static void
set_stat_item(PyObject *v, int i, PyObject *item)
{
    if (item != NULL)
        PyStructSequence_SET_ITEM(v, i, item);
}

/* Like fill_time() in posixmodule.c: index gets the whole seconds, index+3
   the float time (importlib compares st_mtime to notice changed directories) */
static void
set_stat_time(PyObject *v, int index, const FILETIME *ft)
{
    unsigned long long ticks;
    double seconds;

    ticks = ((unsigned long long)ft->dwHighDateTime << 32) | ft->dwLowDateTime;
    /* 100ns ticks */
    seconds = ((double)ticks / 10000000.0) - (double)SEC_1970_TO_1601;
    set_stat_item(v, index, PyLong_FromDouble(floor(seconds)));
    set_stat_item(v, index + 3, PyFloat_FromDouble(seconds));
}

static PyObject *
stat_result_from_filedata(DWORD attrs,
                          const FILETIME *atime, const FILETIME *mtime,
                          const FILETIME *ctime,
                          DWORD size_high, DWORD size_low)
{
    PyObject *v;
    unsigned int mode;

    v = PyStructSequence_New(&StatResultType);
    if (v == NULL)
        return NULL;

    /* st_mode: 0x4000 (S_IFDIR) for dirs, 0x8000 (S_IFREG) for files */
    mode = (attrs & FILE_ATTRIBUTE_DIRECTORY) ? 0x4000 | 0x1FF : 0x8000 | 0x1FF;
    if (attrs & FILE_ATTRIBUTE_READONLY)
        mode &= ~(unsigned int)0x92;    /* strip S_IWUSR|S_IWGRP|S_IWOTH */

    set_stat_item(v, 0, PyLong_FromLong((long)mode));
    set_stat_item(v, 1, PyLong_FromUnsignedLong(0UL));           /* st_ino */
    set_stat_item(v, 2, PyLong_FromUnsignedLong(0UL));           /* st_dev */
    set_stat_item(v, 3, PyLong_FromUnsignedLong(1UL));           /* st_nlink */
    set_stat_item(v, 4, PyLong_FromUnsignedLong(0UL));           /* st_uid */
    set_stat_item(v, 5, PyLong_FromUnsignedLong(0UL));           /* st_gid */
    set_stat_item(v, 6, PyLong_FromUnsignedLongLong(
                      ((unsigned long long)size_high << 32) | size_low));
    set_stat_time(v, 7, atime);
    set_stat_time(v, 8, mtime);
    set_stat_time(v, 9, ctime);

    if (PyErr_Occurred()) {
        Py_DECREF(v);
        return NULL;
    }
    return v;
}

/* ====================================================================== */
/* Error and argument helpers                                              */
/* ====================================================================== */

/* Turn GetLastError() into an OSError subclass, like the real nt module does.
   importlib, genericpath and linecache all catch OSError (or FileNotFoundError),
   so raising anything else breaks them. */
static PyObject *
set_error_from_win32(DWORD code, const char *filename)
{
    PyObject *exc;
    int err;

    switch (code) {
    case ERROR_FILE_NOT_FOUND:
    case ERROR_PATH_NOT_FOUND:
        err = ENOENT;
        exc = PyExc_FileNotFoundError;
        break;
    case ERROR_ACCESS_DENIED:
        err = EACCES;
        exc = PyExc_PermissionError;
        break;
    case ERROR_ALREADY_EXISTS:
        err = EEXIST;
        exc = PyExc_FileExistsError;
        break;
    default:
        err = EINVAL;
        exc = PyExc_OSError;
        break;
    }
    errno = err;
    return PyErr_SetFromErrnoWithFilename(exc, filename);
}

/* Accept a str or bytes path, encoded with the file system encoding (utf-8).
   Returns a new reference, or NULL with an exception set. */
static PyObject *
path_to_bytes(PyObject *arg, const char *func)
{
    PyObject *bytes;

    if (PyBytes_Check(arg)) {
        Py_INCREF(arg);
        return arg;
    }
    if (!PyUnicode_Check(arg)) {
        PyErr_Format(PyExc_TypeError,
                     "%s: path should be string or bytes, not %.200s",
                     func, Py_TYPE(arg)->tp_name);
        return NULL;
    }
    bytes = PyUnicode_EncodeFSDefault(arg);
    if (bytes != NULL && strlen(PyBytes_AS_STRING(bytes)) != (size_t)PyBytes_GET_SIZE(bytes)) {
        Py_DECREF(bytes);
        PyErr_SetString(PyExc_TypeError, "embedded NUL character");
        return NULL;
    }
    return bytes;
}

/* Copy a path argument into a fixed buffer and report over-long paths the
   same way the real nt module does (a plain ValueError) */
static int
path_to_buffer(PyObject *arg, const char *func, char *buf, size_t buf_size)
{
    PyObject *bytes;
    int ok = 1;

    bytes = path_to_bytes(arg, func);
    if (bytes == NULL)
        return 0;
    if ((size_t)PyBytes_GET_SIZE(bytes) >= buf_size) {
        PyErr_Format(PyExc_ValueError, "%s: path too long", func);
        ok = 0;
    }
    else {
        memcpy(buf, PyBytes_AS_STRING(bytes), PyBytes_GET_SIZE(bytes) + 1);
    }
    Py_DECREF(bytes);
    return ok;
}

/* ====================================================================== */
/* stat / lstat                                                            */
/* ====================================================================== */

static int dir_fd_unsupported(PyObject *dir_fd);

static PyObject *
do_stat(PyObject *args, const char *func)
{
    PyObject *result;
    PyObject *path_arg;
    WIN32_FILE_ATTRIBUTE_DATA info;
    char path[MAX_PATH];

    if (!PyArg_ParseTuple(args, "O", &path_arg))
        return NULL;
    if (!path_to_buffer(path_arg, func, path, sizeof(path)))
        return NULL;

    /* One call gives attributes, size and all three times. Trailing
       backslashes make it fail, so paths are handed over as given. */
    if (!GetFileAttributesExA(path, GetFileExInfoStandard, &info))
        return set_error_from_win32(GetLastError(), path);

    result = stat_result_from_filedata(info.dwFileAttributes,
                                       &info.ftLastAccessTime,
                                       &info.ftLastWriteTime,
                                       &info.ftCreationTime,
                                       info.nFileSizeHigh,
                                       info.nFileSizeLow);
    return result;
}

static PyObject *
nt_stat(PyObject *self, PyObject *args, PyObject *kwds)
{
    static char *kwlist[] = {"path", "dir_fd", "follow_symlinks", NULL};
    PyObject *path;
    PyObject *dir_fd = NULL;
    int follow_symlinks = 1;

    if (!PyArg_ParseTupleAndKeywords(args, kwds, "O|Oi", kwlist,
                                     &path, &dir_fd, &follow_symlinks))
        return NULL;
    /* No directory-relative access, and no symlinks to not follow, on the
       Xbox 360 file systems */
    if (dir_fd_unsupported(dir_fd))
        return NULL;
    return do_stat(args, "stat");
}

static PyObject *
nt_lstat(PyObject *self, PyObject *args)
{
    return do_stat(args, "lstat");
}

/* The Microsoft CRT aborts the process through its invalid parameter handler
   when _get_osfhandle() is given a descriptor that is out of range or not
   open, and offers no supported way to ask. Emulate its internal check, the
   same way _PyVerify_fd() in posixmodule.c does: look the descriptor up in
   the CRT's ioinfo table and test the FOPEN flag. */
typedef struct {
    intptr_t osfhnd;
    char osfile;
} my_ioinfo;

/* Only reachable through the C runtime's own table. The Xbox 360 links the
   static CRT, where it is a plain external; against the DLL CRT it has to be
   imported. */
#ifdef _DLL
extern __declspec(dllimport) char *__pioinfo[];
#else
extern char *__pioinfo[];
#endif
#define IOINFO_L2E          5
#define IOINFO_ARRAY_ELTS   (1 << IOINFO_L2E)
#define IOINFO_ARRAYS       64
#define FOPEN               0x01

static int
fd_is_open(int fd)
{
    const int i1 = fd >> IOINFO_L2E;
    const int i2 = fd & ((1 << IOINFO_L2E) - 1);
    static size_t sizeof_ioinfo = 0;
    my_ioinfo *info;

    /* The real size of the CRT's ioinfo struct is only known at runtime */
    if (sizeof_ioinfo == 0 && __pioinfo[0] != NULL)
        sizeof_ioinfo = _msize(__pioinfo[0]) / IOINFO_ARRAY_ELTS;
    if (sizeof_ioinfo == 0)
        return 0;

    if (i1 < 0 || i1 >= IOINFO_ARRAYS || __pioinfo[i1] == NULL)
        return 0;
    info = (my_ioinfo*)(__pioinfo[i1] + (size_t)i2 * sizeof_ioinfo);
    return (info->osfile & FOPEN) != 0;
}

static PyObject *
bad_fd(void)
{
    errno = EBADF;
    return PyErr_SetFromErrno(PyExc_OSError);
}

/* dir_fd is accepted for signature compatibility only: there is no
   directory-relative access on the Xbox 360, and silently ignoring it could
   act on the wrong file. Returns 1 with NotImplementedError set. */
static int
dir_fd_unsupported(PyObject *dir_fd)
{
    if (dir_fd == NULL || dir_fd == Py_None)
        return 0;
    PyErr_SetString(PyExc_NotImplementedError,
                    "dir_fd is not supported on Xbox 360");
    return 1;
}

static PyObject *
nt_fstat(PyObject *self, PyObject *args)
{
    BY_HANDLE_FILE_INFORMATION info;
    PyObject *result;
    intptr_t handle;
    int fd;

    if (!PyArg_ParseTuple(args, "i:fstat", &fd))
        return NULL;
    if (!fd_is_open(fd))
        return bad_fd();

    /* _io opens files with _wopen(), so the fd maps to a real handle */
    handle = _get_osfhandle(fd);
    if (handle == -1) {
        errno = EBADF;
        return PyErr_SetFromErrno(PyExc_OSError);
    }
    
    if (!GetFileInformationByHandle((HANDLE)handle, &info))
        return set_error_from_win32(GetLastError(), "<fd>");

    result = stat_result_from_filedata(info.dwFileAttributes,
                                       &info.ftLastAccessTime,
                                       &info.ftLastWriteTime,
                                       &info.ftCreationTime,
                                       info.nFileSizeHigh,
                                       info.nFileSizeLow);
    return result;
}

/* ====================================================================== */
/* listdir                                                                 */
/* ====================================================================== */

static PyObject *
nt_listdir(PyObject *self, PyObject *args)
{
    PyObject *list = NULL;
    PyObject *name;
    PyObject *path_arg = NULL;
    WIN32_FIND_DATAA find;
    HANDLE hFind;
    char path[MAX_PATH];
    char pattern[MAX_PATH + 6];
    size_t len;

    if (!PyArg_ParseTuple(args, "|O:listdir", &path_arg))
        return NULL;
    if (path_arg == NULL)
        path[0] = '\0';
    else if (!path_to_buffer(path_arg, "listdir", path, sizeof(path)))
        return NULL;

    /* pattern is large enough for path plus the longest suffix ("\*.*") */
    strcpy(pattern, path);
    len = strlen(pattern);
    if (len == 0)
        strcpy(pattern, "*.*");
    else if (pattern[len - 1] == '\\' || pattern[len - 1] == '/')
        strcat(pattern, "*.*");
    else
        strcat(pattern, "\\*.*");

    hFind = FindFirstFileA(pattern, &find);
    if (hFind == INVALID_HANDLE_VALUE)
        return set_error_from_win32(GetLastError(), path);

    list = PyList_New(0);
    if (list == NULL) {
        FindClose(hFind);
        return NULL;
    }
    do {
        if (strcmp(find.cFileName, ".") == 0 || strcmp(find.cFileName, "..") == 0)
            continue;
        name = PyUnicode_DecodeFSDefaultAndSize(find.cFileName,
                                                strlen(find.cFileName));
        if (name == NULL || PyList_Append(list, name) < 0) {
            Py_XDECREF(name);
            Py_CLEAR(list);
            break;
        }
        Py_DECREF(name);
    } while (FindNextFileA(hFind, &find));
    FindClose(hFind);

    return list;
}

/* ====================================================================== */
/* getcwd                                                                  */
/* ====================================================================== */

static PyObject *
nt_getcwd(PyObject *self, PyObject *noargs)
{
    return PyUnicode_FromString("D:\\");
}

/* ====================================================================== */
/* urandom                                                                 */
/* ====================================================================== */

static PyObject *
nt_urandom(PyObject *self, PyObject *args)
{
    Py_ssize_t size;
    PyObject *bytes;
    unsigned char *buf;
    LARGE_INTEGER counter;
    unsigned int state;
    Py_ssize_t i;

    if (!PyArg_ParseTuple(args, "n:urandom", &size))
        return NULL;
    if (size < 0) {
        PyErr_SetString(PyExc_ValueError, "negative argument not allowed");
        return NULL;
    }

    bytes = PyBytes_FromStringAndSize(NULL, size);
    if (bytes == NULL)
        return NULL;

    buf = (unsigned char*)PyBytes_AS_STRING(bytes);
    QueryPerformanceCounter(&counter);
    state = (unsigned int)(counter.QuadPart);
    if (state == 0) state = 0xDEADBEEF;

    for (i = 0; i < size; i++) {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        buf[i] = (unsigned char)(state & 0xFF);
    }

    return bytes;
}

/* ====================================================================== */
/* fspath                                                                  */
/* ====================================================================== */

static PyObject *
nt_fspath(PyObject *self, PyObject *path)
{
    if (PyUnicode_Check(path) || PyBytes_Check(path)) {
        Py_INCREF(path);
        return path;
    }
    PyErr_Format(PyExc_TypeError,
                 "expected str or bytes, not %.200s",
                 Py_TYPE(path)->tp_name);
    return NULL;
}

/* Accept a str or bytes path and return it as a NUL terminated UTF-16 string
   allocated with PyMem_Malloc (free with PyMem_Free), or NULL with an
   exception set. This is what the wide char C runtime functions take.
   bytes are decoded with the file system encoding, like path_to_bytes()
   encodes them, so both spellings reach the same file. */
static wchar_t *
path_to_wide(PyObject *arg, const char *func)
{
    PyObject *unicode;
    wchar_t *wide;

    if (PyUnicode_Check(arg))
        unicode = arg;
    else if (PyBytes_Check(arg))
        unicode = PyUnicode_DecodeFSDefaultAndSize(PyBytes_AS_STRING(arg),
                                                   PyBytes_GET_SIZE(arg));
    else {
        PyErr_Format(PyExc_TypeError,
                     "%s: path should be string or bytes, not %.200s",
                     func, Py_TYPE(arg)->tp_name);
        return NULL;
    }
    if (unicode == NULL)
        return NULL;
    wide = PyUnicode_AsWideCharString(unicode, NULL);
    if (unicode != arg)
        Py_DECREF(unicode);
    return wide;
}

/* Run a C runtime call on a path and turn a failure into an OSError */
static PyObject *
path_call(PyObject *path_arg, const char *func, int (*call)(const wchar_t *))
{
    wchar_t *path;
    int result;

    path = path_to_wide(path_arg, func);
    if (path == NULL)
        return NULL;
    Py_BEGIN_ALLOW_THREADS
    result = call(path);
    Py_END_ALLOW_THREADS
    PyMem_Free(path);
    if (result < 0)
        return PyErr_SetFromErrno(PyExc_OSError);
    Py_RETURN_NONE;
}

static int
call_mkdir(const wchar_t *path)
{
    return _wmkdir(path);
}

static int
call_rmdir(const wchar_t *path)
{
    return _wrmdir(path);
}

static int
call_unlink(const wchar_t *path)
{
    return _wunlink(path);
}

static PyObject *
nt_mkdir(PyObject *self, PyObject *args)
{
    PyObject *path;
    int mode = 0777;

    if (!PyArg_ParseTuple(args, "O|i:mkdir", &path, &mode))
        return NULL;
    /* No permissions on the Xbox 360 file systems: mode is ignored */
    return path_call(path, "mkdir", call_mkdir);
}

static PyObject *
nt_rmdir(PyObject *self, PyObject *args)
{
    PyObject *path;

    if (!PyArg_ParseTuple(args, "O:rmdir", &path))
        return NULL;
    return path_call(path, "rmdir", call_rmdir);
}

static PyObject *
nt_unlink(PyObject *self, PyObject *args)
{
    PyObject *path;

    if (!PyArg_ParseTuple(args, "O:unlink", &path))
        return NULL;
    return path_call(path, "unlink", call_unlink);
}

static PyObject *
nt_remove(PyObject *self, PyObject *args)
{
    PyObject *path;

    if (!PyArg_ParseTuple(args, "O:remove", &path))
        return NULL;
    return path_call(path, "remove", call_unlink);
}

/* rename() and replace(): _wrename does not overwrite, so replace() goes
   through MoveFileExA, which does */
static PyObject *
nt_rename(PyObject *self, PyObject *args, PyObject *kwds)
{
    static char *kwlist[] = {"src", "dst", "src_dir_fd", "dst_dir_fd", NULL};
    PyObject *src;
    PyObject *dst;
    PyObject *src_dir_fd = NULL;
    PyObject *dst_dir_fd = NULL;
    wchar_t *wsrc;
    wchar_t *wdst;
    int result;

    if (!PyArg_ParseTupleAndKeywords(args, kwds, "OO|OO:rename", kwlist,
                                     &src, &dst, &src_dir_fd, &dst_dir_fd))
        return NULL;
    if (dir_fd_unsupported(src_dir_fd) || dir_fd_unsupported(dst_dir_fd))
        return NULL;
    wsrc = path_to_wide(src, "rename");
    if (wsrc == NULL)
        return NULL;
    wdst = path_to_wide(dst, "rename");
    if (wdst == NULL) {
        PyMem_Free(wsrc);
        return NULL;
    }
    Py_BEGIN_ALLOW_THREADS
    result = _wrename(wsrc, wdst);
    Py_END_ALLOW_THREADS
    PyMem_Free(wsrc);
    PyMem_Free(wdst);
    if (result < 0)
        return PyErr_SetFromErrno(PyExc_OSError);
    Py_RETURN_NONE;
}

static PyObject *
do_replace(PyObject *args, PyObject *kwds, const char *func)
{
    static char *kwlist[] = {"src", "dst", "src_dir_fd", "dst_dir_fd", NULL};
    PyObject *src;
    PyObject *dst;
    PyObject *src_dir_fd = NULL;
    PyObject *dst_dir_fd = NULL;
    char asrc[MAX_PATH];
    char adst[MAX_PATH];

    if (!PyArg_ParseTupleAndKeywords(args, kwds, "OO|OO:replace", kwlist,
                                     &src, &dst, &src_dir_fd, &dst_dir_fd))
        return NULL;
    if (dir_fd_unsupported(src_dir_fd) || dir_fd_unsupported(dst_dir_fd))
        return NULL;
    if (!path_to_buffer(src, func, asrc, sizeof(asrc)) ||
        !path_to_buffer(dst, func, adst, sizeof(adst)))
        return NULL;
    if (!MoveFileExA(asrc, adst, MOVEFILE_REPLACE_EXISTING))
        return set_error_from_win32(GetLastError(), adst);
    Py_RETURN_NONE;
}

static PyObject *
nt_replace(PyObject *self, PyObject *args, PyObject *kwds)
{
    return do_replace(args, kwds, "replace");
}

/* ====================================================================== */
/* Low level file descriptors (os.open / os.close / os.read / ...)          */
/* ====================================================================== */

/* Like _io.FileIO: open through the C runtime with a UTF-16 path, so the
   same files are reachable with the same names */

static PyObject *
nt_open(PyObject *self, PyObject *args)
{
    PyObject *path_arg;
    wchar_t *wpath;
    int flags;
    int mode = 0777;
    int fd;

    if (!PyArg_ParseTuple(args, "O|i|i:open", &path_arg, &flags, &mode))
        return NULL;
    wpath = path_to_wide(path_arg, "open");
    if (wpath == NULL)
        return NULL;

    Py_BEGIN_ALLOW_THREADS
    fd = _wopen(wpath, flags | _O_BINARY, mode);
    Py_END_ALLOW_THREADS
    PyMem_Free(wpath);

    if (fd < 0)
        return PyErr_SetFromErrno(PyExc_OSError);
    return PyLong_FromLong(fd);
}

static PyObject *
nt_close(PyObject *self, PyObject *args)
{
    int fd;

    if (!PyArg_ParseTuple(args, "i:close", &fd))
        return NULL;
    if (!fd_is_open(fd))
        return bad_fd();
    if (_close(fd) < 0)
        return PyErr_SetFromErrno(PyExc_OSError);
    Py_RETURN_NONE;
}

static PyObject *
nt_read(PyObject *self, PyObject *args)
{
    PyObject *buffer;
    Py_ssize_t size;
    int fd;
    Py_ssize_t n;

    if (!PyArg_ParseTuple(args, "in:read", &fd, &size))
        return NULL;
    if (size < 0) {
        PyErr_SetString(PyExc_ValueError, "negative size");
        return NULL;
    }
    if (!fd_is_open(fd))
        return bad_fd();
    buffer = PyBytes_FromStringAndSize(NULL, size);
    if (buffer == NULL)
        return NULL;
    Py_BEGIN_ALLOW_THREADS
    n = _read(fd, PyBytes_AS_STRING(buffer), (unsigned int)size);
    Py_END_ALLOW_THREADS
    if (n < 0) {
        Py_DECREF(buffer);
        return PyErr_SetFromErrno(PyExc_OSError);
    }
    _PyBytes_Resize(&buffer, n);
    return buffer;
}

static PyObject *
nt_write(PyObject *self, PyObject *args)
{
    char *buffer;
    Py_ssize_t size;
    int fd;
    Py_ssize_t n;

    if (!PyArg_ParseTuple(args, "iy#:write", &fd, &buffer, &size))
        return NULL;
    if (!fd_is_open(fd))
        return bad_fd();
    Py_BEGIN_ALLOW_THREADS
    n = _write(fd, buffer, (unsigned int)size);
    Py_END_ALLOW_THREADS
    if (n < 0)
        return PyErr_SetFromErrno(PyExc_OSError);
    return PyLong_FromSsize_t(n);
}

static PyObject *
nt_lseek(PyObject *self, PyObject *args)
{
    int fd;
    PyObject *pos_obj;
    int how;
    long long pos;
    long long result;

    if (!PyArg_ParseTuple(args, "iOi:lseek", &fd, &pos_obj, &how))
        return NULL;
    pos = PyLong_AsLongLong(pos_obj);
    if (pos == -1 && PyErr_Occurred())
        return NULL;
    if (!fd_is_open(fd))
        return bad_fd();
    Py_BEGIN_ALLOW_THREADS
    result = _lseeki64(fd, pos, how);
    Py_END_ALLOW_THREADS
    if (result < 0)
        return PyErr_SetFromErrno(PyExc_OSError);
    return PyLong_FromLongLong(result);
}

/* ====================================================================== */
/* Module setup                                                            */
/* ====================================================================== */

static PyMethodDef nt_methods[] = {
    {"stat",    (PyCFunction)nt_stat,    METH_VARARGS | METH_KEYWORDS, NULL},
    {"lstat",   nt_lstat,                METH_VARARGS, NULL},
    {"fstat",   nt_fstat,                METH_VARARGS, NULL},
    {"getcwd",  nt_getcwd,               METH_NOARGS,  NULL},
    {"listdir", nt_listdir,              METH_VARARGS, NULL},
    {"open",    nt_open,                 METH_VARARGS, NULL},
    {"close",   nt_close,                METH_VARARGS, NULL},
    {"read",    nt_read,                 METH_VARARGS, NULL},
    {"write",   nt_write,                METH_VARARGS, NULL},
    {"lseek",   nt_lseek,                METH_VARARGS, NULL},
    {"mkdir",   nt_mkdir,                METH_VARARGS, NULL},
    {"rmdir",   nt_rmdir,                METH_VARARGS, NULL},
    {"unlink",  nt_unlink,               METH_VARARGS, NULL},
    {"remove",  nt_remove,               METH_VARARGS, NULL},
    {"rename",  (PyCFunction)nt_rename,  METH_VARARGS | METH_KEYWORDS, NULL},
    {"replace", (PyCFunction)nt_replace, METH_VARARGS | METH_KEYWORDS, NULL},
    {"fspath",  nt_fspath,               METH_O,       NULL},
    {"urandom", nt_urandom,              METH_VARARGS, NULL},
    {NULL, NULL, 0, NULL}
};

static struct PyModuleDef ntmodule = {
    PyModuleDef_HEAD_INIT,
    "nt",
    NULL,
    -1,
    nt_methods
};

PyObject*
PyInit_nt(void)
{
    PyObject *m;
    PyObject *env;
    PyObject *result;
    int is_error;

    stat_result_desc.name = "os.stat_result"; /* see issue #19209 */
    stat_result_desc.fields[7].name = PyStructSequence_UnnamedField;
    stat_result_desc.fields[8].name = PyStructSequence_UnnamedField;
    stat_result_desc.fields[9].name = PyStructSequence_UnnamedField;
    if (PyStructSequence_InitType2(&StatResultType, &stat_result_desc) < 0)
        return NULL;

    m = PyModule_Create(&ntmodule);
    if (m == NULL)
        return NULL;

    /* os.stat_result: "from nt import *" picks this up, and code does
       isinstance(x, os.stat_result) */
    Py_INCREF(&StatResultType);
    if (PyModule_AddObject(m, "stat_result", (PyObject*)&StatResultType) < 0) {
        Py_DECREF(&StatResultType);
        Py_DECREF(m);
        return NULL;
    }

    /* These are UTF-8 in the file system encoding, so they come out as str */
    is_error = 0;
#define ADD_STR(name, value) \
    do { \
        PyObject *s = PyUnicode_DecodeFSDefaultAndSize(value, sizeof(value) - 1); \
        if (s == NULL || PyModule_AddObject(m, name, s) < 0) { \
            Py_XDECREF(s); \
            is_error = 1; \
        } \
    } while (0)
#define ADD_INT(name, value) \
    do { \
        if (PyModule_AddIntConstant(m, name, (long)(value)) < 0) \
            is_error = 1; \
    } while (0)

    /* Path separators and friends, needed by importlib and os.path */
    ADD_STR("sep", "\\");
    ADD_STR("altsep", "/");
    ADD_STR("extsep", ".");
    ADD_STR("pathsep", ";");
    ADD_STR("linesep", "\r\n");
    ADD_STR("devnull", "nul");
    ADD_STR("curdir", ".");
    ADD_STR("pardir", "..");
    ADD_STR("name", "nt");
#undef ADD_STR

    /* Constants that os.py takes over with "from nt import *" */
    ADD_INT("O_RDONLY", O_RDONLY);
    ADD_INT("O_WRONLY", O_WRONLY);
    ADD_INT("O_RDWR", O_RDWR);
    ADD_INT("O_APPEND", O_APPEND);
    ADD_INT("O_CREAT", O_CREAT);
    ADD_INT("O_EXCL", O_EXCL);
    ADD_INT("O_TRUNC", O_TRUNC);
    ADD_INT("O_BINARY", O_BINARY);
    ADD_INT("O_NOINHERIT", O_NOINHERIT);
    ADD_INT("O_TEXT", O_TEXT);
    ADD_INT("R_OK", 4);
    ADD_INT("W_OK", 2);
    ADD_INT("X_OK", 1);
    ADD_INT("F_OK", 0);
#undef ADD_INT

    if (is_error) {
        Py_DECREF(m);
        return NULL;
    }

    /* Which optional forms of the functions above exist, so os.py can fill
       its supports_* sets. It has to be defined, or "import os" fails with
       NameError further down. Like the real nt module: stat() takes a
       follow_symlinks argument and fstat() works. */
    result = Py_BuildValue("[s]", "MS_WINDOWS");
    if (result == NULL || PyModule_AddObject(m, "_have_functions", result) < 0) {
        Py_XDECREF(result);
        Py_DECREF(m);
        return NULL;
    }

    /* environ - empty dict (there is no environment on the Xbox 360) */
    env = PyDict_New();
    if (env == NULL || PyModule_AddObject(m, "environ", env) < 0) {
        Py_XDECREF(env);
        Py_DECREF(m);
        return NULL;
    }

    return m;
}