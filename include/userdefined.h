#ifndef  __USERDEFINED_HEADER__
#define  __USERDEFINED_HEADER__

#define  INTERLEAVERPROCESSCOUNT  20
#define  MAXSETTEMPERATURE 10
#define  MAX_PORT_COUNT   10
#define  MAX_LC_COUNT     10
#define  ONESTATIONMAXDEVICENUM 10
#define  WSSMODULECOUNT 4
#define  HEATERCOUNT 3
#define  PIDCOUNT    9  
#define  SWITCHCOUNT 4
#define  SWITCHPORTCOUNT 9


#define DATA_FACTOR 1000.0
#define  BW_NUM     8

#define  PORT_MAX					4

#define  PORT1						3
#define  PORT2						2
#define  PORT3						1
#define  PORT4						0
#define  LIGHT				   	 2.99792458E8


#define  MAX_PARAM_COUNT 64

//设置保存数据类型
enum{
	SAVEDATATOLOCAL=0,
		SAVEDATATOSERVER =1,
		SAVERDATATOLOCALANDSERVER =2,
};
//设备通讯类型
enum{
	DEV_NOUSE=0,
		DEV_GPIB=1,
		DEV_SERIAL =2,
		DEV_NET =3,
		DEV_USB =4
};
enum{
	SCAN_TYPE_REF = 0,
		SCAN_TYPE_ALPHA = 1,
		SCAN_TYPE_PDL = 2,
		SCAN_TYPE_NOPDL = 3,
};
enum{
	LCTEMPSTABLE =0,
		SEARCHTP,
		CALALLPORTIL,
		CALATTEN,
		OPTEST,
		FINALTEST,
};

#define COLOR_BLACK				RGB(0, 0, 0)
#define COLOR_BLUE				RGB(0, 0, 255)
#define COLOR_GREEN				RGB(0, 255, 0)
#define COLOR_RED				RGB(255, 0, 0)
#define COLOR_YELLOW			RGB(255, 255, 0)
#define COLOR_LIGHT_BLUE		RGB(0, 255, 255)
#define COLOR_PINK				RGB(255, 0, 255)
#define COLOR_WHITE				RGB(255, 255, 255)
#define COLOR_ORANGE			RGB(255, 97, 0)
#define COLOR_NAVY_BLUE			RGB(25, 25, 112)
#define COLOR_PURPLE			RGB(160, 32, 240)


struct TempArry 
{
	double dbSetValue;
	double dbDiff;
};
typedef TempArry CalSetTemp;
typedef TempArry VerifySetTemp;



//定标参数设置结构体定义
typedef struct CalParamSetting
{
	double dbMinTemp;                              //循环箱最小设置温度
	double dbMaxTemp;                              //循环箱最大设置温度
    int    nAttenCalPortCount;                     //衰减定标Port总数 
	int    nTPFittingCount;                        //拐点Fitting拟合温度总数
	int    nAttenFittingCount;                     //衰减Fitting拟合温度总数
	int    nCalTempCount;                          //定标温度总数
	int    nVerTempCount;                          //终测温度总数
    int    pnCalPort[MAX_PORT_COUNT];              //衰减定标Port
	double pdbTPFittingTemp[MAXSETTEMPERATURE];    //拐点Fitting温度	
	double pdbAttenFittingTemp[MAXSETTEMPERATURE]; //衰减Fitting温度
	CalSetTemp stCalTemp[MAXSETTEMPERATURE];       //定标温度	
	VerifySetTemp stVerTemp[MAXSETTEMPERATURE];    //验证温度
}stCalParamSetting,*pstCalParamSetting;

