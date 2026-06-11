#ifndef  __HEARDER_H__

#define  __HEARDER_H__

#ifndef DLLEXPORT
#define DLLEXPORT   __declspec( dllexport )
#endif
#ifndef DllImport
#define DllImport   __declspec( dllimport )
#endif

#include "visa.h"
#include "math.h"
#pragma  comment(lib,"visa32.lib")

enum eDevComType{T_GPIB=0,T_NET,T_USB,T_SERIAL};
enum eDevType{TAG_TLS=0,TAG_PM,TAG_VOA,TAG_OSA};
#define   DtValid_Range -35 

//设备设置参数结构体
typedef struct tagDeviceInitalInfo 
{
	int nComType;         //通信方式类型：0 - 代表GPIB, 1 - 代表NET, 2 - 代表USB, 3 - 代表Serial
	int nDevIndex;        //设备中GPIB、TCPIP、ASRL索引号
	CString strAddress;   //通信地址
}stDeviceInital,*pDeviceInital;
//Slot信息结构体
typedef struct tagSlotInfo 
{
	char szSlotCaption[MAX_PATH]; //slot模块描述
	int  nChanelCout;             //slot模块含有几个channel
	int  nCurSlotIndex;           //当前Slot号
	int  nCurChannel;             //当前channel号
	BOOL bOnline;                 //当前Slot是否在线,0代表在线，1代表不在线
	int  nDeviceType;            //MainFrame设备类型
}stSlotInfo,*pstSlotInfo;
//MainFrame信息结构体
typedef struct tagMainFrame
{
	char szMainFrame[MAX_PATH];  //MainFram名称
	int  nBeginSlotIndex;        //Slot开始的索引
	int  nSlotCount;             //有多少个slot
    pstSlotInfo pSlot;
}stMainFrame,*pstMainFrame;

//定义设定扫描时激光器与功率及参数的结构体
//在原来的结构体的基础上重新定义
//将结构标准化
typedef struct tagScanParam
{                                 
	double	m_dblStartWL;            //扫描开始波长
	double  m_dblStopWL;             //扫描停止波长  
	double  m_dblStepSize;           //扫描步长                 
	int     m_nSpeed;                //扫描速度                
	double	m_dblTLSPower;           //激光器出光功率
	double  m_dblPWMPower; 		     //功率计探测功率
	DWORD	m_dwNumberOfScan;        //扫描次数
	DWORD	m_dwChannelNumber;       //扫描功率计通道
	DWORD	m_dwChannelCfgHigh;      //这里保留这两个参数，用来兼容8164采用高光或者低光进行扫描
	DWORD	m_dwChannelCfgLow;       //功率计读取通道扫描数据标志，0001--1，0010-2,0011-3  
	DWORD	m_dwSampleCount;         //扫描的点数                   
} stScanParam, *PScanParam;

//define a struct of get scan WL and Power Point
typedef struct tagOp816XRawData
{
	double		*m_pdblWavelengthArray;  // the array of WL
	PDWORD		m_pdwDataArrayAddr;      // the array of power point 
} stOp816XRawData, *POp816XRawData;

#endif
