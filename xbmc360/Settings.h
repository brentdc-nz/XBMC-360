#ifndef H_CSETTINGS
#define H_CSETTINGS

#include "utils\StdString.h"
#include "guilib\tinyxml\tinyxml.h"
#include "MediaSource.h"
#include "VideoSettings.h"
#include "ViewState.h"
#include "Profile.h"
#include "guilib\GraphicContext.h"

#define DEFAULT_SKIN "Project Mayhem III"
#define PROFILES_FILE "special://masterprofile/profiles.xml"

#define VOLUME_MINIMUM -6000  // -60dB
#define VOLUME_MAXIMUM 0      // 0dB
#define VOLUME_DRC_MINIMUM 0    // 0dB
#define VOLUME_DRC_MAXIMUM 3000 // 30dB

#define VIEW_MODE_NORMAL        0
#define VIEW_MODE_ZOOM          1
#define VIEW_MODE_STRETCH_4x3   2
#define VIEW_MODE_STRETCH_14x9  3
#define VIEW_MODE_STRETCH_16x9  4
#define VIEW_MODE_ORIGINAL      5
#define VIEW_MODE_CUSTOM        6

class CGUISettings;

class CSkinString
{
public:
	CStdString name;
	CStdString value;
};

class CSkinBool
{
public:
	CStdString name;
	bool value;
};

class CSettings
{
public:
	CSettings();
	virtual ~CSettings();

	void Initialize();

	bool LoadSettings(const CStdString& strSettingsFile);
	bool Load();
	void LoadRSSFeeds();
	bool SaveSettings(const CStdString& strSettingsFile, CGUISettings *localSettings = NULL) const;
	void Save() const;

	void Clear();

	bool LoadProfile(unsigned int index);
	bool DeleteProfile(unsigned int index);
	void DeleteAllProfiles();
	void CreateProfileFolders();

	bool SaveSources();

	bool UpdateShare(const CStdString &type, const CStdString oldName, const CMediaSource &share);
	bool UpdateSource(const CStdString &strType, const CStdString strOldName, const CStdString &strUpdateChild, const CStdString &strUpdateValue);
	bool AddShare(const CStdString &type, const CMediaSource &share);
	VECSOURCES *GetSourcesFromType(const CStdString &type);
	bool DeleteSource(const CStdString &strType, const CStdString strName, const CStdString strPath, bool virtualSource = false);

	int TranslateSkinString(const CStdString &setting);
	const CStdString &GetSkinString(int setting) const;
	void SetSkinString(int setting, const CStdString &label);

	int TranslateSkinBool(const CStdString &setting);
	bool GetSkinBool(int setting) const;
	void SetSkinBool(int setting, bool set);

	void ResetSkinSetting(const CStdString &setting);
	void ResetSkinSettings();

	CStdString GetVideoExtensions() { return m_strVideoExtensions; };
	CStdString GetAudioExtensions() { return m_strAudioExtensions; };
	CStdString GetPictureExtensions() { return m_strPictureExtensions; };

	struct RssSet
	{
		bool rtl;
		std::vector<int> interval;
		std::vector<std::string> url;
	};

	std::map<int,RssSet> m_mapRssUrls;

	// Retrieve the master profile
	// Returns: const reference to the master profile
	const CProfile &GetMasterProfile() const;

	// Retrieve the current profile
	// Returns: const reference to the current profile
	const CProfile &GetCurrentProfile() const;

	// Retrieve the profile from an index
	// index: index of the profile to retrieve
	// Returns: const pointer to the profile, NULL if the index is invalid
	const CProfile *GetProfile(unsigned int index) const;

	// Retrieve the profile from an index
	// index: index of the profile to retrieve
	// Returns: pointer to the profile, NULL if the index is invalid
	CProfile *GetProfile(unsigned int index);

	// Retrieve index of a particular profile by name
	// name: name of the profile index to retrieve
	// Returns: index of this profile, -1 if invalid.
	int GetProfileIndex(const CStdString &name) const;

	// Retrieve the number of profiles
	// Returns: number of profiles
	unsigned int GetNumProfiles() const;

	// Add a new profile
	// profile: CProfile to add
	void AddProfile(const CProfile &profile);

	// Are we using the login screen?
	// Returns: true if we're using the login screen, false otherwise
	bool UsingLoginScreen() const { return m_usingLoginScreen; };

	// Toggle login screen use on and off
	// Toggles the login screen state
	void ToggleLoginScreen() { m_usingLoginScreen = !m_usingLoginScreen; };

	// Are we the master user?
	// Returns: true if the current profile is the master user, false otherwise
	bool IsMasterUser() const { return 0 == m_currentProfile; };

	// Update the date of the current profile
	void UpdateCurrentProfileDate();

	// Load the master user for the purposes of logging in
	// Loads the master user.  Identical to LoadProfile(0) but doesn't update the last logged in details
	void LoadMasterForLogin();