//模块当先运行状态信息
typedef struct tagModuleStatusInfo
{
	double dbCurrentLCTemp;                    //LC的温度
	double dbCurrentV;                         //模块的电压
	int nPCBAType;                             //PCBA的类型
	CString strFWVersion;                      //FW版本
	CString strHWVersion;                      //硬件版本
	CString strHWData;                         //硬件生产日期
	CString strFWData;                         //FW 日期
	WORD    wMasterVersion;                    //主MCU版本
	WORD    wSlaveVersion;                     //从MCU版本
	WORD    wHeaterVersion;                    //Heater版本
	int     nHeaterState[HEATERCOUNT];         //Heater状态
	double  dbHeaterTotalPower[HEATERCOUNT];   //Heater转换效率
	double  dbHeaterTemperature[HEATERCOUNT];  //Heater温度数组
	int     nPIDValue[PIDCOUNT];               //控制Heater的PID系数,0、1、2控制Heater 1
}stModuleStatus,*pModuleStatus;                //3、4、5控制Hearter2，6、7、8控制Heater 3
//与测试相关的配置信息
typedef struct tagCfgConfigInfo 
{
	CString strBasicInfoFile;        //基本信息文件路径
	CString strMappingFile;          //Mapping File路径
	CString strPortDefineFile;       //Port Define File路径
	CString strTPConfigFile;         //定标拐点File路径
	CString strPortVsDacFile;        //Port vs Dac File路径
	CString strFWFile;               //Firmware File路径
	CString strBootFile;             //Boot文件路径
	CString strCalCfgFile;           //定标配置文件路径
	CString strFinalTestFile;        //终测配置文件路径
	CString strAdjustFile;           //优化拐点配置文件路径
	CString strCommandFile;          //Command信息路径
}stCfgConfigInfo,*pCfgConfigInfo;

//WSS模块产品的基本信息
typedef struct tagWSSBaseInfo
{
	int  nFreType;                      //模块带宽类型   0 - 代表100G  1 - 代表50G 
	int  nCellCount;                    //LC总数
	int  nPortCount;                    //产品Port总数
	int  nCustomPortCount;              //客户Port总数
	int  nChannelCount;                 //产品channel总数
	int  nModuleType;                   //模块类型，根据客户spec不同设置不同
	char  szPartNumber[50];             //模块PN
	char  szModuleSN[50];               //SN
	char  szWSSCaption[50];             //产品类型	
	stModuleStatus m_Status;            //模块当前状态结构体
}stWSSModuleBaseInfo,*pWSSModuleBaseInfo;

//Mapping结构体
typedef struct tagDACIndexMap
{
	int nAttenIndex;               //Atten pin
	double dblFreq;                //ITU频率
	int  nTestChannel;             //校准测试定义channel
	int  nCustomMapIndex;          //客户spec定义channel
	DWORD dwCustomChannelUseFlag;  //用于标识用户是否使用该通道，后续扩展用二进制 位表示单个通道
	int nSWIndex[MAX_LC_COUNT];    //Switch pin
}STDACIndexMap, *PDACIndexMap;

//LC对应Port的最大设定DAC信息
typedef struct tagPortVsLCDAC
{
	int nPort;                    //当前Port索引
	int nLCIndex[MAX_LC_COUNT];   //所以LC索引对应数组
	int nMaxDac[MAX_LC_COUNT];    //最大设置DAC数组，与LC索引对应数组一一对应
} stPortVsLCMaxDac,*pPortVsLCMaxDac;

//LC拐点定标相关信息
typedef struct tagLCCalTurnPointInfo
{
	int nLCIndex;     //当前LC的索引
	int nMonitorPort; //定标时光路Port
	int nCalPort;     //定标时模块设置Port
	int nHighDac;     //定标设置最大电压
	int nLowDac;      //定标设置拐点电压
}stLCCalTurnPointInfo,*pLCCalTurnPointInfo;
//Port定义相关的信息
typedef struct tagPortDefineInfo
{
    int nPortIndex;            //Port索引
	int nTestEnable;           //是否测试
	int nPortDefine;           //Port 设置DAC定义 
	int nDownLoadEnable;       //是否下载数据
	double dbMinILRange;       //Port最小差损
	double dbMaxILRange;       //Port最大差损
	double dbUnifyRange;       //Unify offset
}stPortDefine,*pPortDefine;

//与模块测试相关的结构体
typedef struct tagWSSTestInof
{
	stPortDefine        PortDefine[MAX_PORT_COUNT];     //Por Define信息
	stPortVsLCMaxDac    PortVsLCMaxDAC[MAX_PORT_COUNT]; //LC对应Port的最大设定DAC信息
	stLCCalTurnPointInfo LCCalInfo[MAX_LC_COUNT];       //LC拐点定标相关信息
}stWSSTestInfo,*pWSSTestInfo;

