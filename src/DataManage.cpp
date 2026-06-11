// DataManage.cpp: implementation of the CDataManage class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DataManage.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDataManage::CDataManage()
{

}

CDataManage::~CDataManage()
{
	if (p_Com != NULL)
	p_Com.Release();
	if (p_Record != NULL)
	p_Record.Release();
	if (p_Con != NULL)
	p_Con.Release();
}

bool CDataManage::ConnectionDatabase(LPTSTR ConStr)
{
	try
	{
		if (p_Con->State == adStateOpen)
			p_Con->Close();
		p_Con->ConnectionString = ConStr;
		p_Con->Open(_T(""),_T(""),_T(""),-1);
	}
	catch(_com_error&e)
	{
		AfxMessageBox(e.Description(),64,0);
		return false;
	}
	return true;
}

bool CDataManage::InitADO()
{
	try
	{
		p_Con.CreateInstance(__uuidof(Connection));
		p_Com.CreateInstance(__uuidof(Command));
		p_Record.CreateInstance(__uuidof(Recordset));
	}
	catch(...)
	{
		return false;
	}
	return true;
}