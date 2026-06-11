// SWSDrvier.cpp: implementation of the CSWSDriver class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "SWSDriver.h"
#include "BasicClass.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#pragma comment(lib,"..\\lib\\SWS15100.lib")

extern CBasicClass g_basicobj;
char	a2cStatus[8][30] = 
{"Idle\0", "Busy\0","Overflow\0","Overflow & Busy\0",
"A/D Busy\0", "A/D & Data Busy\0","A/D & Overflow\0","All\0"};
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSWSDriver::CSWSDriver()
{
   m_pSetInfoPtr = NULL;
}

CSWSDriver::~CSWSDriver()
{

}
CString CSWSDriver::GetLastErrorMsg()
{
	return m_strErrorMsg;
}
//////////////////////////////////////////////////////////
//函数说明：
//    建立SWS客户端连接
//Add by wanxin
//Time:20140504
//////////////////////////////////////////////////////////
BOOL CSWSDriver::ConnectSWS()
{
	unsigned short 	uhBaseAddress,uhNominalSize;
	int iBand = 10;
	char acIniKey[80];
	CString strEXEPath;
	int iErr;
	uhBaseAddress = (unsigned short)GetPrivateProfileInt("Digital IO card", "BaseIO_Address", 0x240, "SWS15100.INI");
	g_basicobj.ExtractFilePath();
	sprintf(acIniKey, "MaxPoints%s", BAND_ID_TO_CHAR_INI(iBand));
	uhNominalSize =  (unsigned short)GetPrivateProfileInt("Data", acIniKey, BAND_MAXPOINTS_DEF(iBand), "SWS15100.INI");
	//init SWS system
	iErr = initSWS( uhBaseAddress, uhNominalSize, strEXEPath.GetBuffer(0) );
	if ( iErr < 0 )
	{
		m_strErrorMsg.Format("Error in initSWS(). Error #%d",iErr);
		return FALSE;
	}
	return TRUE;
}
//////////////////////////////////////////////////////////
//函数说明：
//    设置SWS扫描初始化信息
//Add by wanxin
//Time:20140504
//////////////////////////////////////////////////////////
void CSWSDriver::SetInitialInfo(pSWSInitialInfo pDataInfo)
{
	ASSERT(pDataInfo);
	m_pSetInfoPtr = pDataInfo;
}
//////////////////////////////////////////////////////////
//函数说明：
//    初始化SWS客户端连接，并与SWS主机建立通信
//Add by wanxin
//Time:20140504
//////////////////////////////////////////////////////////
BOOL CSWSDriver::InitialSWS()
{
	int iErr,nTemp;

	if (!SetSWSBand(m_pSetInfoPtr->iBandSelection))
	{
        return FALSE;
	} 
	if (!GetSWSChannelList(m_pSetInfoPtr->auhChannels,nTemp))
	{
		return FALSE;
	}
	m_pSetInfoPtr->ChannelCount = nTemp;
	iErr = setPolarizationControl(1);
	if (iErr <0 )
	{
		m_strErrorMsg.Format("Error in setPolarizationControl(). Error #%d",iErr);
		return FALSE;
	}
	
	return TRUE;
}
//////////////////////////////////////////////////////////
//函数说明：
//    设置带宽类型，
//Add by wanxin
//Time:20140504
//////////////////////////////////////////////////////////
BOOL CSWSDriver::SetSWSBand(unsigned short iBand)
{
	int iErr;
	iErr = setBand(iBand);
	if (iErr <0 )
	{
		m_strErrorMsg.Format("Error in setBand(). Error #%d",iErr);
		return FALSE;
	}
	return TRUE;
}
//////////////////////////////////////////////////////////
//函数说明：
//    获得SWS通道列表及通道总数
//Add by wanxin
//Time:20140504
//////////////////////////////////////////////////////////
BOOL CSWSDriver::GetSWSChannelList(unsigned short* actChList,int &nCount)
{
	int iNumChannels;
	iNumChannels = getChannelList(actChList);
	if (iNumChannels <0)
	{
		m_strErrorMsg.Format("Error in getChannelList(). Error #%d",iNumChannels);
		return FALSE;
	}
	nCount = iNumChannels;
    return TRUE;
}
////////////////////////////////////////////////////////////////////////////
//函数说明：
//    设置SWS扫描的单位
//Add by wanxin
//Time:20140504
////////////////////////////////////////////////////////////////////////////
void CSWSDriver::setSWSUnits( unsigned short uhXunits, unsigned short uhYunits)
{
	setUnits(uhXunits,uhYunits);
}
////////////////////////////////////////////////////////////////////////////
//函数说明：
//    设置扫描模式，IL模式还是PDL模式
//Add by wanxin
//Time:20140504
////////////////////////////////////////////////////////////////////////////
void CSWSDriver::SetScanMode(int nSanType)
{
	m_nScanMode= nSanType;
}


