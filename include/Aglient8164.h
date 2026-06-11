// Aglient8164.h: interface for the CAglient8164Ctrl class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_AGLIENT8164_H__58C54F6C_69F6_49C3_BFB5_9F5DD57FC962__INCLUDED_)
#define AFX_AGLIENT8164_H__58C54F6C_69F6_49C3_BFB5_9F5DD57FC962__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "..\\include\\hearder.h"
#include "..\\include\\AlgorithmFunction.h"

class DLLEXPORT CAglient8164Ctrl  
{
public:
	//改变扫描Range
	BOOL ModifyScanRange(int nRange);
	//获得扫描的起始波长范围
	BOOL GetScanWLRange(double &dbStartWL,double &dbStopWL);
	//获得扫描设置参数
	BOOL GetScanParameter(PScanParam pSettingParam);
	//设置扫描的起始波长
	BOOL SetScanWLRange(double dbWLStart,double dbWLStop);
	//初始化功率计扫描参数
    BOOL PrepareSenseScan(long lScanParam,int nSlotIndex);
	//初始化激光器扫描参数
	BOOL PrepareScan(long lScanParam);
	//读取功率计扫描功率点
	BOOL getLambdaScanPMResult(int PWMChannel,double* pdbPMArry);
	//获得激光器扫描波长
	BOOL GetLamdaScanWLResult(double* pdbWLAarry);
	//发送软trig，每发送一次扫描一次
	BOOL SendSoftTrig();
	//设置功率计模块开始扫描
	BOOL SetPMScanBegin();
	//////////////////////////////////////////////////////////////////
	//执行扫描并获得扫描数据
	BOOL ExecuteScan(POp816XRawData pRawData);
	//设置功率计波长
	BOOL SetPWMWavelength(long lSlotIndex, double dblWavelength);
	//设置功率的单位  0 ---- dBm，1 ---- mw
	BOOL SetPWMUnit(long lSlotIndex, long lPWMUnit);
	//设置功率计的Range的模式   0 ---- manual， 1 ----- auto
	BOOL SetPWMRangeMode(long lSlotIndex, long bAtuo);
	//设置功率计平均采样时间
	BOOL SetPWMAverageTime(long lSlotIndex, double dblAvgTime);
	//读取功率计
	BOOL ReadPower(long lSlotIndex,double &dblPowerValue);
	//获得模块波长最大、最小值
	BOOL GetTLSWLRange(double &dbWLMin,double &dbWLMax);
	//设置是否进行双向扫描
	void SetTwowayScan(BOOL bTwoway);
	//设置激光器扫描停止
	BOOL SetScanStop();

	//查询设备执行状态
	BOOL Completequery();
	//设置激光器出光功率单位  FALSE --- dBm， TRUE --- W
	BOOL SetTLSPowerUnit(BOOL bdBm);
	//设置激光器开始扫描
	BOOL SetScanStart();
	//设置功率计停止扫描
	BOOL SetPMScanStop();
    //设置trig为ING模式
	BOOL SetTrigIngnore(int nChannel);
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
	//获得Slot信息类型
	BOOL GetSlotInfo(pstMainFrame pInfo);
	//获得MainFrame类型
	BOOL GetMainFrameInfo(pstMainFrame pInfo);
	//初始化激光器
	BOOL InitalDeive();
	//打开设备
	void CloseDevice();	
	//打开激光器
	BOOL OpenDevice(); 
	//传入设备结构体，初始化设备的地址、通讯类型
	void SetDeviceParameter(pDeviceInital pInital);
	CAglient8164Ctrl();
	virtual ~CAglient8164Ctrl();
public:
	ViSession m_hAglient81960A;
	int  m_nPMBeginSlotIndex;
private:
	BOOL JudgeScanParameter();
	BOOL DeviceStatusOK(ViStatus viStatus);
	void YieldToPeers();
	stMainFrame m_MainFrameInfo;
    PScanParam  m_pScanParam;
	ViSession defaultRM;
	ViStatus status;
	stDeviceInital  m_stDeviceIniatal;
	BOOL m_bTwowayScan;
	DWORD  m_dwScanPoint;
	CAlgorithmFunction  m_algorithm;
	
};

#endif // !defined(AFX_AGLIENT8164_H__58C54F6C_69F6_49C3_BFB5_9F5DD57FC962__INCLUDED_)