//开关盒结构体
typedef struct tagSwitchBoxInfo
{
	int nSwitchType;
	int nPortCount;
	int nExport[SWITCHCOUNT];
	int nSwitch[SWITCHCOUNT][SWITCHPORTCOUNT];
	
}stSwitchBox,*pstSwitchBox;

//定义找拐点过程结构体
typedef struct tagDACSample
{
	int nDACValue;             //DAC值
	double  dblLossAbsValue;   //差损值
	double  dbLCTemp;          //LC温度值
	double  dbHeater1Temp;     //Heater1 温度值
	double  dbHeater2Temp;     //Heater2 温度值
	double  dbHeater3Temp;     //Heater3 温度值
	double  dbVolatage;        //电压值
}stDACSample, *pstDACSample;

//扫描的结构体
typedef struct tagOpticalInit
{
	double			dbStartWL;      //起始波长
	double			dbStopWL;       //终止波长
	double			dbTLSPower;     //激光器出光功率
	double			dbScanStep;     //扫描步长
	double			dbPmPower;      //功率计接收功率
	BOOL			bPDL;           //是否做PDL扫描
	BYTE			byChannelCount; //扫描通道数
	BYTE			byScanCount;    //扫描次数
	DWORD			dwScanSlot;     //扫描的取数据标示
	double			dbAlpha;        //8169偏振角度
} stOpticalInit, *pstOpticalInit;

//与测试系统相关的
typedef struct tagSystemTestInfo 
{
	int nSaveDataType;              //保存数据类型变量
	int nTempDirEnable;             //中间测试文件保存开启开关
	stOpticalInit   scanInfo;       //扫描配置信息
	char szStationName[MAX_PATH];   //电脑地址
	char szLocalDir[MAX_PATH];      //本地保存路径
	char szServerDir[MAX_PATH];     //网络保存路径
	char szTempDir[MAX_PATH];       //临时文件保存路径
}stSystemTestInfo,*pstSystemTestInfo;

//设备结构体
typedef struct tagDeviceInfo
{
	int  nComType;                  //设备通讯类型  0--设备不使用，1--GPIB，2--SERIAL,3--NET,4--USB
	char szComAddress[50];          //设备地址
	char szDeviceName[MAX_PATH];    //设备名称
}stDeviceInfo,*pstDeviceInfo;
//工位信息结构体
typedef struct WorkStationInfo 
{
	int  nWorkStationIndex;                      //工位索引
	int  nDeviceCount;                           //设备数目
	int  nSeverDataEnable;                       //是否开启网络存储数据
    int  nTempDirEnalbe;                         //是否开启保存临时数据
	char szHost[MAX_PATH];                       //主机名称
	char szLocalDir[MAX_PATH];                   //本地路径
	char szServerDir[MAX_PATH];                  //网络路径
	char szTempDir[MAX_PATH];                    //临时保存文件路径
	stDeviceInfo Device[ONESTATIONMAXDEVICENUM]; //与设备相关的结构体  
}stWorkStation,*pstWorkStation;
//WSS模块通讯信息结构体
typedef struct tagWSSComInfo 
{
	char szComType[50];      //通信类型
	char szComAddrss[50];    //通信地址
}stWSSComInfo,*pstWSSComInfo;

////////////////////////////////////Interleaver相关定义////////////////////////////
//测试步骤相信信息结构体
typedef struct tagInterleaverProcessInfo 
{
	BOOL bDoOrNot;          //是否需要操作
	int  nNodeFlag;         //是否为节点最后一个步骤
	CString strPN;          //PN
	CString strStepCaption; //操作步骤
	CString strTemplateFlag;//操作步骤在无纸化模板中的标识
	CString strProcess;     //流程
	CString strNode;        //节点
	CString strTestType;    //测试类型
	CString strPortName;     //测试Port名称
	CString strTemplateFile; //导表模板文件名称
	bool bAllCH;
}stInterleaverProcessInfo,*pInterleaverProcessInfo;


