// AccessSQLCtrl.h: interface for the CAccessSQLCtrl class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ACCESSSQLCTRL_H__89020981_B3A0_41CC_902C_558DBDD03122__INCLUDED_)
#define AFX_ACCESSSQLCTRL_H__89020981_B3A0_41CC_902C_558DBDD03122__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "..\\include\\userdefined.h"

class CAccessSQLCtrl  
{
public:
	CAccessSQLCtrl();
	virtual ~CAccessSQLCtrl();

public:
	CString GetErrorMsg();
	BOOL InsertInterleaverTestStatus(pInterleaverStatus pProcessInfo);
	BOOL JudeTestStepExsit(pInterleaverStatus pProcessInfo);
	BOOL GetPaperlessURLInfoByTestProcess(LPCSTR lpstrProcess,CString& strURL);
	BOOL GetTestProcessInfoByCode(pInterleaverAtdProcessInfo pProcessInfo);
	BOOL GetProcessInfoByPN(stInterleaverAtdProcessInfo stInfo,pInterleaverProcessInfo pProcessInfo,int& nCount);
	BOOL GetParamFlagInfoByPN(LPCSTR lpstrPN,pInterleaverTestParam pTestParamInfo,int &nCount);
	BOOL GetTestStatusByTestStep(pInterleaverStatus pData);
	BOOL GetSystemConfigInfo(pInterleaverSystemConfigInfo pData);
	BOOL GetSWSScanDataPathByProcess(pInterleaverProcessInfo pProcessInfo,int nType,CString& strPath);
private:
	CString m_strErrorMsg;

};

#endif // !defined(AFX_ACCESSSQLCTRL_H__89020981_B3A0_41CC_902C_558DBDD03122__INCLUDED_)
