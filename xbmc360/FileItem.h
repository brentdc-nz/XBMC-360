#ifndef CFILEITEM_H
#define CFILEITEM_H

/*
 *      Copyright (C) 2005-2013 Team XBMC
 *      http://xbmc.org
 *
 *  This Program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2, or (at your option)
 *  any later version.
 *
 *  This Program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with XBMC; see the file COPYING.  If not, see
 *  <http://www.gnu.org/licenses/>.
 *
 */

#define STARTOFFSET_RESUME (-1)

#include "MediaSource.h"
#include "guilib\GUIListItem.h"
#include "utils\SingleLock.h"
#include "XBDateTime.h"
#include "SortFileItem.h"
#include "URL.h"
#include "music\tags\MusicInfoTag.h"
#include <map>
#include <vector>

class CVideoInfoTag;
class CPictureInfoTag;

namespace MUSIC_INFO
{
	class CMusicInfoTag;
}

class CFileItem : public CGUIListItem
{
public:
	CFileItem(void);
	CFileItem(const CFileItem& item);
	CFileItem(const CGUIListItem& item);
	CFileItem(const CStdString& strLabel);
	CFileItem(const CStdString& strPath, bool bIsFolder);
	CFileItem(const CMediaSource& share);
	virtual ~CFileItem(void);

	virtual CGUIListItem *Clone() const { return new CFileItem(*this); };

	const CStdString &GetPath() const { return m_strPath; };
	void SetPath(const CStdString &path) { m_strPath = path; };
	void Reset();
	const CFileItem& operator=(const CFileItem& item);
	virtual bool IsFileItem() const { return true; };

	bool IsVideo() const;
	bool IsAudio() const;
	bool IsPicture() const;
	bool IsXEX() const;
	bool IsPythonScript() const;
	bool IsParentFolder() const;
	bool SortsOnTop() const { return m_specialSort == SORT_ON_TOP; }
	bool SortsOnBottom() const { return m_specialSort == SORT_ON_BOTTOM; }
	void SetSpecialSort(SPECIAL_SORT sort) { m_specialSort = sort; }
	bool IsVirtualDirectoryRoot() const;
	bool IsReadOnly() const;
	bool IsRemovable() const;
	bool IsHD() const;
	bool IsNFO() const;
	bool IsPlayList() const;
	bool IsSmartPlayList() const;
	bool IsFileFolder() const;
	bool IsInternetStream() const { return false; } ; // TODO
	bool IsStack() const { return false; } ; // TODO - Stack file support not ported
	bool IsDVDImage() const;
	bool IsDVDFile(bool bVobs = true, bool bIfos = true) const;
	bool IsDVD() const;
	bool IsRemote() const;
	bool IsVideoDb() const { return false; } ; // TODO - VideoDb not ported
	bool IsMusicDb() const { return false; } ; // TODO - MusicDb not ported
	bool IsLiveTV() const { return false; } ; // TODO - LiveTV not ported
	bool IsPlugin() const { return false; } ; // TODO - Plugins not ported
	bool IsSamePath(const CFileItem *item) const;

	bool IsRAR() const;
	bool IsZIP() const;
	bool IsCBZ() const;
	bool IsCBR() const;
	bool IsMultiPath() const;

	// --- Thumb/fanart helpers (signatures mirrored 1:1 from xbmc4xbox) -------
	CStdString GetCachedVideoThumb() const;
	CStdString GetCachedProgramThumb() const;
	CStdString GetCachedProfileThumb() const;
	CStdString GetCachedMusicThumb() const;
	CStdString GetCachedPictureThumb() const;
	CStdString GetCachedEpisodeThumb() const;
	CStdString GetCachedFanart() const;
	static CStdString GetCachedThumb(const CStdString &path, const CStdString &path2, bool split = false);