typedef struct tagInterleaverSPECInfo 
{
	WORD wfreqstep;
	WORD wstartfreq;
	WORD wPortNumb;
	CString strProcess;     //新旧工艺
	CString strTestType;    //光纤类型
	WORD wTestdata;
	double dblpara[20];

}stInterleaverSPECInfo,*pInterleaverSPECInfo;

typedef struct tagInterleaverAtdProcessInfo
{
	CString strPN;
	CString strProcessName;
	CString strProcessCode;
	CString strTestProcess;
	CString strTemplateFile;
}stInterleaverAtdProcessInfo,*pInterleaverAtdProcessInfo;

//参数定义
typedef struct  ParamDef 
{
	CString strBandWidth; //参数名称
	double dbBandWidth;
	double dbValue;  //参数值
	double dbMin; //最小阈值
	double dbMax; //最大阈值
	CString strName; //参数名称
}stInterleaverParamDef,*pInterleaverParamDef;

typedef struct tagTestStepParam 
{
	int nParamCount;     //参数项总数
	CString strPortName; //Port名称
    stInterleaverParamDef stParamDef[MAX_PARAM_COUNT]; //Port包含参数项，目前最大支持32个
}stInterleaverTestStepParam,*pInterleaverTestStepParam;

typedef struct tagTestStepShowInfo
{
	int nPortCount;
	bool b1x4flag;
	int nstart;
	int nstop;
	stInterleaverTestStepParam stData[200];
}stTestStepShowInfo,*pTestStepShowInfo;
typedef struct tagTestInfoSPEC
{
	CString strPN;
	CString strSpecNo;
	int nParamCount;
	CString strParaName[40];
	double dblpara[2][40];
	double dblFSR;
	double dblShift;
}stTestInfoSPEC,*pTestInfoSPEC;

//相应PN对应参数配置结构体
typedef struct tagInterleaverTestParamFlag
{
	int nILFlag;        //IL参数标识
	int nRLFlag;        //回损参数标识
	int nDIRFlag;       //方向性参数标识
	int nShiftFlag;     //Shift参数方向标识
	int nISOFlag;       //隔离度参数标识
	int nPDLFlag;       //PDL参数标识
	int nRippleFlag;    //Ripple参数标识
	int nUniFlag;       //均匀性参数标识
	int nCDFlag;        //CD参数标识
	int nGDRFlag;       //GDR参数标识
	int nGDSFlag;       //GDS参数标识
	int nCrosstalkFlag; //串扰参数标识
	CString strPN;
	CString strStep;
	CString strProcess;
	CString strNode;
}stInterleaverTestParam,*pInterleaverTestParam;

//相应PN对应参数结果结构体
typedef struct tagTestParamResult 
{
	double dbIL;
	double dbRL;
	double dbDIR;
	double dbShift;
	double dbISO;
	double dbPDL;
	double dbRipple;
	double dbUni;
	double dbCD; 
	double dbGDR;
	double dbGDS; 
	double dbCrosstalk;
	CString strPN;
	CString strSN;
	CString strStep;
	CString strProcess;
	CString strNode;
}stInterleaverTestResult,*pInterleaverTestResult;

//相应PN对应测试步骤状态结构体
typedef struct tagTestStatus 
{
	int  nStepStatus;      //测试步骤状态
	CString strPN;        
	CString strSN;
	CString strStep;
	CString strProcess;
	CString strNode;
}stInterleaverStatus,*pInterleaverStatus;

//产品相关信息结构体
typedef struct tagProductInfo 
{
	BOOL bServerOn;			//数据是否存服务器上
	BOOL bLoacalOn;         //数据是否存本地上
	CString strPN;
	CString strSN;
	CString strLocalPath;
	CString strServerPath;
	
}stInterleaverProductInfo,*pInterleaverProductInfo;

//软件系统配置相关结构体
typedef struct tagSystemConfigInfo
{
	BOOL bServerOn;
	BOOL bLocalOn;
	CString strPN;
	CString strServerPath;
	CString strLocalPath;
	CString strPaperlessSNURL;
	
}stInterleaverSystemConfigInfo,*pInterleaverSystemConfigInfo;

