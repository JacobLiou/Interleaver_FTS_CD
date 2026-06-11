// TLSPMScan.h: interface for the CTLSPMScan class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TLSPMSCAN_H__B2AC04DD_D572_46B9_A0D1_DA647021FAED__INCLUDED_)
#define AFX_TLSPMSCAN_H__B2AC04DD_D572_46B9_A0D1_DA647021FAED__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "..\\include\\hearder.h"
#include "..\\include\\\Aglient81960A.h"
#include "..\\include\\N774X.h"
#include "..\\include\\AlgorithmFunction.h"

class DLLEXPORT CTLSPMScan  
{
public:
	CTLSPMScan();
	virtual ~CTLSPMScan();
	//是否保存原始扫描数据
    void SetScanRawDataEnable(BOOL bSave);
	//保存扫描原始数据
	BOOL SaveScanRawData(int nScanIndex,int nChannel,double*pdbWL,double*pdbReadPower,int nPointCount);
	//初始化激光器和功率计句柄
	void InitDeviceHandle(void* pTLSHandle,void* pPMHandle);
	//扫描初始化函数
	BOOL PrepareScan(long pSetInfo);
	//获得错误信息函数
	CString GetLasterror();
	//获得扫描结果函数
	BOOL ExecuteScan(POp816XRawData pRawData);
	//设置扫描多次功率Range变化offset
	void SetScanRangeOffset(int nOffset);
protected:
	void SetScanParamStruct(PScanParam pData);
	CAglient81960A * m_pTLS;
	CN774X * m_pPM;
	stScanParam  m_ScanParam;
	CString m_strMsg;
	CAlgorithmFunction m_algorth;
	int m_nPMRangeOffset;
	BOOL m_bSaveScanRawData;
};

#endif // !defined(AFX_TLSPMSCAN_H__B2AC04DD_D572_46B9_A0D1_DA647021FAED__INCLUDED_)
