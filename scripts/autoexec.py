import xbmc

xbmc.log("autoexec.py: Script started!", xbmc.LOGNOTICE)
xbmc.log("autoexec.py: Python is working on Xbox 360!", xbmc.LOGNOTICE)

# Test basic Python functionality
result = 2 + 2
xbmc.log("autoexec.py: 2 + 2 = %d" % result, xbmc.LOGNOTICE)

# Test string formatting
xbmc.log("autoexec.py: Hello from Python %s" % str(tuple([3,4,10])), xbmc.LOGNOTICE)

xbmc.log("autoexec.py: Script finished successfully.", xbmc.LOGNOTICE)