typedef struct tagAtd_SerialNoInfo
{
	CString strSN;
	CString strPN;
	CString strPC;
	CString strPT;
	CString strSpecNo;
	CString strSpec;
	CString strSO;
	CString strProcessType;
	CString strUpProcessType;
	CString strError;
	
}stAtdSNInfo,*pAtdSNInfo;

typedef struct tagPortInfo
{
	int    nIndex;
	CString strPortName;
}stPortInfo,*pPortInfo;

typedef struct tagParamaInfo
{
	int    nIndex;
	double dbMinRange;
	double dbMaxRange;
	CString strParamName;
}stParamInfo,*pParamInfo;

typedef struct tagSplitInfo
{
	int nPortCount;
	int nParamCount;
	stPortInfo   portInfo[MAX_PORT_COUNT];
	stParamInfo  stInfo[MAX_PARAM_COUNT];
}stSplitInfo,*pSplitInfo;

////////////////////////////////////////
//SWS初始化信息结构体
typedef struct tagSWSInitialInfo
{
	int iBandSelection;
	int iTPS;
	unsigned short ChannelCount;
	unsigned short auhChannels[128];
	
	
}stSWSInitialInfo,*pSWSInitialInfo;

typedef struct tagSWSScanRawData
{
	int nDataSize;
	unsigned short chID;
	double *dpLam;
	double *dpMin;
	double *dbMax;
	double *dpAve; 
    double *dpPdl; 
}stSWSScanRawData,*pSWSScanRawData;


#define ILMODE	1
#define PDLMODE	2

#define	MAX_POLARIZATIONS	5
#define BAND_ID_TO_CHAR_INI(b)	b==BAND_S?"S":b==BAND_C?"\0":b==BAND_L?"L":b==BAND_S_EXT?"Sx":b==BAND_CL_ONE?"CL":"\0"
#define BAND_MAXPOINTS_DEF(b)	b==BAND_S?26000:b==BAND_C?17500:b==BAND_L?28700:b==BAND_S_EXT?41000:b==BAND_CL_ONE?36000:17500


typedef struct tagFinalData
{
	//min&max IL for All channels
	double	dblMaxILAllPort;
	double	dblMinILAllPort;
		double	dblavgMaxILAllPort;
	double	dblavgMinILAllPort;
	DWORD	dwMaxILAllPortIndex;
	DWORD	dwMinILAllPortIndex;
	
	//min&max IL for Port
	double*	dblMaxILPort;
	double*	dblMinILPort;
	DWORD*	dwMaxILPortIndex;
	DWORD*	dwMinILPortIndex;
	double*	dblSumILPort;
	
	//min&max ISO for All channels
	double	dblMinAdjAllPort;
	double	dblMinNonAdjAllPort;
	DWORD	dwMinAdjAllPortIndex;
	DWORD	dwMinNonAdjAllPortIndex;
	
	//Port ISO
    double	*dblMinPortISO;

	//Min Passband-half
	double*	dblMinPassband_half;
	DWORD*	dwMinPassbandIndex_half;

		//Min Passband
	double*	dblMinPassband;
	DWORD*	dwMinPassbandIndex;
	
	//Max Ripple for All channel
	double	dblMaxRippleAllPort;
	DWORD	dwMaxRippleAllPortIndex;
	
	//Max Shopband for All channel
	double	dblMinstopBandAllPort;
	DWORD	dwMinstopBandAllPortIndex;
	
	//Max Ripple for Port
	double*	dblMaxRipplePort;
	DWORD*	dwMaxRipplePortIndex;
	
	//Max PDL for All channels
	double	dblMaxPDLAllPort;
	DWORD	dwMaxPDLAllPortIndex;
	
	//Max PDL for Port
	double*	dblMaxPDLPort;
	DWORD*	dwMaxPDLPortIndex;
	
	//Uniformity
	double	dblUniformityAllPort;
	
	//WDL for Port
	double*	dblWDLPort;
} STFinalData, *PSTFinalData;