BOOL CSWSDriver::triggerOneTrace()
{
	int	isTrigger,iErr=0;
    
	isTrigger = FALSE;
	int iStatus=0;
	do
	{
		YieldToPeers();
		if(!isTrigger)
		{
			//printf("\nStatus=%s",a2cStatus[iStatus]);
			iErr = triggerTrace();
			Sleep(3000);
			isTrigger = TRUE;
			if (iErr < 0) 
			{				
				m_strErrorMsg.Format("Error in triggerTrace(). Error#%d",iErr);
				return FALSE;
			}
		}
		Sleep(500);
		iStatus = getTraceStatus();
		m_strErrorMsg.Format("Status=%d\t%s",iStatus,a2cStatus[iStatus]);
	}while (!isTraceDone());

	return TRUE;	
}

////////////////////////////////////////////////////////////////////////////
//函数说明：
//    PDL模式扫描归零函数
//Add by wanxin
//Time:20140504
////////////////////////////////////////////////////////////////////////////
BOOL CSWSDriver::DoScanReference(unsigned short chID)
{
	int iErr;
	short			hPolar;
	double dAvePower;

	if (m_nScanMode ==PDLMODE)
	{
		iErr = getPDLReferences(chID);
		if (iErr <0 )
		{
			m_strErrorMsg.Format("Error int getPDLReferences(). Error #%d",iErr);
			return FALSE;
		}
	}
	else if (m_nScanMode ==ILMODE)
	{
		for ( int j = 0; j < MAX_POLARIZATIONS ; j++)
		{
			YieldToPeers();
			if (!triggerOneTrace())
			{
				return FALSE;
			}//trigger a new trace
			iErr = getReference(chID, &hPolar);
			//test the average zero loss power received at detector
			iErr = GetAverageZeroLossPower(chID, hPolar, &dAvePower);
			if (iErr < 0 || dAvePower < -80.0)
			{			
				m_strErrorMsg.Format("Error int GetAverageZeroLossPower(). Error #%d,AvePower %.4f",iErr,dAvePower);
				return FALSE;
			}
		}
	}


	return TRUE;
}
////////////////////////////////////////////////////////////////////////////
//函数说明：
//    PDL模式扫描执行函数
//Add by wanxin
//Time:20140504
////////////////////////////////////////////////////////////////////////////
BOOL CSWSDriver::ExecuScan(unsigned short *chList, unsigned short uhNumChannels)
{
	int iErr;
	int i = 1;
	short hPolar;
	if (m_nScanMode ==PDLMODE)
	{
		iErr = acquirePDL(chList,uhNumChannels,TRUE);
		if (iErr < 0)
		{
			m_strErrorMsg.Format("Error in acquirePDL(). Error #%d.",iErr);
			return FALSE;
		}
		do
		{
			YieldToPeers();
			Sleep(10);
			i++;
		}while((iErr=acquirePDL(chList,uhNumChannels, FALSE))==FALSE);
		
		iErr = processPDL(chList,(unsigned short)uhNumChannels );
		if (iErr<0)
		{
			m_strErrorMsg.Format("Error in processPDL(). Error #%d.",iErr);
			return FALSE;
		}
	}
    else if (m_nScanMode ==ILMODE)
	{
		if (!triggerOneTrace()) 
		{
			return FALSE;
		}
		//iStatus = getTraceStatus();
		//printf("\nStatus=%d\t%s\n",iStatus,a2cStatus[iStatus]);
		//check the polarization						
		iErr = getTracePolarization(&hPolar);
		if (iErr < 0)
		{
			m_strErrorMsg.Format("Error in getTracePolarization(). Error #%d.",iErr);
			return FALSE;
		}
		//before to call getDataSize() the user has to call the function getTraces()
		iErr = getTraces(chList,uhNumChannels);
		if (iErr < 0)
		{
			m_strErrorMsg.Format("Error in getTraces(). Error #%d.",iErr);
			return FALSE;
		}
    }
	return  TRUE;
}