	void SetCachedVideoThumb();
	void SetCachedMusicThumb();
	void SetCachedPictureThumb();
	void SetCachedProgramThumb();
	void SetUserVideoThumb();
	void SetUserMusicThumb(bool alwaysCheckRemote = false);
	void SetUserProgramThumb();
	void SetMusicThumb(bool alwaysCheckRemote = true);
	CStdString GetPreviouslyCachedMusicThumb() const;
	bool CacheLocalFanart() const;

	virtual void SetLabel(const CStdString &strLabel);
	void SetFileSizeLabel();
	void FillInDefaultIcon();
	void RemoveExtension();
	void SetLabelPreformated(bool bYesNo) { m_bLabelPreformated = bYesNo; }
	bool IsLabelPreformated() const { return m_bLabelPreformated; }
	CURL GetAsUrl() const;

	// Returns the content type of this item if known. will lookup for http streams
	const CStdString& GetMimeType(bool lookup = true) const;

	// Sets the mime-type if known beforehand
	void SetMimeType(const CStdString& mimetype) { m_mimetype = mimetype; }

	inline bool HasMusicInfoTag() const
	{
		return m_musicInfoTag != NULL;
	}

	MUSIC_INFO::CMusicInfoTag* GetMusicInfoTag();

	inline const MUSIC_INFO::CMusicInfoTag* GetMusicInfoTag() const
	{
		return m_musicInfoTag;
	}

	bool LoadMusicTag();

	inline bool HasVideoInfoTag() const
	{
		return m_videoInfoTag != NULL;
	}

	CVideoInfoTag* GetVideoInfoTag();

	inline const CVideoInfoTag* GetVideoInfoTag() const
	{
		return m_videoInfoTag;
	}

	inline bool HasPictureInfoTag() const
	{
		return m_pictureInfoTag != NULL;
	}

	CPictureInfoTag* GetPictureInfoTag();

	inline const CPictureInfoTag* GetPictureInfoTag() const
	{
		return m_pictureInfoTag;
	}

public:
	bool m_bIsShareOrDrive; // Is this a root share/drive
	int m_iDriveType; // If \e m_bIsShareOrDrive is \e true, use to get the share type. Types see: CMediaSource::m_iDriveType
	CDateTime m_dateTime; // File creation date & time
	__int64 m_dwSize; // File size (0 for folders)
	CStdString m_strTitle;

	int m_iprogramCount;
	int m_idepth;
	int m_lStartOffset;
	int m_lEndOffset;
	LockType m_iLockMode;
	CStdString m_strLockCode;
	int m_iHasLock; // 0 - no lock 1 - lock, but unlocked 2 - locked
	int m_iBadPwdCount;

//private: // FIXME - Make private again!
	CStdString m_strPath; // Complete path to item
	bool m_bIsParentFolder;
	bool m_bLabelPreformated;
	SPECIAL_SORT m_specialSort;

	CStdString m_mimetype;
	MUSIC_INFO::CMusicInfoTag* m_musicInfoTag;
	CVideoInfoTag* m_videoInfoTag;
	CPictureInfoTag* m_pictureInfoTag;
};

/////////////////////////////////////////////////////////////////////////////////
/////
///// CFileItemList
/////
//////////////////////////////////////////////////////////////////////////////////

// A shared pointer to CFileItem
typedef std::shared_ptr<CFileItem> CFileItemPtr;

// A vector of pointer to CFileItem
typedef std::vector< CFileItemPtr > VECFILEITEMS;

// Iterator for VECFILEITEMS
typedef std::vector< CFileItemPtr >::iterator IVECFILEITEMS;

// A map of pointers to CFileItem
typedef std::map<CStdString, CFileItemPtr > MAPFILEITEMS;

// Iterator for MAPFILEITEMS
typedef std::map<CStdString, CFileItemPtr >::iterator IMAPFILEITEMS;

// Pair for MAPFILEITEMS
typedef std::pair<CStdString, CFileItemPtr > MAPFILEITEMSPAIR;

typedef bool (*FILEITEMLISTCOMPARISONFUNC) (const CFileItemPtr &pItem1, const CFileItemPtr &pItem2);
typedef void (*FILEITEMFILLFUNC) (CFileItemPtr &item);