typedef struct tagParameter
{
	//Index information
	double	dblStartFre;
	double	dblStopFre;
	double	dblInputspacing;
	double	dblOutputspacing;
	DWORD	dwTotalChannel;
	double  dblcheckspacing;
    bool  bpdlunifor;
	bool bTDLtoall;
	DWORD dwcheckrow;
	double dblcheckIL;
	DWORD   dwcheckmodule;
		DWORD dwABrow;
	double dblABIL;
DWORD   dwABmodule;
	//Parameter Offset
	double	dblIL_Offset;
	double dblBW_Offset;
	double	dblRipple_Offset;
	double	dblPDL_Offset;
	double	dblAdj_ISO_Offset;
	double	dblNon_Adj_ISOOffset;
	double	dblWDL_Offset;
	DWORD   dwMAXDataType;
	DWORD   dwMINDataType;
	DWORD   dwDataType;

	//Passband 
	double	dblFirstPassband;
	double	dblSecondPassband;
	double	dblThirdPassband;
	double	dblFourthPassband;
	double	dblFifthPassband;
	double	dblSixthPassband;
	double  dblSeventhPassband;

	double	dblFirstPassband_Value;
	double	dblSecondPassband_Value;
	double	dblThirdPassband_Value;
	double	dblFourthPassband_Value;
	double	dblFifthPassband_Value;
	double	dblSixthPassband_Value;
	double  dblSeventhPassband_Value;

	double	dblFirstPassband_Value_half;
	double	dblSecondPassband_Value_half;
	double	dblThirdPassband_Value_half;
	double	dblFourthPassband_Value_half;
	double	dblFifthPassband_Value_half;
	double	dblSixthPassband_Value_half;
	double  dblSeventhPassband_Value_half;





//by dongm
	double  dblFirststopband;
	double	dblSecondstopband;
	double	dblThirdstopband;
	double	dblFourthstopband;
	double	dblFifthstopband;
	double	dblSixthstopband;

	double  dblFirststopband_Value;

	//ISOband 
	double	dblISO_First_band;
	double	dblISO_Second_band;
	double	dblISO_Third_band;
	double	dblISO_Fourth_band;
	double	dblISO_Fifth_band;
	double	dblISO_Sixth_band;

	double	dblISO_First_band_Value;
	double	dblISO_Second_band_Value;
	double	dblISO_Third_band_Value;
	double	dblISO_Fourth_band_Value;
	double	dblISO_Fifth_band_Value;
	double	dblISO_Sixth_band_Value;

	
	double dblISO_Offset;
	bool   bISOON;
	DWORD   dwISOindex;
	double dblmuxiso;
	double dbldemuxiso;
	double dblisochange;

		//PortISOband 
	double	dblPortISO_First_band;
	double	dblPortISO_Second_band;
	double	dblPortISO_First_band_Value;
	double	dblPortISO_Second_band_Value;

	//CrossTalkband 
	double	dblCrossTalk_First_band;
	double	dblCrossTalk_Second_band;
	double	dblCrossTalk_Third_band;
	double	dblCrossTalk_Fourth_band;
	double	dblCrossTalk_Fifth_band;
	double	dblCrossTalk_Sixth_band;

	double	dblCrossTalk_First_band_Value;
	double	dblCrossTalk_Second_band_Value;
	double	dblCrossTalk_Third_band_Value;
	double	dblCrossTalk_Fourth_band_Value;
	double	dblCrossTalk_Fifth_band_Value;
	double	dblCrossTalk_Sixth_band_Value;
/*
	MaxIL_Value=0.5
MinIL_Value=0.5
PDL_Value=0.5
Uniformity_Value=0.5
MinShift_Value=0.5
MaxShift_Value=0.5
WDL_Value=0.5
Ripple_Value=0.5
*/

	double	MaxIL_Value;
	double	MinIL_Value;
	double	PDL_Value;
	double	Uniformity_Value;
	double	MinShift_Value;
	double	MaxShift_Value;
	double	WDL_Value;
	double	Ripple_Value;

	//Excel Parameter
	DWORD	dwDateRow;
	double dblHighT;
	double dblLowT;
	double dblRoomT;
} STParameter, *PSTParameter;


