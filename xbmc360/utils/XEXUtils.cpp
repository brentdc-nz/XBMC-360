#include "XEXUtils.h"
#include "Application.h"
#include "Settings.h"
#include "GUIPassword.h"
#include "Util.h"

bool CXEXUtils::GetXexTitleString(const CStdString& strFilePath, CStdString& strTitle)
{
	// TODO


	// Failed so return file name
	strTitle = CUtil::GetFileName(strFilePath);
	return false;
}

void CXEXUtils::RunXex(CStdString strPath)
{
	// Check if locked
	if (g_settings.GetCurrentProfile().programsLocked() &&
		g_settings.GetMasterProfile().getLockMode() != LOCK_MODE_EVERYONE)
		if (!g_passwordManager.IsMasterLockUnlocked(true))
			return;

	g_application.Stop();

	XLaunchNewImage(strPath.c_str(), NULL);
}