// Represents a list of files
class CFileItemList : public CFileItem
{
public:
	enum CACHE_TYPE { CACHE_NEVER = 0, CACHE_IF_SLOW, CACHE_ALWAYS };

	CFileItemList();
	CFileItemList(const CStdString& strPath);
	virtual ~CFileItemList();

	CFileItemPtr operator[] (int iItem);
	const CFileItemPtr operator[] (int iItem) const;
	CFileItemPtr operator[] (const CStdString& strPath);
	const CFileItemPtr operator[] (const CStdString& strPath) const;

	void Add(const CFileItemPtr &pItem);
	void AddFront(const CFileItemPtr &pItem, int itemPosition);
	void Remove(CFileItem* pItem);
	void Remove(int iItem);
	void Swap(unsigned int item1, unsigned int item2);

	CFileItemPtr Get(int iItem);
	const CFileItemPtr Get(int iItem) const;
	CFileItemPtr Get(const CStdString& strPath);
	const CFileItemPtr Get(const CStdString& strPath) const;

	SORT_ORDER GetSortOrder() const { return m_sortOrder; }
	SORT_METHOD GetSortMethod() const { return m_sortMethod; }

	void Clear();
	void ClearItems();
	int Size() const;
	bool IsEmpty() const;
	bool Copy (const CFileItemList& item);
	void Sort(SORT_METHOD sortMethod, SORT_ORDER sortOrder);
	void Sort(FILEITEMLISTCOMPARISONFUNC func);
	void Randomize();
	void Append(const CFileItemList& itemlist);
	void Assign(const CFileItemList& itemlist, bool append = false);

	bool GetReplaceListing() const { return m_replaceListing; };
	const std::vector<SORT_METHOD_DETAILS> &GetSortDetails() const { return m_sortDetails; };

	void FillInDefaultIcons();

	void SetCachedMusicThumbs();

	void SetFastLookup(bool fastLookup);
	bool GetFastLookup() const { return m_fastLookup; };
	bool Contains(const CStdString& fileName) const;

	void ClearSortState();
	bool CacheToDiscAlways() const { return m_cacheToDisc == CACHE_ALWAYS; }
	void SetCacheToDisc(CACHE_TYPE cacheToDisc) { m_cacheToDisc = cacheToDisc; }
	bool CacheToDiscIfSlow() const { return m_cacheToDisc == CACHE_IF_SLOW; }

	// windowID id of the window that's saving this list (defaults to 0)
	// return true if successful, false otherwise.
	bool Save(int windowID = 0);

	// Update an item in the item list
	// param item the new item, which we match based on path to an existing item in the list
	// return true if the item exists in the list (and was thus updated), false otherwise.
	bool UpdateItem(const CFileItem *item);

	bool HasSortDetails() const { return m_sortDetails.size() != 0; };

	// windowID id of the window that's loading this list (defaults to 0)
	// return true if we loaded from the cache, false otherwise.
	// sa Save,RemoveDiscCache
	bool Load(int windowID = 0);

	void FillInDefaultIcon();

	void RemoveDiscCache(int windowID = 0) const;

	int GetObjectCount() const;
	int GetFolderCount() const;
	int GetFileCount() const;
	int GetSelectedCount() const;

	bool AlwaysCache() const;

	void SetContent(const CStdString& content) { m_content = content; }
	const CStdString& GetContent() const { return m_content; }

private:
	void FillSortFields(FILEITEMFILLFUNC func);

	VECFILEITEMS m_items;
	MAPFILEITEMS m_map;

	bool m_fastLookup;
	SORT_METHOD m_sortMethod;
	SORT_ORDER m_sortOrder;
	CACHE_TYPE m_cacheToDisc;
	bool m_replaceListing;
	CStdString m_content;

	std::vector<SORT_METHOD_DETAILS> m_sortDetails;

	CCriticalSection m_lock;
};

#endif //CFILEITEM_H