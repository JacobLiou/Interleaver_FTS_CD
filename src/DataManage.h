// DataManage.h: interface for the CDataManage class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DATAMANAGE_H__55E55FDB_3FEA_4D5B_BA02_D138FBC9529A__INCLUDED_)
#define AFX_DATAMANAGE_H__55E55FDB_3FEA_4D5B_BA02_D138FBC9529A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CDataManage  
{
public:
	CDataManage();
	virtual ~CDataManage();
	bool ConnectionDatabase(LPTSTR ConStr); //Connect Database if success return true else false
	bool InitADO(); //Initialize Database
public:
	_ConnectionPtr p_Con;
	_RecordsetPtr p_Record;
	_CommandPtr p_Com;
};

#endif // !defined(AFX_DATAMANAGE_H__55E55FDB_3FEA_4D5B_BA02_D138FBC9529A__INCLUDED_)