typedef struct tagOp816XScanParam
{		
	DWORD	m_dwSize;	
	double	m_dblStartWL, m_dblStopWL, m_dblStepSize;		
	double	m_dblTLSPower, m_dblPWMPower;
	DWORD	m_dwNumberOfScan;
	DWORD	m_dwChannelNumber;
	DWORD	m_dwChannelCfgHigh, m_dwChannelCfgLow;	
	DWORD	m_dwSampleCount;
}stOp816XScanParam;


typedef struct tagAutoScanParam
{	
	BOOL	m_bReference;
	BOOL	m_bDoPDL;
	
	DWORD	m_dwSize;           // no use here
	DWORD	m_dwSlotIndex;      // no use here
	DWORD	m_dwChannelIndex;   // no use here
	
	double  m_dblAlphaValue;   // alpha search value
	
	stOp816XScanParam	m_8164ScanParam;
}stAutoScanParam, *PAutoScanParam;

typedef struct ChannelInfo
{
	DWORD   index;
	DWORD   length;
	DWORD   SweepCount;
	DWORD*  point[MAX_PATH];
}ChannelPoint;

// max or min il 
typedef struct _max_min_il
{	   
	   DWORD    max;       // max IL value
	   DWORD    max_index; // max IL index
	   DWORD    min;       // min Il value
	   DWORD    min_index; // min IL index	
	   DWORD    avgIL;       // AVg IL value
	   // 2005-11-26 add by yangjie
	   DWORD   m_dwStartIndex;  // the max and min IL index range
	   DWORD   m_dwStopIndex;
	   
	   // 2005-11-28 add by yangjie
	   DWORD   m_dwPortIndex;  // the channel index that test in the desired port
	   
	   // 2006-03-02 added by yangjie, record the 
	   // Concave(|_|) ==> Pass; Convex(|-|) ==> Block
	   // IL: 0dB min atten; 50 dB Max Atten
	   BOOL    m_bConcave;  
	   
}info_il;

typedef struct FileInfo
{
	   PAutoScanParam   point_head;
	   DWORD			length_head;
	   
	   double*			point_Fre;
	   double*			point_Fre2;
	   DWORD			length_wl;
	   
	   ChannelPoint info_channel; 
}info_file;


//  Center wavelength at 3dB down
typedef struct _cw
{
	   double	right;          // righ wavelength (nm)
	   double   right_frequency;
	   DWORD	right_index;
	   double	left;           // left wavelength
	   double   left_frequency;	
	   DWORD	left_index;	   
	   double	cw;
	   double   right_frequency_half;
	    double   left_frequency_half;
		  DWORD	left_index_half;	 
		    DWORD	right_index_half;
		//right_index_half
	   //double    Half_frequency;
}info_cw;


typedef struct _ITU
{
	double	value;        // frequency
	double	value_wl;     // wavelength
	int	    channel_num;  // channel number
}info_itu;

typedef struct _data_excel
{
	double    itu;           // the value of itu
	int       m_dwPortIndex;  // 2005-11-28 added by yangjie, only used for WSS
	double	  wl;            // Wavelength
	double    wl_accuracy;   // WL Accuracy 
    double	  il_avg;         //avg IL
	double	  il_min;		 //MIN IL
	double    il_max;        // MAX IL
	double    ripple;        // Ripple
	double    bw_05;         // Bandwidth (0.5db,1db,3db)
	double    bw_1;
	double    bw_3;
	double    bw_10;
	double	  bw_1705;	//add by chaoli
	double    bw_20;
	double	  bw_25;	//add by chaoli

		double    bw_05_half;         // Bandwidth (0.5db,1db,3db)
	double    bw_1_half;
	double    bw_3_half;
	double    bw_10_half;
	double	  bw_1705_half;	
	double    bw_20_half;
	double	  bw_25_half;	

	double    bw_05_half_left;         // Bandwidth (0.5db,1db,3db)
	double    bw_1_half_left;
	double    bw_3_half_left;
	double    bw_10_half_left;
	double	  bw_1705_half_left;	
	double    bw_20_half_left;
	double	  bw_25_half_left;	

	double    bw_05_half_right;         // Bandwidth (0.5db,1db,3db)
	double    bw_1_half_right;
	double    bw_3_half_right;
	double    bw_10_half_right;
	double	  bw_1705_half_right;	
	double    bw_20_half_right;
	double	  bw_25_half_right;

	double    pdl_5;		   // PDL(0-5dB Att,5-10dB Att)
	double    pdl_10;
	double    iso_adj;       // Isolation(Adjacent channel ,Non-Adjacent channel )
	double    iso_non_adj;
	double    rl_min;   // Min RL
	double	  stopBand;
	double	  Total_iso_First_Value;
	double	  Total_iso_Second_Value;
	double	  Total_iso_Third_Value;
	double	  Total_iso_Fourth_Value;
	double	  Total_iso_Fifth_Value;
	double	  Total_iso_Sixth_Value;

    double	  Portiso_First_Value;
	double	  Portiso_Second_Value;
		double	  Total_Portiso_First_Value;
	double	  Total_Portiso_Second_Value;

	double	  iso_First_Value;
	double	  iso_Second_Value;
	double	  iso_Third_Value;
	double	  iso_Fourth_Value;
	double	  iso_Fifth_Value;
	double	  iso_Sixth_Value; //add by chaoli
	
}info_excel;