void CSWSDriver::YieldToPeers()
{
	MSG	msg;
	while(::PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE))
	{
		if(!AfxGetThread()->PumpMessage())
			break;
	}
}
////////////////////////////////////////////////////////////////////////////
//函数说明：
//    获得扫描数据长度
//Add by wanxin
//Time:20140504
////////////////////////////////////////////////////////////////////////////
int  CSWSDriver::GetScanDataSize()
{
     return getDataSize();
}
////////////////////////////////////////////////////////////////////////////
//函数说明：
//    PDL模式获得某个channel数据
//Add by wanxin
//Time:20140504
////////////////////////////////////////////////////////////////////////////
BOOL CSWSDriver::GetSWSScanData(pSWSScanRawData pData)
{
	ASSERT(pData);
	int iErr;
	unsigned short uhTraceSize;
	if (m_nScanMode ==PDLMODE)
	{
		double *dbLam,*dpMin,*dpMax,*dpAve,*dpPdl;
		dbLam = pData->dpLam;
		dpMin = pData->dpMin;
		dpMax = pData->dbMax;
		dpAve = pData->dpAve;
		dpPdl = pData->dpPdl;
		
		pData->nDataSize = getDataSize();
		
		if (pData->nDataSize < 0 )
		{
			m_strErrorMsg.Format("Error in getDataSize(). Error #%d.",pData->nDataSize);
			return FALSE;
		}
		
		iErr = getPDLTrace( pData->chID, dbLam, dpMin, dpMax, dpAve, dpPdl, &uhTraceSize);
		if ( iErr < 0 )
		{
			m_strErrorMsg.Format("Error in getPDLTrace() . Error #%d",iErr);
			return FALSE;
		}
	}
	else
	{
		pData->nDataSize = getDataSize();
		if (pData->nDataSize < 0 )
		{
			m_strErrorMsg.Format("Error in getDataSize(). Error #%d.",pData->nDataSize);
			return FALSE;
		}
		double *dbLam,*dbIL;
		short hPolar;
		dbLam = pData->dpLam;
		dbIL = pData->dpAve;
		//get insertion loss trace
		iErr = getILTrace(pData->chID,dbLam, dbIL,(unsigned short) pData->nDataSize, &hPolar);
		if (iErr < 0)
		{
			m_strErrorMsg.Format("Error in ILTrace(). Error #%d.",iErr);
			return FALSE;
		}
	}

	return TRUE;
}