	// Retrieve the last used profile index
	// Returns: the last used profile that logged in.  Does not count the master user during login.
	unsigned int GetLastUsedProfileIndex() const { return m_lastUsedProfile; };

	// Retrieve the current profile index
	// Returns: the index of the currently logged in profile.
	unsigned int GetCurrentProfileIndex() const { return m_currentProfile; };

	CStdString m_logFolder;
	int m_iSystemTimeTotalUp; // Uptime in minutes!

	CVideoSettings m_defaultVideoSettings;
	CVideoSettings m_currentVideoSettings;

	float m_fZoomAmount;      // Current zoom amount
	float m_fPixelRatio;      // Current pixel ratio

	RESOLUTION_INFO m_ResInfo[10];

	int m_iMyMusicStartWindow;
	bool m_bMyMusicSongThumbInVis;

	int m_nVolumeLevel; // Measured in milliBels -60dB -> 0dB range.
	int m_dynamicRangeCompressionLevel; // Measured in milliBels  0dB -> 30dB range.
	int m_iPreMuteVolumeLevel; // Save the m_nVolumeLevel for proper restore
	bool m_bMute;
	bool m_bStartVideoWindowed; // one-shot: Start the next video inside the GUI instead of fullscreen

	VECSOURCES m_programSources;
	VECSOURCES m_pictureSources;
	VECSOURCES m_fileSources;
	VECSOURCES m_musicSources;
	VECSOURCES m_videoSources;

	CViewState m_viewStateMusicNavArtists;
	CViewState m_viewStateMusicNavAlbums;
	CViewState m_viewStateMusicNavSongs;
	CViewState m_viewStateMusicShoutcast;
	CViewState m_viewStateMusicLastFM;
	CViewState m_viewStateVideoNavActors;
	CViewState m_viewStateVideoNavYears;
	CViewState m_viewStateVideoNavGenres;
	CViewState m_viewStateVideoNavTitles;
	CViewState m_viewStateVideoNavEpisodes;
	CViewState m_viewStateVideoNavSeasons;
	CViewState m_viewStateVideoNavTvShows;
	CViewState m_viewStateVideoNavMusicVideos;

	CViewState m_viewStatePrograms;
	CViewState m_viewStatePictures;
	CViewState m_viewStateMusicFiles;
	CViewState m_viewStateVideoFiles;

	// utility functions for user data folders

	//uses HasSlashAtEnd to determine if a directory or file was meant
	CStdString GetUserDataItem(const CStdString& strFile) const;
	CStdString GetProfileUserDataFolder() const;
	CStdString GetUserDataFolder() const;
	CStdString GetDatabaseFolder() const;
	CStdString GetThumbnailsFolder() const;
	CStdString GetMusicThumbFolder() const;
	CStdString GetVideoThumbFolder() const;
	CStdString GetPicturesThumbFolder() const;
	CStdString GetProgramsThumbFolder() const;
	CStdString GetProfilesThumbFolder() const;
	CStdString GetSourcesFile() const;
	CStdString GetVideoFanartFolder() const;
	CStdString GetMusicFanartFolder() const;

	CStdString GetSettingsFile() const;

	// Load the user profile information from disk
	// Loads the profiles.xml file and creates the list of profiles. If no profiles
	// exist, a master user is created.  Should be called after special://masterprofile/
	// has been defined.
	// profilesFile: XML file to load.
	void LoadProfiles(const CStdString& profilesFile);

	// Save the user profile information to disk
	// Saves the list of profiles to the profiles.xml file.
	// profilesFile: XML file to save.
	// Returns: true on success, false on failure to save
	bool SaveProfiles(const CStdString& profilesFile) const;

protected:
	std::map<int, CSkinString> m_skinStrings;
	std::map<int, CSkinBool> m_skinBools;

	void GetSources(const TiXmlElement* pRootElement, const CStdString& strTagName, VECSOURCES& items);
	bool GetSource(const CStdString &category, const TiXmlNode *source, CMediaSource &share);
	bool SetSources(TiXmlNode *root, const char *section, const VECSOURCES &shares);

	void GetInteger(const TiXmlElement* pRootElement, const CStdString& strTagName, int& iValue, const int iDefault, const int iMin, const int iMax);
	void GetViewState(const TiXmlElement* pRootElement, const CStdString& strTagName, CViewState &viewState, SORT_METHOD defaultSort = SORT_METHOD_LABEL, int defaultView = DEFAULT_VIEW_LIST);
	void SetViewState(TiXmlNode* pRootNode, const CStdString& strTagName, const CViewState &viewState) const;

	CStdString m_strVideoExtensions;
	CStdString m_strAudioExtensions;
	CStdString m_strPictureExtensions;

	std::vector<CProfile> m_vecProfiles;
	bool m_usingLoginScreen;
	unsigned int m_lastUsedProfile;
	unsigned int m_currentProfile;
};

extern class CSettings g_settings;

#endif //H_CSETTINGS