typedef struct _ChannelInfo
{
	BOOL     m_bConcave;       // This is the flag for the structure info_cw 
	DWORD    m_dwITUFrequency; // ITU Frequency(GHz)   
	DWORD    m_dwPortIndex;    // Port Index  
	double    m_fIL;            // Insertion Loss value	   	 
	info_cw  m_stCWInfo[3];    // Please the see the CW data structure	   
}stChannelInfo, *PChannelInfo;

typedef struct ChannelSummerize
{	
	double	dblMinIL;
	double	dblMaxIL;
	double	dblavgMinIL;
	double	dblavgMaxIL;
	double	dblUniforminty;
	double	dblPDL;
	double	dblMinRipple;
	double	dblMaxRipple;
	double	dblMinShift;
	double	dblMaxShift;
	double dblFSR;
	double	dblFirstAdjISO;
	double	dblSecondAdjISO;
	double	dblThirdAdjISO;
	double	dblFourthAdjISO;
	double	dblFifthAdjISO;
	double	dblSixthAdjISO;
	double	dblFirstCrossTalkMin;
	double	dblSecondCrossTalkMin;
	double	dblThirdCrossTalkMin;
	double	dblFourthCrossTalkMin;
	double	dblFifthCrossTalkMin;
	double	dblSixthCrossTalkMin;
	double	dblFirstPassBWMin;
	double	dblSecondPassBWMin;
	double	dblThirdPassBWMin;
	double	dblFourthPassBWMin;
	double	dblFifthPassBWMin;
	double	dblSixthPassBWMin;
	double	dblSeventhPassBWMin;
	double	dblFirstPassBWMin_half;
	double	dblSecondPassBWMin_half;
	double	dblThirdPassBWMin_half;
	double	dblFourthPassBWMin_half;
	double	dblFifthPassBWMin_half;
	double	dblSixthPassBWMin_half;
	double	dblSeventhPassBWMin_half;
    
	double	dblFirstStopband;
	double	dblSecondStopband;
    double  dblWDL;
	double	dblFirstPortISO;
	double	dblSecondPortISO;
	char	pchSN[32];
	char	pchWorkStation[32];
	char	pchTemper[32];
	double	dblCD[5];	
	double	dblGDR[5];
	double	dblGDS[5];	
	double	dblPMD[5];
	
		
} STChSummerize, *PChSummerize;
typedef struct specSummerize
{	


	char chrFilename[128];
    double inputFSR;
	double start_freq;
	DWORD num_fiber;
	DWORD  fiber_common_special;
	DWORD  type_new_old;
	DWORD  new_old_exchange;

	double	dblIL;	
	double	dblUniforminty;
	double	dblPDL;
	double	dblRipple;
	double	dblMinShift;
	double	dblMaxShift;
	double dblFSR;
//FSR=1.5
	double	dblAdjISO[6];

	double	dblCrossTalkMin[6];

	double	dblPassBWMin[7];


	double	dblPassBWMin_half[7];
		
} STspecSummerize, *PspecSummerize;
#endif