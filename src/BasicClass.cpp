// BasicClass.cpp: implementation of the CBasicClass class.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "BasicClass.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CBasicClass::CBasicClass()
{

}

CBasicClass::~CBasicClass()
{

}
//////////////////////////////////////////////////////////
//函数说明：
//    获得当前程序运行路径
//Add by wanxin
//Time：20140416
///////////////////////////////////////////////////////////
CString  CBasicClass::ExtractFilePath()
{
	CString temp,strFileName;
	char szBuf[MAX_PATH];
	int pos = -1;
	GetModuleFileName(NULL,szBuf,MAX_PATH);
    strFileName = szBuf;
	pos = strFileName.ReverseFind('\\');
	temp = strFileName.Left(pos+1);
	return temp;
}
//////////////////////////////////////////////////////////
//函数说明：
//    根据输入的路径创建路径及文件夹
//Add by wanxin
//Time：20140416
///////////////////////////////////////////////////////////
void CBasicClass::CreateFullPath(CString strPath)
{
	if (-1 == GetFileAttributes(strPath))
	{
		int nPos = strPath.ReverseFind('\\');
		CreateFullPath(strPath.Left(nPos));
		CreateDirectory(strPath, NULL);
	}
	else
	{
		return;
	}
}
void CBasicClass::YieldToPeers()
{
	MSG	msg;
	while(::PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE))
	{
		if(!AfxGetThread()->PumpMessage())
			break;
	}
}
//////////////////////////////////////////////////////////////
//函数说明：
//    判断文件是否存在
//Add by  wanxin
////////////////////////////////////////////////////////////////
BOOL CBasicClass::IsTheFileExist(LPCTSTR lpstrFileName)
{
	BOOL          bFunctionOK = FALSE;
	HANDLE		  hResultFile = INVALID_HANDLE_VALUE;
	WIN32_FIND_DATA	winFindFileData;
	hResultFile = FindFirstFile(lpstrFileName, &winFindFileData);
	//the file is exist 
	if (hResultFile != INVALID_HANDLE_VALUE)
	{
		bFunctionOK = TRUE;	
	}
	else // the file is not exist
	{
		bFunctionOK = FALSE;
	}
	// clost the handle
	FindClose(hResultFile);
	return bFunctionOK;
}