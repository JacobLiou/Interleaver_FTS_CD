//support two serial 
#ifndef INIFILE_H_
#define INIFILE_H_

#define INI_DFT_UINT	(539174682)// Default value to return if the key name cannot be found
#define KEY_V_STR_SIZE	(1024)		// key value string size (max size, enough?)
#define SECT_CONTENTS_SIZE	(2048)	// the size for all keys & keyvalues of one section

#define CHECK(isTrue)  if(!isTrue)\
{\
	return FALSE;\
}

class CIni
{
public:
	//Set Ini File Path in string 
	BOOL SetFile(LPCTSTR sFile) 
	{ 
		m_sFile = sFile; 
		return IsFileExist(); 
	}

	//Set Ini File Path in string_ID 
	BOOL SetFile(INT nID_sFile) 
	{ 
		m_sFile.LoadString(nID_sFile); 
		return IsFileExist(); 
	}
	// Read the whole section contents
	// provide SECT_CONTENTS_SIZE mem for lpstr before using this func
	// pls divide the return lpstr manually
	BOOL RdSect(LPSTR lpstr) 
	{ 
		DWORD dwRet = GetPrivateProfileSection(m_sSect,lpstr,SECT_CONTENTS_SIZE,m_sFile);
		return (dwRet!=SECT_CONTENTS_SIZE-2);
	}

public:
	// specify section
	// return false if specified section has no key at all
	BOOL SetSect(LPCTSTR sSect)
	{ 
		m_sSect = sSect; 
		return IsSectHasKey(); 
	}
	BOOL SetSect(INT nID_sSect) 
	{ 
		m_sSect.LoadString(nID_sSect); 
		return IsSectHasKey();
	}

// read/write func.
// return false if sth's wrong

	// read key value in string
	BOOL RdStr(LPCTSTR sKey,CString& sKeyV) 
	{
		DWORD dwRet = GetPrivateProfileString(m_sSect,sKey,NULL
			,sKeyV.GetBuffer(KEY_V_STR_SIZE),KEY_V_STR_SIZE,m_sFile);
		sKeyV.ReleaseBuffer();
		return (dwRet!=0);
	}
	BOOL RdStr(INT idKey,CString& sKeyV)
	{ 
		s.LoadString(idKey); 
		return RdStr(s,sKeyV);
	}
	// provide KEY_V_STR_SIZE mem for pKeyV before using this pair of func.s
	BOOL RdStr(LPCTSTR sKey,LPSTR pKeyV) 
	{
		DWORD dwRet = GetPrivateProfileString(m_sSect,sKey,NULL,pKeyV,KEY_V_STR_SIZE,m_sFile);
		return (dwRet!=0);
	}
	BOOL RdStr(INT idKey,LPSTR pKeyV) 
	{ 
		s.LoadString(idKey); 
		return RdStr(s,pKeyV); 
	}
	
	// read key value in integer
	// nKeyV won't be changed if fail to retrieve it.
	BOOL RdInt(LPCTSTR sKey,INT& nKeyV) 
	{
		INT nTmpKeyV = GetPrivateProfileInt(m_sSect,sKey,INI_DFT_UINT,m_sFile);
		if(nTmpKeyV==INI_DFT_UINT) 
		{
			return FALSE;
		} 
		else 
		{
			nKeyV = nTmpKeyV;
			return TRUE;
		}
	}
	BOOL RdInt(INT idKey,INT& nKeyV)
	{ 
		s.LoadString(idKey); 
		return RdInt(s,nKeyV); 
	}

		// read key value in integer
	// nKeyV won't be changed if fail to retrieve it.
	BOOL RdUint(LPCTSTR sKey,UINT& nKeyV) 
	{
		UINT nTmpKeyV = GetPrivateProfileInt(m_sSect,sKey,INI_DFT_UINT,m_sFile);
		if(nTmpKeyV==INI_DFT_UINT) 
		{
			return FALSE;
		} 
		else 
		{
			nKeyV = nTmpKeyV;
			return TRUE;
		}
	}
	BOOL RdUint(INT idKey,UINT& nKeyV)
	{ 
		s.LoadString(idKey); 
		return RdUint(s,nKeyV); 
	}
	// write key value in string
	BOOL WtStr(LPCTSTR sKey,LPCTSTR sKeyV) 
	{ 
		return WritePrivateProfileString(m_sSect,sKey,sKeyV,m_sFile); 
	}
	BOOL WtStr(INT idKey,LPCTSTR sKeyV) 
	{ 
		s.LoadString(idKey);
		return WtStr(s,sKeyV); 
	}
	BOOL WtStr(INT idKey,INT idKeyV)
	{ 
		s.LoadString(idKeyV); 
		return WtStr(idKey,s);
	}

	// write key value in integer
	BOOL WtInt(LPCTSTR sKey,INT nKeyV) 
	{ 
		s.Format("%d",nKeyV); 
		return WtStr(sKey,s); 
	}
	BOOL WtInt(INT idKey,INT nKeyV) 
	{ 
		s.LoadString(idKey); 
		return WtInt(s,nKeyV); 
	}
		// write key value in integer
	BOOL WtUint(LPCTSTR sKey,UINT nKeyV) 
	{ 
		s.Format("%u",nKeyV); 
		return WtStr(sKey,s); 
	}
	BOOL WtUint(INT idKey,UINT nKeyV) 
	{ 
		s.LoadString(idKey); 
		return WtUint(s,nKeyV); 
	}

protected:
	CString m_sFile,m_sSect,s;
	// to see if the file exists or not
	BOOL IsFileExist() 
	{
		DWORD dwFlag = GetFileAttributes(m_sFile);
		return ((dwFlag==(~0))||(dwFlag&FILE_ATTRIBUTE_DIRECTORY))?FALSE:TRUE;
	}
	// to see if the section has any key or not
	BOOL IsSectHasKey() 
	{
		DWORD dwRet = GetPrivateProfileSection(m_sSect,s.GetBuffer(KEY_V_STR_SIZE)
			,KEY_V_STR_SIZE,m_sFile);
		s.ReleaseBuffer();
		return (dwRet!=0);
	}

public:

};



#endif	// #ifndef INIFILE_H_
