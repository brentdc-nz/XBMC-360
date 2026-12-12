Python 3.4 standard library for XBMC-360.

Copy this folder to the console as:

    <game folder>\system\python\lib\        (game:\system\python\lib)

XBPython.cpp sets sys.path to game:\system\python\lib, so scripts can only
import what is in here. Without it every script fails at its first import
("No module named 'threading'").

It is libraries\libPython\Lib (Python 3.4.10) without the parts that cannot
run on an Xbox 360: test, idlelib, tkinter, lib2to3, distutils and ensurepip.
To regenerate it, copy libraries\libPython\Lib here and drop those folders.

Keep .pyc files and xbmc*.py out of this folder: the former are bytecode for
another machine, and the latter would shadow the real built-in xbmc modules.
