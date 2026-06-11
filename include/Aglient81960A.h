// Aglient81960A.h: interface for the CAglient81960A class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_AGLIENT81960A_H__FB3EE3FC_7EB3_46C4_B84B_7DF694FA17B6__INCLUDED_)
#define AFX_AGLIENT81960A_H__FB3EE3FC_7EB3_46C4_B84B_7DF694FA17B6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "..\\include\\hearder.h"

class DLLEXPORT CAglient81960A  
{
public:
	//获得MainFrame信息
	BOOL GetMainFrameInfo(pstMainFrame pInfo);
	//获得扫描设置参数
	BOOL GetScanParameter(PScanParam pSettingParam);
	//设置扫描的起始波长
	BOOL SetScanWLRange(double dbWLStart,double dbWLStop);
	//获得模块波长最大、最小值
	BOOL GetTLSWLRange(double &dbWLMin,double &dbWLMax);
	//设置是否进行双向扫描
	void SetTwowayScan(BOOL bTwoway);
    //获得扫描的起始波长范围
	BOOL GetScanWLRange(double &dbStartWL,double &dbStopWL);
	//设置激光器扫描停止
	BOOL SetScanStop();
	//发送软trig，每发送一次扫描一次
	BOOL SendSoftTrig();
	//查询设备执行状态
	BOOL Completequery();
	//设置激光器出光功率单位  FALSE --- dBm， TRUE --- W
	BOOL SetTLSPowerUnit(BOOL bdBm);
	//获得激光器扫描波长
	BOOL GetLamdaScanWLResult(double* pdbWLAarry);
	//设置激光器开始扫描
	BOOL SetScanStart();
	//初始化激光器扫描
	BOOL PrepareScan(long lScanParam);
	//读取激光器波长
	BOOL ReadSetTLSWavelength(double &dbWL);
	//设置激光器波长
	BOOL SetTLSWavelength(double dblWavelength);
	//读取激光器出光功率
	BOOL ReadTLSPower(double &dbPower);
	//设置出光功率
	BOOL SetTLSPower(double dbPower);
	//打开激光器
	BOOL SetLaserOn(BOOL bOpen);
	//获得Slot信息
	BOOL GetSlotInfo(pstMainFrame pInfo);
	//初始化激光器
	BOOL InitalDeive();
	//打开设备
	void CloseDevice();	
	//打开激光器
	BOOL OpenDevice(); 
	//传入设备结构体，初始化设备的地址、通讯类型
	void SetDeviceParameter(pDeviceInital pInital);
	CAglient81960A();
	virtual ~CAglient81960A();
public:
	ViSession m_hAglient81960A;
private:
	BOOL JudgeScanParameter();
	BOOL DeviceStatusOK(ViStatus viStatus);
	void YieldToPeers();
    PScanParam  m_pScanParam;
	ViSession defaultRM;
	ViStatus status;
	stDeviceInital  m_stDeviceIniatal;
	stMainFrame     m_stMainFrameInfo;
	BOOL m_bTwowayScan;
	DWORD m_dwScanPointCount;
};

#endif // !defined(AFX_AGLIENT81960A_H__FB3EE3FC_7EB3_46C4_B84B_7DF694FA17B6__INCLUDED_)
