import threading
import xbmc
import xbmcgui

# Smoke test for the ported Python API.
# Run it from Scripts. The results are logged as "PYTEST" lines in xbmc.log
# and listed on a window at the end.
# A keyboard and a test window are shown on the way; both are closed with Back.

passed = []
failed = []

def check(name, fn):
	try:
		value = fn()
		passed.append(name)
		xbmc.log("PYTEST PASS %s = %r" % (name, value), xbmc.LOGNOTICE)
	except Exception as error:
		failed.append(name)
		xbmc.log("PYTEST FAIL %s: %s" % (name, error), xbmc.LOGERROR)

def language():
	return xbmc.Language(xbmc.translatePath("special://xbmc/scripts")).getLocalizedString(1)

def keyboard():
	kb = xbmc.Keyboard("default text", "XBMC-360 Python API test")
	kb.setHiddenInput(False)
	kb.doModal(5000)	# closes by itself after 5 seconds
	return (kb.isConfirmed(), kb.getText())

def playlist():
	pl = xbmc.PlayList(xbmc.PLAYLIST_MUSIC)
	pl.clear()
	path = xbmc.translatePath("special://xbmc/scripts/autoexec.py")
	pl.add(path)
	size = pl.size()
	item = pl[0]
	pl.shuffle()
	pl.unshuffle()
	position = pl.getposition()
	pl.remove(item.getfilename())
	return (size, item.getfilename(), position, pl.size())

def listitem():
	li = xbmcgui.ListItem("label", label2="label2")
	li.setInfo("music", {"title": "title", "artist": "artist"})
	li.setProperty("key", "value")
	li.setPath("special://xbmc/scripts")
	li.select()
	return (li.getLabel(), li.getLabel2(), li.getProperty("key"), li.isSelected())

def player():
	p = xbmc.Player()
	# Nothing is playing: isPlaying() is False, and the info tags raise
	# "XBMC is not playing any music file" / "... videofile", as on XBMC.
	errors = []
	for fn in (p.getMusicInfoTag, p.getVideoInfoTag):
		try:
			fn()
		except Exception as error:
			errors.append(str(error))
	return (p.isPlaying(), errors)

class TestWindow(xbmcgui.Window):
	def __init__(self):
		self.actions = 0

	def onAction(self, action):
		self.actions += 1
		xbmcgui.Window.onAction(self, action)	# default: Back closes the window

def window():
	# onAction() has to come back from the GUI thread for Back to close the window.
	# A watchdog closes it after 20 seconds in case that does not happen.
	done = threading.Event()
	win = TestWindow()
	button = xbmcgui.ControlButton(100, 100, 400, 50, "Python API test - press Back to continue")
	label = xbmcgui.ControlLabel(100, 160, 400, 30, "ControlLabel", "font13", "FFFFFFFF")
	win.addControl(button)
	win.addControl(label)
	button.setPosition(120, 120)

	def watchdog():
		if not done.wait(20):
			win.close()

	t = threading.Thread(target=watchdog)
	t.start()
	win.doModal()
	done.set()
	t.join()
	actions = win.actions
	win.removeControl(button)
	win.removeControl(label)
	win.close()
	if actions == 0:
		raise RuntimeError("no onAction() arrived, the watchdog had to close the window")
	return "%d onAction(), closed with Back" % actions

class ResultWindow(xbmcgui.Window):
	def __init__(self):
		self.pressed = False

	def onAction(self, action):
		self.pressed = True

def results_window():
	# Shown without doModal() and closed after 60 seconds, so it cannot get stuck
	win = ResultWindow()
	title = "Python API test: %d passed, %d failed" % (len(passed), len(failed))
	heading = xbmcgui.ControlLabel(40, 20, 560, 25, title, "font13", "FF00FF00")
	text = xbmcgui.ControlTextBox(40, 50, 560, 370, "font13", "FFFFFFFF")
	hint = xbmcgui.ControlLabel(40, 430, 560, 25, "Press any button to close (auto close: 60 s)",
		"font13", "FFAAAAAA")
	win.addControl(heading)
	win.addControl(text)
	win.addControl(hint)
	lines = ["PASS  " + name for name in passed] + ["FAIL  " + name for name in failed]
	text.setText("\n".join(lines))
	win.show()
	for i in range(600):
		xbmc.sleep(100)
		if win.pressed:
			break
	win.close()
	return title

check("xbmc.getLocalizedString", lambda: xbmc.getLocalizedString(1))
check("xbmc.getSkinDir", lambda: xbmc.getSkinDir())
check("xbmc.getLanguage", lambda: xbmc.getLanguage())
check("xbmc.getIPAddress", lambda: xbmc.getIPAddress())
check("xbmc.getFreeMem", lambda: xbmc.getFreeMem())
check("xbmc.getGlobalIdleTime", lambda: xbmc.getGlobalIdleTime())
check("xbmc.getInfoLabel", lambda: xbmc.getInfoLabel("System.Date"))
check("xbmc.getInfoImage", lambda: xbmc.getInfoImage("Player.Fanart"))
check("xbmc.getCondVisibility", lambda: xbmc.getCondVisibility("Player.Paused"))
check("xbmc.translatePath", lambda: xbmc.translatePath("special://xbmc/scripts"))
check("xbmc.validatePath", lambda: xbmc.validatePath("special://xbmc//scripts"))
check("xbmc.getRegion", lambda: xbmc.getRegion("datelong"))
check("xbmc.sleep", lambda: xbmc.sleep(50))
check("xbmc.Language", language)
check("xbmcgui.getCurrentWindowId", lambda: xbmcgui.getCurrentWindowId())
check("xbmcgui.getCurrentWindowDialogId", lambda: xbmcgui.getCurrentWindowDialogId())
check("xbmcgui.ListItem", listitem)
check("xbmc.PlayList", playlist)
check("xbmc.Player", player)

xbmcgui.Dialog().ok("Python API test", "Passed: %d   Failed: %d so far." % (len(passed), len(failed)),
	"Next: the keyboard closes itself after 5 seconds.")
check("xbmc.Keyboard", keyboard)

xbmcgui.Dialog().ok("Python API test", "Next: a window with a button and a label.",
	"Press Back on the controller to close it.", "If Back does nothing, it closes by itself after 20 seconds.")
check("xbmcgui.Window + controls", window)

xbmc.log("PYTEST RESULT: %d passed, %d failed" % (len(passed), len(failed)), xbmc.LOGNOTICE)
if failed:
	xbmc.log("PYTEST FAILED: %s" % ", ".join(failed), xbmc.LOGNOTICE)

check("results window", results_window)

if failed:
	xbmcgui.Dialog().ok("Python API test", "%d passed, %d failed. Failed:" % (len(passed), len(failed)),
		", ".join(failed[:2]), ", ".join(failed[2:5]))