BOOL CSWSDriver::DisconnectSWS()
{
	int iErr;
	iErr = terminateSWS();
	if ( iErr < 0 )
	{
		m_strErrorMsg.Format("Error in terminateSWS() . Error #%d",iErr);
		return FALSE;
	}
	return TRUE;
}
////////////////////////////////////////////////////////////////////////////
//函数说明：
//    保存扫描数据
//Add by wanxin
//Time:20140504
////////////////////////////////////////////////////////////////////////////
BOOL CSWSDriver::SaveScanData(LPCSTR lpstrFileName,pSWSScanRawData* pData,int nChCount)
{
	BOOL         bFunctionOK = FALSE;
	PINT       pnDataArray = NULL;
	CString    strTemp,strLine;
	CString      strFileName; 
	CTime   m_time;
	FILE*  pfCSVFile= NULL;
	try 
	{
		strFileName = lpstrFileName;
		if ((pfCSVFile = fopen(strFileName,"w"))==NULL )
		{
			return FALSE;
		}
		//保存SWS格式头部
		strTemp.Format("JDS Uniphase Corporation, Swept Wavelength System, SWS2000");
		fprintf(pfCSVFile,"%s\n",strTemp);
		strTemp.Format("\"Version\"\t\"4.2.1.0\"");
		fprintf(pfCSVFile,"%s\n",strTemp);
		m_time  = CTime::GetCurrentTime();
		CString t = m_time.Format("%d %m,%Y,%H:%M");
		strTemp.Format("\"Date\"\t\"%s\"",t);
		fprintf(pfCSVFile,"%s\n",strTemp);
		strTemp.Format("\"Comments\"\t\"\"");
		fprintf(pfCSVFile,"%s\n",strTemp);
		strTemp.Format("\"Loss Mode	PDL\"");
		fprintf(pfCSVFile,"%s\n",strTemp);
		if (m_nScanMode == PDLMODE) 
		{
			strTemp.Format("\"Transmitter Polarization State\"\t1");
		}
		else if(m_nScanMode == ILMODE)
		{
			strTemp.Format("\"Transmitter Polarization State\"\t0");
		}
		
		fprintf(pfCSVFile,"%s\n",strTemp);
		
		strTemp.Format("\"X Unit\"\t\"GHz\"");
		fprintf(pfCSVFile,"%s\n",strTemp);
		
		strTemp.Format("\"Y Unit\"\t\"dB\"");
		fprintf(pfCSVFile,"%s\n",strTemp);
		strTemp.Format("\"Averaging Type\"\t\"None\"");
		fprintf(pfCSVFile,"%s\n",strTemp);
		strTemp.Format("\"Number of Samples/Weight\"\t1\t1.0000");
		fprintf(pfCSVFile,"%s\n",strTemp);
		strTemp.Format("\"Filter Type\"\t\"Triangular\"");
		fprintf(pfCSVFile,"%s\n",strTemp);
		strTemp.Format("\"Half Filter Size\"\t0");
		fprintf(pfCSVFile,"%s\n",strTemp);
		
		strTemp.Format("\"Compacting Points\"\t1");
		fprintf(pfCSVFile,"%s\n",strTemp);
		strTemp.Format("\"Compacting Type\"\t\"No Compact\"");
		fprintf(pfCSVFile,"%s\n",strTemp);
		strTemp.Format("\"Number of Points\"\t%d",pData[0]->nDataSize);
		fprintf(pfCSVFile,"%s\n",strTemp);
		strTemp.Format("\"Number of Channels\"\t%d",nChCount);
		fprintf(pfCSVFile,"%s\n",strTemp);
		strTemp.Format("\"Bands\"\t1");
		fprintf(pfCSVFile,"%s\n",strTemp);
		
		if (m_nScanMode == PDLMODE) 
		{
			strTemp.Format("\"Number of Polarization States\"\t4");
			fprintf(pfCSVFile,"%s\n",strTemp);
            
			strTemp.Format("\"Polarization State\"\t\"PDL Mode\"\t\"MIN\"\t\"MAX\"\t\"AVE\"\t\"PDL\"");
			fprintf(pfCSVFile,"%s\n",strTemp);
			
			strLine.Format("Lambda\t");
			for (DWORD dwChIndex=0;dwChIndex< (DWORD)nChCount;dwChIndex++)
			{				
				strTemp.Format("MIN%.3d\tMAX%.3d\tAVE%.3d\t",pData[dwChIndex]->chID,pData[dwChIndex]->chID,pData[dwChIndex]->chID);
				strLine +=strTemp;
			}
			fprintf(pfCSVFile,"%s\n",strLine);
			strLine.Empty();
			strLine.Format("0\t");
			
			int dwChIndex = 0;
			for (dwChIndex=0;dwChIndex< (DWORD)nChCount;dwChIndex++)
			{				
				strTemp.Format("%.3d\t",pData[dwChIndex]->chID);
				strLine +=strTemp;
			}
			fprintf(pfCSVFile,"%s\n",strLine);
			
			int nIndex=0;
			for(int nDataIndex = pData[0]->nDataSize-1; nDataIndex >=0; nDataIndex--)
			{				
				strLine.Empty();
				strLine.Format("%.4f\t",pData[0]->dpLam[nDataIndex]);
				for (DWORD dwChIndex=0;dwChIndex< (DWORD)nChCount;dwChIndex++)
				{														
					strTemp.Format("%.4f\t%.4f\t%.4f\t%.4f\t",pData[dwChIndex]->dpMin[nIndex],pData[dwChIndex]->dbMax[nIndex],
						               pData[dwChIndex]->dpAve[nIndex],pData[dwChIndex]->dpPdl[nIndex]);
					strLine +=strTemp;						
				}
				nIndex++;
				fprintf(pfCSVFile,"%s\n",strLine);	
			}	
		}
		else
		{
			strTemp.Format("\"Number of Polarization States\"\t,\"1\"");
			fprintf(pfCSVFile,"%s\n",strTemp);
			strTemp.Format("\"Polarization State\"\t,\"0\"");
			fprintf(pfCSVFile,"%s\n",strTemp);
			
			strLine.Format("\"Lambda\"");
			for (DWORD dwChIndex=0;dwChIndex< (DWORD)nChCount;dwChIndex++)
			{				
				strTemp.Format("\t\"IL%.3d\"",dwChIndex+1);
				strLine +=strTemp;				
			}
			fprintf(pfCSVFile,"%s\n",strLine);
			strLine.Empty();
			strLine.Format("0\t");
			int dwChIndex = 0;
			for (dwChIndex=0;dwChIndex< (DWORD)nChCount;dwChIndex++)
			{				
				strTemp.Format("%.3d\t",dwChIndex+1);
				strLine +=strTemp;
			}
			fprintf(pfCSVFile,"%s\n",strLine);
			int nIndex=0;
			for(int nDataIndex = pData[0]->nDataSize-1; nDataIndex >=0; nDataIndex--)
			{				
				strLine.Empty();
				strLine.Format("%.4f",pData[0]->dpLam[nDataIndex]);
				for (DWORD dwChIndex=0;dwChIndex< (DWORD)nChCount;dwChIndex++)
				{									
					strTemp.Format("\t%.4f",pData[dwChIndex]->dpAve[nIndex]);
					strLine +=strTemp;					
				}
				nIndex++;
				fprintf(pfCSVFile,"%s\n",strLine);	
			}
		}			
		bFunctionOK = TRUE;	
	}
	catch(TCHAR* ptszErrorMsg)
	{
		AfxMessageBox(ptszErrorMsg);
		bFunctionOK = FALSE;
	}
	catch(...)
	{
		AfxMessageBox("Other fatal exception occurred");
		bFunctionOK = FALSE;
	}
	
	if (pfCSVFile!=NULL)
	{
		fclose(pfCSVFile);
		pfCSVFile =NULL;
	}
	
	return bFunctionOK;
}