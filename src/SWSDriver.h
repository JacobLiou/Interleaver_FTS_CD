// SWSDrvier.h: interface for the CSWSDriver class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SWSDRVIER_H__8401BDDB_E596_4333_9E43_C11E7A524014__INCLUDED_)
#define AFX_SWSDRVIER_H__8401BDDB_E596_4333_9E43_C11E7A524014__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "..\\include\\Extended\\Sws15100.h"
#include "..\\include\\Extended\\swsConst.h"
#include "..\\include\\userdefined.h"

class CSWSDriver  
{
public:
	CSWSDriver();
	virtual ~CSWSDriver();
	CString GetLastErrorMsg();
	void SetInitialInfo(pSWSInitialInfo pDataInfo);
	BOOL ConnectSWS();
	BOOL InitialSWS();
	BOOL SetSWSBand(unsigned short iBand);
	BOOL GetSWSChannelList(unsigned short* actChList,int &nCount);
	void setSWSUnits( unsigned short uhXunits, unsigned short uhYunits);
	void SetScanMode(int nSanType);
	BOOL DoScanReference(unsigned short chID);
	BOOL ExecuScan(unsigned short *chList, unsigned short uhNumChannels);
	BOOL GetSWSScanData(pSWSScanRawData pData);
	BOOL DisconnectSWS();
	BOOL SaveScanData(LPCSTR lpstrFileName,pSWSScanRawData *pData,int nChCount);
	BOOL triggerOneTrace();
	int  GetScanDataSize();

	
	void YieldToPeers();
private:
	CString m_strErrorMsg;
	int  m_nScanMode;
	pSWSInitialInfo m_pSetInfoPtr;
	

};

#endif // !defined(AFX_SWSDRVIER_H__8401BDDB_E596_4333_9E43_C11E7A524014__INCLUDED_)
