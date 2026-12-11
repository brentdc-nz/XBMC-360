/*
 * Xbox 360 smb:// protocol: the files 360 Riffle opens for FFmpeg
 *
 * This file is part of FFmpeg.
 *
 * FFmpeg is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * FFmpeg is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with FFmpeg; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 */

/**
 * @file
 * smb:// for the streams DVDPlayer has FFmpeg open (CDVDInputStreamSMB):
 * the app's CFile does the I/O, through xbmc360/filesystem/XBFS_Wrap. Sizes
 * and offsets are 64-bit, for files of 2 GB and more.
 */

#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>

#include "avformat.h"
#include "url.h"

/* 360 Riffle's XBFS_Wrap */
int XBFS_open(const char *szFileName, int iMode);
int XBFS_read(int fd, void *buffer, unsigned int uiSize);
int XBFS_write(int fd, const void *buffer, unsigned int uiSize);
int64_t XBFS_lseeki64(int fd, int64_t lPos, int iWhence);
int64_t XBFS_filelengthi64(int fd);
int XBFS_stat(const char *path, struct _stat *buffer);
int XBFS_close(int fd);

typedef struct SMBFileContext {
    int fd;
} SMBFileContext;

static int smbfile_open(URLContext *h, const char *filename, int flags)
{
    SMBFileContext *c = h->priv_data;
    int access;

    if ((flags & AVIO_FLAG_WRITE) && (flags & AVIO_FLAG_READ))
        access = O_CREAT | O_RDWR;
    else if (flags & AVIO_FLAG_WRITE)
        access = O_CREAT | O_WRONLY | O_TRUNC;
    else
        access = O_RDONLY;

    c->fd = XBFS_open(filename, access | O_BINARY);
    if (c->fd < 0)
        return AVERROR(ENOENT);
    return 0;
}

static int smbfile_read(URLContext *h, unsigned char *buf, int size)
{
    SMBFileContext *c = h->priv_data;
    int ret = XBFS_read(c->fd, buf, size);

    if (ret == 0)
        return AVERROR_EOF;
    return ret < 0 ? AVERROR(EIO) : ret;
}

static int smbfile_write(URLContext *h, const unsigned char *buf, int size)
{
    SMBFileContext *c = h->priv_data;
    int ret = XBFS_write(c->fd, buf, size);

    return ret < 0 ? AVERROR(EIO) : ret;
}

static int64_t smbfile_seek(URLContext *h, int64_t pos, int whence)
{
    SMBFileContext *c = h->priv_data;
    int64_t ret;

    if (whence == AVSEEK_SIZE)
        ret = XBFS_filelengthi64(c->fd);
    else
        ret = XBFS_lseeki64(c->fd, pos, whence);
    return ret < 0 ? AVERROR(EIO) : ret;
}

static int smbfile_close(URLContext *h)
{
    SMBFileContext *c = h->priv_data;

    return XBFS_close(c->fd);
}

static int smbfile_get_handle(URLContext *h)
{
    SMBFileContext *c = h->priv_data;

    return c->fd;
}

static int smbfile_check(URLContext *h, int mask)
{
    struct _stat st;
    int ret;

    if (XBFS_stat(h->filename, &st) < 0)
        return AVERROR(ENOENT);
    /* what the app can open, it can read */
    ret = mask & AVIO_FLAG_READ;
    ret |= st.st_mode & _S_IWRITE ? mask & AVIO_FLAG_WRITE : 0;
    return ret;
}

const URLProtocol ff_smbfile_protocol = {
    "smb",
    smbfile_open,
    0, 0, 0, smbfile_read,
    smbfile_write,
    smbfile_seek,
    smbfile_close,
    0, 0, smbfile_get_handle,
    0, 0, 0, sizeof(SMBFileContext),
    0, 0, smbfile_check,
    0, 0, 0, 0, 0, "smb",

};
