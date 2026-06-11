// N774X.h: interface for the CN774X class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_N774X_H__40E694F9_69D5_48EF_BA53_0F27281BD998__INCLUDED_)
#define AFX_N774X_H__40E694F9_69D5_48EF_BA53_0F27281BD998__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "..\\include\\hearder.h"

class DLLEXPORT CN774X  
{
public:
	//改变扫描功率计Range
	BOOL ModifyScanRange(int nRange);
	//设置功率计扫描模式Log为stop状态
	BOOL SetPMScanStop();
	//设置功率计的Range，单位：dBm   N7744只有+10、0、-10、-20、-30几个range
	BOOL SetPMRange(long lSlotIndex,int nRange);
	//发送设备状态设置状态
	BOOL Completequery();
	//设置Trig为ign模式
	BOOL SetTrigIngnore(int nChannel);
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
	//获得功率计扫描结果
	BOOL getLambdaScanPMResult(int PWMChannel,double* pdbPMArry);
	//设置功率开始扫描状态
	BOOL SetPMScanBegin();
	//初始化扫描
	BOOL PrepareScan(long lScanParam);
	void InitDevice();
	//关闭设备
	void CloseDevice();
	//打开设备
	BOOL OpenDevice();
	//传入设备结构体，初始化设备的地址、通讯类型
	void SetParameter(pDeviceInital pInital);
	CN774X();
	virtual ~CN774X();
public:
	ViSession m_hN774X;
private:
	BOOL DeviceStatusOK(ViStatus viStatus);
	void YieldToPeers();
    PScanParam  m_pScanParam;
	ViSession defaultRM;
	ViStatus status;
	stDeviceInital  m_stDeviceIniatal;
};

#endif // !defined(AFX_N774X_H__40E694F9_69D5_48EF_BA53_0F27281BD998__INCLUDED_)
