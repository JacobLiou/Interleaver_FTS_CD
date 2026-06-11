// WSSAutoTestSystem.h : main header file for the WSSAUTOTESTSYSTEM application
//

#if !defined(AFX_WSSAUTOTESTSYSTEM_H__1B770D38_5E67_4939_BEBA_DF4A5DA09A0C__INCLUDED_)
#define AFX_WSSAUTOTESTSYSTEM_H__1B770D38_5E67_4939_BEBA_DF4A5DA09A0C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemApp:
// See WSSAutoTestSystem.cpp for the implementation of this class
//
//权限结构体
typedef struct tagAuthorInfo 
{
	int nLoginEnable;
	int nTestEnable;
	int nConfigEnable;
    int nUserEnable;
	int nDatabseEnable;
}stAuthorInfo,*pstAutorInfo;

typedef struct  tagLogInfo 
{
	int nStaffNumber;
	CString strName;
	CString strPassword;
	CString strRole;
	stAuthorInfo author;
}stLogInfo,*pstLogInfo;

class CWSSAutoTestSystemApp : public CWinApp
{
public:
	CWSSAutoTestSystemApp();
	char c_database[128],c_user[128],c_password[128];
public:
	//int InitalNet();
	BOOL ConnectDataBase();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWSSAutoTestSystemApp)
	public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();
	//}}AFX_VIRTUAL

// Implementation
	//{{AFX_MSG(CWSSAutoTestSystemApp)
	afx_msg void OnAppAbout();
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WSSAUTOTESTSYSTEM_H__1B770D38_5E67_4939_BEBA_DF4A5DA09A0C__INCLUDED_)
