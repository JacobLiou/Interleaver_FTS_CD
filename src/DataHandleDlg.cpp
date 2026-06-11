// DataHandleDlg.cpp : implementation file
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "DataHandleDlg.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDataHandleDlg property page
extern CBasicClass g_basicobj;
extern char g_chrcfgpath[256];
extern char g_chrreportinipath[256];
extern BOOL g_bprocess;
extern stLogInfo g_LogInfo;
IMPLEMENT_DYNCREATE(CDataHandleDlg, CPropertyPage)

CDataHandleDlg::CDataHandleDlg() : CPropertyPage(CDataHandleDlg::IDD)
{
	//{{AFX_DATA_INIT(CDataHandleDlg)
	m_dbSetTemp = 0.0;
	m_strdatepath = _T("");
	m_strconfigpath = _T("");
	m_bchange = FALSE;
	m_SWSOperPtr = NULL;
	file_output = NULL;
	m_bcheckH = FALSE;
	m_bcheckL = FALSE;
	m_bcheckR = FALSE;
	//}}AFX_DATA_INIT
	m_bReadspecgroup=FALSE;
}

CDataHandleDlg::~CDataHandleDlg()
{
	
}

void CDataHandleDlg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDataHandleDlg)
	DDX_Control(pDX, IDC_LIST, m_ctrlList);
	DDX_Text(pDX, IDC_EDIT_TEMP, m_dbSetTemp);
	DDX_Text(pDX, IDC_EDIT2, m_strdatepath);
	DDX_Text(pDX, IDC_EDIT1, m_strconfigpath);
	DDX_Check(pDX, IDC_CHECK2, m_bchange);
	DDX_Check(pDX, IDC_CHECK_H, m_bcheckH);
	DDX_Check(pDX, IDC_CHECK_L, m_bcheckL);
	DDX_Check(pDX, IDC_CHECK_R, m_bcheckR);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDataHandleDlg, CPropertyPage)
//{{AFX_MSG_MAP(CDataHandleDlg)
ON_WM_SIZE()
ON_BN_CLICKED(IDC_BTN_REPORT, OnBtnReport)
ON_BN_CLICKED(IDC_BTN_SEND_PAPERLESS, OnBtnSendPaperless)
ON_BN_CLICKED(IDC_BUTTON3, OnDoReport)
ON_BN_CLICKED(IDC_BUTTON4, Oninifilepath)
ON_BN_CLICKED(IDC_BUTTON5, Onopendatefilepath)
ON_BN_CLICKED(IDC_BUTTON6, OnTDL)
ON_BN_CLICKED(IDC_BUTTON7, Ondoublecheck)

ON_BN_CLICKED(IDC_RADIO2, OnRadio2)
ON_BN_CLICKED(IDC_RADIO_A, OnRadioA)
//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDataHandleDlg message handlers
void CDataHandleDlg::SetTestInfo(pInterleaverProcessInfo pDataInfo,pTestStepShowInfo pData)
{
	//ASSERT(pDataInfo);
	//ASSERT(pData);
    m_pStepInfoPtr = pDataInfo;
	m_pStepShow = pData;
}

void CDataHandleDlg::OnSize(UINT nType, int cx, int cy) 
{
	CPropertyPage::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	if (IsWindowVisible()) 
	{
		RECT rect;
		int nWidth,nHeight;
		int x,y;
		GetClientRect(&rect);
		nWidth = rect.right - rect.left;
		nHeight = rect.bottom-rect.top;
		
		x = (int)(nWidth*0.2)+100;
		y = (int)(nWidth*0.8);
		
		m_ctrlList.SetWindowPos(this,x,0,y,nHeight,SWP_NOZORDER|SWP_SHOWWINDOW);
		
	}
}
BOOL CDataHandleDlg::GetPaperlessPath(CString &strPath)
{
	ASSERT(m_SWSOperPtr);
    CString strTemp,strScanFileName;
	CString strFileName;
	int nPos=-1;
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	//UpdateData(TRUE);
	if (!m_SWSOperPtr->GetSWSScanSavePath(strTemp))
	{
		return FALSE;
	}
	
	
	CString strtempfilename;
	strtempfilename.Format("%s-%s",pMainWnd->m_strProductSN,m_pStepInfoPtr->strTemplateFile.Left(m_pStepInfoPtr->strTemplateFile.GetLength()-4));
	
	if (m_SWSOperPtr->m_nProductType ==2)
	{
		//m_strScanRawFile.Format("%s\\%s\\%s=%s=R.txt",strTemp,pMainWnd->m_strProductSN,pMainWnd->m_strProductSN,m_pStepInfoPtr->strStepCaption);
		m_strScanRawFile.Format("%s\\%s\\%s=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);	
	}
	else if (m_SWSOperPtr->m_nProductType ==4)
	{
		if (m_pStepShow->b1x4flag)
		{
			m_strScanRawFile.Format("%s\\%s\\%s=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);	
		}
		else
		{
			if (m_SWSOperPtr->m_nCheckMux ==1)
			{
				m_bmux=TRUE;
				m_strScanRawFile.Format("%s\\%s\\%s=Mux=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
				m_strSWSReportFiletwo.Format("%s\\%s\\%s=Demux=%s=%.1f.csv",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
				
			}
			else if(m_SWSOperPtr->m_nCheckMux==2)
			{
				m_bmux=FALSE;
				m_strScanRawFile.Format("%s\\%s\\%s=Demux=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
				m_strSWSReportFiletwo.Format("%s\\%s\\%s=Mux=%s=%.1f.csv",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
				
			}	
		}
	}
	else
	{
		
		
		if (m_SWSOperPtr->m_nCheckMux ==1)
		{
			m_bmux=TRUE;
			m_strScanRawFile.Format("%s\\%s\\%s=Mux=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
			m_strSWSReportFiletwo.Format("%s\\%s\\%s=Demux=%s=%.1f.csv",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
			
		}
		else if(m_SWSOperPtr->m_nCheckMux==2)
		{
			m_bmux=FALSE;
			m_strScanRawFile.Format("%s\\%s\\%s=Demux=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
			m_strSWSReportFiletwo.Format("%s\\%s\\%s=Mux=%s=%.1f.csv",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
			
		}	
		
		
	}
	//}
	m_strSWSReportFiletemp.Format("%s\\%s\\%s=temp=%s=%.1f.csv",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
	
	strFileName = m_strScanRawFile;
	
	nPos = strFileName.Replace(".txt",".csv");
	if (nPos ==0) 
	{
		AfxMessageBox("获得导表文件名错误");
		return FALSE;
	}
	strPath = strFileName;
	
	return TRUE;
}

BOOL CDataHandleDlg::GetSWSScanSavePath(CString &strPath)
{
	ASSERT(m_SWSOperPtr);
    CString strTemp,strScanFileName;
	CString strFileName;
	int nPos=-1;
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	//UpdateData(TRUE);
	if (!m_SWSOperPtr->GetSWSScanSavePath(strTemp))
	{
		return FALSE;
	}
	
	
	CString strtempfilename;
	strtempfilename.Format("%s-%s",pMainWnd->m_strProductSN,m_pStepInfoPtr->strTemplateFile.Left(m_pStepInfoPtr->strTemplateFile.GetLength()-4));
	
	if (m_SWSOperPtr->m_nProductType ==2)
	{
		//m_strScanRawFile.Format("%s\\%s\\%s=%s=R.txt",strTemp,pMainWnd->m_strProductSN,pMainWnd->m_strProductSN,m_pStepInfoPtr->strStepCaption);
		m_strScanRawFile.Format("%s\\%s\\%s=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);	
	}
	else if (m_SWSOperPtr->m_nProductType ==4)
	{
		if (m_pStepShow->b1x4flag)
		{
			m_strScanRawFile.Format("%s\\%s\\%s=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);	
		}
		else
		{
			if (m_SWSOperPtr->m_nCheckMux ==1)
			{
				m_bmux=TRUE;
				m_strScanRawFile.Format("%s\\%s\\%s=Mux=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
				m_strSWSReportFiletwo.Format("%s\\%s\\%s=Demux=%s=%.1f.csv",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
				
			}
			else if(m_SWSOperPtr->m_nCheckMux==2)
			{
				m_bmux=FALSE;
				m_strScanRawFile.Format("%s\\%s\\%s=Demux=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
				m_strSWSReportFiletwo.Format("%s\\%s\\%s=Mux=%s=%.1f.csv",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
				
			}	
		}
	}
	else
	{
		
		
		if (m_SWSOperPtr->m_nCheckMux ==1)
		{
			m_bmux=TRUE;
			m_strScanRawFile.Format("%s\\%s\\%s=Mux=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
			m_strSWSReportFiletwo.Format("%s\\%s\\%s=Demux=%s=%.1f.csv",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
			
		}
		else if(m_SWSOperPtr->m_nCheckMux==2)
		{
			m_bmux=FALSE;
			m_strScanRawFile.Format("%s\\%s\\%s=Demux=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
			m_strSWSReportFiletwo.Format("%s\\%s\\%s=Mux=%s=%.1f.csv",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
			
		}	
		
		
	}
	//}
	m_strSWSReportFiletemp.Format("%s\\%s\\%s=temp=%s=%.1f.csv",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
	
	strFileName = m_strScanRawFile;
	
	nPos = strFileName.Replace(".txt",".csv");
	if (nPos ==0) 
	{
		AfxMessageBox("获得导表文件名错误");
		return FALSE;
	}
	strPath = strFileName;
	return TRUE;
}
BOOL CDataHandleDlg::GetSWSScanSavePathchange(CString &strPath)
{
	ASSERT(m_SWSOperPtr);
    CString strTemp,strScanFileName;
	CString strFileName;
	int nPos=-1;
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	//UpdateData(TRUE);
	if (!m_SWSOperPtr->GetSWSScanSavePath(strTemp))
	{
		return FALSE;
	}
	
	CString strtempfilename;
	strtempfilename.Format("%s-%s",pMainWnd->m_strProductSN,m_pStepInfoPtr->strTemplateFile.Left(m_pStepInfoPtr->strTemplateFile.GetLength()-4));
	
	
	CString strtempfile1;
	m_strScanRawFile.Format("%s\\%s\\%s=Demux=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
	
	strtempfile1.Format("%s\\%s\\%s=Demux=%s=%.1f_temp.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
	
	MoveFile(m_strScanRawFile,strtempfile1);
	
	m_strScanRawFile.Format("%s\\%s\\%s=Demux=%s=%.1f.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
	m_strSWSReportFiletwo.Format("%s\\%s\\%s=Mux=%s=%.1f.csv",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
	
	
	
	
	
	//		MoveFile();
	strFileName = m_strScanRawFile;
	
	nPos = strFileName.Replace(".txt",".csv");
	if (nPos ==0) 
	{
		AfxMessageBox("获得导表文件名错误");
		return FALSE;
	}
	strPath = strFileName;
	return TRUE;
}
//////////////////////////////////////////////////////////
//函数说明
//    根据选择的类型从不同的配置模板中获得相应产品
//导表参数信息
//Add by wanxin
//Time：20140521
//////////////////////////////////////////////////////////
BOOL CDataHandleDlg::GetReportParameter()
{
	CString	strTemp, strCurrentPath;
	int error = -1;
	
	
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
    strTemp = pMainWnd->m_basicoper.ExtractFilePath();
	if (m_bsigle)
	{
		strCurrentPath=m_strconfigpath;
	}
	else
	{
		
		strCurrentPath.Format("%s\\config\\ReportConfig\\%s",g_chrcfgpath,m_pStepInfoPtr->strTemplateFile);
		if (pMainWnd->m_bspeccheck)
		{
			if (!m_pStepShow->b1x4flag)
			{
				if (!m_bReadspecgroup)
				{
					GetspecGroupinfo();
				}
				Getmodulespecinfo();
			}
		}
		
	}
	
	if(!pMainWnd->m_basicoper.IsTheFileExist(strCurrentPath))
	{
		MessageBox("导表的INI配置文件不存在!", "ERROR", MB_ICONERROR);
		return FALSE;	
	}
	
	//Channel information
	error = GetPrivateProfileString("Frequency", "Start", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblStartFre = atof(strTemp);
	if (m_InitPara.dblStartFre < 100000)
	{
		MessageBox("请输入正确起始频率,单位GHz", "错误!", MB_OK|MB_ICONERROR);
	}
	
	error = GetPrivateProfileString("Frequency", "Stop", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblStopFre = atof(strTemp);
	if (m_InitPara.dblStopFre < 100000)
	{
		MessageBox("请输入正确终止频率,单位GHz", "错误!", MB_OK|MB_ICONERROR);
	}
	error = GetPrivateProfileString("Frequency", "Input_CH_Spacing ", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblInputspacing = atof(strTemp);
	
	error = GetPrivateProfileString("Frequency", "Output_CH_Spacing ", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblOutputspacing = atof(strTemp);
	m_bfourline=FALSE;
	if (m_InitPara.dblOutputspacing/m_InitPara.dblInputspacing>2)
	{
		m_bfourline=TRUE;
	}
	m_bP1P2=false;
	if (fabs(m_InitPara.dblOutputspacing-m_InitPara.dblInputspacing)<0.1)
	{
		m_bP1P2=TRUE;
		m_InitPara.dblInputspacing=m_InitPara.dblInputspacing/2;
	}
	error = GetPrivateProfileString("Frequency", "Check_module ", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		m_InitPara.dwcheckmodule=0;
	}
	else
	{
		m_InitPara.dwcheckmodule=atoi(strTemp);
	}
	if (m_InitPara.dwcheckmodule>0)
	{
       	error = GetPrivateProfileString("Frequency", "Check_ROW ", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_InitPara.dwcheckrow = atoi(strTemp);
		error = GetPrivateProfileString("Frequency", "Check_IL ", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_InitPara.dblcheckIL = atof(strTemp);
	}
	error = GetPrivateProfileString("Frequency", "AB_module ", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		m_InitPara.dwABmodule=0;
	}
	else
	{
		m_InitPara.dwABmodule=atoi(strTemp);
	}
	if (m_InitPara.dwABmodule>0)
	{
       	error = GetPrivateProfileString("Frequency", "AB_ROW ", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_InitPara.dwABrow = atoi(strTemp);
		error = GetPrivateProfileString("Frequency", "AB_IL ", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_InitPara.dblABIL = atof(strTemp);
	}
	//	error = GetPrivateProfileString("Frequency", "Check_CH_Spacing ", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	//	if (error < 1)
	//	{
	//		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
	//		return FALSE;
	//	}
	//	m_InitPara.dblcheckspacing = atof(strTemp);
	
	error = GetPrivateProfileString("Output_CH_Count", "Total_CH", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dwTotalChannel = atoi(strTemp);
	int nmove=0;
	error = GetPrivateProfileString("Output_CH_Count", "Move_CH", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	nmove = atoi(strTemp);
	if (nmove>0)
	{
		if (m_bchange)
		{
			//Channel information
			error = GetPrivateProfileString("Output_CH_Count", "Start", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
			if (error < 1)
			{
				MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
				return FALSE;
			}
			m_InitPara.dblStartFre = atof(strTemp);
			if (m_InitPara.dblStartFre < 100000)
			{
				MessageBox("请输入正确起始频率,单位GHz", "错误!", MB_OK|MB_ICONERROR);
			}
			
			error = GetPrivateProfileString("Output_CH_Count", "Stop", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
			if (error < 1)
			{
				MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
				return FALSE;
			}
			m_InitPara.dblStopFre = atof(strTemp);
			if (m_InitPara.dblStopFre < 100000)
			{
				MessageBox("请输入正确终止频率,单位GHz", "错误!", MB_OK|MB_ICONERROR);
			}
		}
		
	}
	
	
	
	error = GetPrivateProfileString("Output_CH_Count", "PDL_UNIFOR", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		m_InitPara.bpdlunifor=false;
	}
	if (atoi(strTemp)>0)
	{
		m_InitPara.bpdlunifor=true;
	}
	else
	{
		m_InitPara.bpdlunifor=false;
	}
	
	error = GetPrivateProfileString("Output_CH_Count", "TDL_ALL", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		m_InitPara.bTDLtoall=false;
	}
	if (atoi(strTemp)>0)
	{
		m_InitPara.bTDLtoall=true;
	}
	else
	{
		m_InitPara.bTDLtoall=false;
	}
	
	//Parameter Offset
	error = GetPrivateProfileString("Parameter_Offset", "IL_Offset", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblIL_Offset = atof(strTemp);
	error = GetPrivateProfileString("Parameter_Offset", "BW_Offset", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblBW_Offset = atof(strTemp);
	
	error = GetPrivateProfileString("Parameter_Offset", "Ripple_Offset", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblRipple_Offset = atof(strTemp);
	
	error = GetPrivateProfileString("Parameter_Offset", "PDL_Offset", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblPDL_Offset = atof(strTemp);
	
	error = GetPrivateProfileString("Parameter_Offset", "Adj_Offset",  "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblAdj_ISO_Offset = atof(strTemp);
	
	error = GetPrivateProfileString("Parameter_Offset", "Non_Adj_Offset",  "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblNon_Adj_ISOOffset = atof(strTemp);
	
	error = GetPrivateProfileString("Parameter_Offset", "WDL_Offset", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblWDL_Offset = atof(strTemp);
	
	error = GetPrivateProfileString("Parameter_Offset", "DataType", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dwDataType = atoi(strTemp);
	
	error = GetPrivateProfileString("Parameter_Offset", "MAXBWType", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dwMAXDataType = atoi(strTemp);
	
	error = GetPrivateProfileString("Parameter_Offset", "MINBWType", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dwMINDataType = atoi(strTemp);
	//other Double_Test
	error = GetPrivateProfileString("Double_Test", "MaxIL_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.MaxIL_Value = atoi(strTemp);
	
	error = GetPrivateProfileString("Double_Test", "MinIL_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.MinIL_Value = atoi(strTemp);
	
	error = GetPrivateProfileString("Double_Test", "PDL_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.PDL_Value = atoi(strTemp);
	
	error = GetPrivateProfileString("Double_Test", "Uniformity_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.Uniformity_Value = atoi(strTemp);
	
	error = GetPrivateProfileString("Double_Test", "MinShift_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.MinShift_Value = atoi(strTemp);
	
	error = GetPrivateProfileString("Double_Test", "MaxShift_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.MaxShift_Value = atoi(strTemp);
	
	error = GetPrivateProfileString("Double_Test", "WDL_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.WDL_Value = atoi(strTemp);
	
	error = GetPrivateProfileString("Double_Test", "Ripple_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.Ripple_Value = atoi(strTemp);
	
	
	//Passband
	error = GetPrivateProfileString("Passband", "First_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblFirstPassband = atof(strTemp);
	
	error = GetPrivateProfileString("Passband", "Second_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblSecondPassband = atof(strTemp);
	
	error = GetPrivateProfileString("Passband", "Third_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblThirdPassband = atof(strTemp);
	
	error = GetPrivateProfileString("Passband", "Fourth_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblFourthPassband = atof(strTemp);
	
	error = GetPrivateProfileString("Passband", "Fifth_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblFifthPassband = atof(strTemp);
	
	
	error = GetPrivateProfileString("Passband", "Sixth_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblSixthPassband = atof(strTemp);
	
	
	error = GetPrivateProfileString("Passband", "Sevth_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblSeventhPassband = atof(strTemp);
	
	//Passband
	error = GetPrivateProfileString("Passband", "First_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblFirstPassband_Value = atof(strTemp);
	
	error = GetPrivateProfileString("Passband", "Second_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblSecondPassband_Value = atof(strTemp);
	
	error = GetPrivateProfileString("Passband", "Third_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblThirdPassband_Value = atof(strTemp);
	
	error = GetPrivateProfileString("Passband", "Fourth_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblFourthPassband_Value = atof(strTemp);
	
	error = GetPrivateProfileString("Passband", "Fifth_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblFifthPassband_Value = atof(strTemp);
	
	
	error = GetPrivateProfileString("Passband", "Sixth_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblSixthPassband_Value = atof(strTemp);
	
	
	error = GetPrivateProfileString("Passband", "Sevth_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblSeventhPassband_Value = atof(strTemp);
	
	
	//Passband
	error = GetPrivateProfileString("Passband", "First_Value_half", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblFirstPassband_Value_half = atof(strTemp);
	
	error = GetPrivateProfileString("Passband", "Second_Value_half", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblSecondPassband_Value_half = atof(strTemp);
	
	error = GetPrivateProfileString("Passband", "Third_Value_half", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblThirdPassband_Value_half = atof(strTemp);
	
	error = GetPrivateProfileString("Passband", "Fourth_Value_half", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblFourthPassband_Value_half = atof(strTemp);
	
	error = GetPrivateProfileString("Passband", "Fifth_Value_half", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblFifthPassband_Value_half = atof(strTemp);
	
	
	error = GetPrivateProfileString("Passband", "Sixth_Value_half", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblSixthPassband_Value_half = atof(strTemp);
	
	
	error = GetPrivateProfileString("Passband", "Sevth_Value_half", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblSeventhPassband_Value_half = atof(strTemp);
	//Stopband
	error = GetPrivateProfileString("Stopband", "First_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblFirststopband=atof(strTemp);
	error = GetPrivateProfileString("Stopband", "First_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblFirststopband_Value=atof(strTemp);
	//PortISOBand 
	error = GetPrivateProfileString("PortISOBand", "First_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblPortISO_First_band = atof(strTemp);
	
	error = GetPrivateProfileString("PortISOBand", "Second_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblPortISO_Second_band = atof(strTemp);
	
	error = GetPrivateProfileString("PortISOBand", "First_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblPortISO_First_band_Value = atof(strTemp);
	
	error = GetPrivateProfileString("PortISOBand", "Second_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblPortISO_Second_band_Value = atof(strTemp);
	
	//ISOBand 
	error = GetPrivateProfileString("ISOband", "First_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblISO_First_band = atof(strTemp);
	
	error = GetPrivateProfileString("ISOband", "Second_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblISO_Second_band = atof(strTemp);
	
	error = GetPrivateProfileString("ISOband", "Third_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblISO_Third_band = atof(strTemp);
	
	error = GetPrivateProfileString("ISOband", "Fourth_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblISO_Fourth_band = atof(strTemp);
	
	error = GetPrivateProfileString("ISOband", "Fifth_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblISO_Fifth_band = atof(strTemp);
	
	error = GetPrivateProfileString("ISOband", "Sixth_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblISO_Sixth_band = atof(strTemp);
	
	error = GetPrivateProfileString("ISOband", "First_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblISO_First_band_Value = atof(strTemp);
	
	error = GetPrivateProfileString("ISOband", "Second_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblISO_Second_band_Value = atof(strTemp);
	
	error = GetPrivateProfileString("ISOband", "Third_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblISO_Third_band_Value = atof(strTemp);
	
	error = GetPrivateProfileString("ISOband", "Fourth_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblISO_Fourth_band_Value = atof(strTemp);
	
	error = GetPrivateProfileString("ISOband", "Fifth_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblISO_Fifth_band_Value = atof(strTemp);
	
	error = GetPrivateProfileString("ISOband", "Sixth_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblISO_Sixth_band_Value = atof(strTemp);
	
	
   	error = GetPrivateProfileString("ISOband", "ISO_Offset", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		m_InitPara.dblISO_Offset=0;
	}
	else
	{
		m_InitPara.dblISO_Offset=atof(strTemp);
	}
	error = GetPrivateProfileString("ISOband", "ISOON", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		m_InitPara.bISOON=false;
	}
	else
	{
		m_InitPara.bISOON=atoi(strTemp);
	}
	if (m_InitPara.bISOON) 
	{
       	error = GetPrivateProfileString("ISOband", "ISOMux", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
		if (error < 1)
		{
			m_InitPara.dblmuxiso=0;
		}
		else
		{
			m_InitPara.dblmuxiso=atof(strTemp);
		}
		error = GetPrivateProfileString("ISOband", "ISODemux", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
		if (error < 1)
		{
			m_InitPara.dbldemuxiso=0;
		}
		else
		{
			m_InitPara.dbldemuxiso=atof(strTemp);
		}
		//			error = GetPrivateProfileString("ISOband", "ISOChange", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
		//		if (error < 1)
		//		{
		//			m_InitPara.dblisochange=0;
		//		}
		//		else
		//		{
		//			m_InitPara.dblisochange=atof(strTemp);
		//		}
		error = GetPrivateProfileString("ISOband", "ISOIndex", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
		if (error < 1)
		{
			m_InitPara.dwISOindex=0;
		}
		else
		{
			m_InitPara.dwISOindex=atoi(strTemp);
		}
	}
	//CrossTalk
	error = GetPrivateProfileString("CrossTalk", "First_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblCrossTalk_First_band = atof(strTemp);
	
	error = GetPrivateProfileString("CrossTalk", "Second_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblCrossTalk_Second_band = atof(strTemp);
	
	error = GetPrivateProfileString("CrossTalk", "Third_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblCrossTalk_Third_band = atof(strTemp);
	
	error = GetPrivateProfileString("CrossTalk", "Fourth_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblCrossTalk_Fourth_band = atof(strTemp);
	
	error = GetPrivateProfileString("CrossTalk", "Fifth_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblCrossTalk_Fifth_band = atof(strTemp);
	
	error = GetPrivateProfileString("CrossTalk", "Sixth_Band", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblCrossTalk_Sixth_band = atof(strTemp);
	
	error = GetPrivateProfileString("CrossTalk", "First_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblCrossTalk_First_band_Value = atof(strTemp);
	
	error = GetPrivateProfileString("CrossTalk", "Second_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblCrossTalk_Second_band_Value = atof(strTemp);
	
	error = GetPrivateProfileString("CrossTalk", "Third_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblCrossTalk_Third_band_Value = atof(strTemp);
	
	error = GetPrivateProfileString("CrossTalk", "Fourth_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblCrossTalk_Fourth_band_Value = atof(strTemp);
	
	error = GetPrivateProfileString("CrossTalk", "Fifth_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblCrossTalk_Fifth_band_Value = atof(strTemp);
	
	error = GetPrivateProfileString("CrossTalk", "Sixth_Value", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dblCrossTalk_Sixth_band_Value = atof(strTemp);
	
	
	error = GetPrivateProfileString("Excel_Parameter", "Date_Row", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_InitPara.dwDateRow = atoi(strTemp);
	
	m_nTotalChanel = (DWORD)((m_InitPara.dblStopFre - m_InitPara.dblStartFre)/m_InitPara.dblInputspacing+1);
	
	
	error = GetPrivateProfileString("Paperless", "HIGH", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		m_InitPara.dblHighT = -99;
	}
	else
	{
		m_InitPara.dblHighT = atof(strTemp);
		
	}
	error = GetPrivateProfileString("Paperless", "LOW", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		m_InitPara.dblLowT = -99;
	}
	else
	{
		m_InitPara.dblLowT =atof(strTemp);
	}
	error = GetPrivateProfileString("Paperless", "ROOM", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		m_InitPara.dblRoomT = -99;
	}
	else
	{
		m_InitPara.dblRoomT = atof(strTemp);
	}
	
	
	
	
	return TRUE;
}

//////////////////////////////////////////////////////////
//函数说明
//    初始化导表结构体
//导表参数信息
//Add by wanxin
//Time：20140603
//////////////////////////////////////////////////////////
void CDataHandleDlg::InitAllGlobePoint()
{
	// MAX IL
	TotalTestData.dblMaxILPort = new double[m_InitPara.dwTotalChannel];  //allocate memory
	TotalTestData.dwMaxILPortIndex = new DWORD[m_InitPara.dwTotalChannel];  //allocate memory
	// MIN IL
	TotalTestData.dblMinILPort = new double[m_InitPara.dwTotalChannel];  //allocate memory
	TotalTestData.dwMinILPortIndex = new DWORD[m_InitPara.dwTotalChannel];  //allocate memory
	// MAX RIPPLE
	TotalTestData.dblMaxRipplePort = new double[m_InitPara.dwTotalChannel];  //allocate memory
	TotalTestData.dwMaxRipplePortIndex = new DWORD[m_InitPara.dwTotalChannel];  //allocate memory
	// MAX PDL
	TotalTestData.dblMaxPDLPort = new double[m_InitPara.dwTotalChannel];  //allocate memory
	TotalTestData.dwMaxPDLPortIndex = new DWORD[m_InitPara.dwTotalChannel];  //allocate memory
	// WDL
	TotalTestData.dblWDLPort = new double[m_InitPara.dwTotalChannel];  //allocate memory
	TotalTestData.dblSumILPort = new double[m_InitPara.dwTotalChannel];
	//Passband
	TotalTestData.dblMinPassband = new double[m_InitPara.dwTotalChannel];
	TotalTestData.dwMinPassbandIndex = new DWORD[m_InitPara.dwTotalChannel];
	TotalTestData.dblMinPassband_half = new double[m_InitPara.dwTotalChannel];
	TotalTestData.dwMinPassbandIndex_half = new DWORD[m_InitPara.dwTotalChannel];
	TotalTestData.dblMinILAllPort		= 100.00;
	TotalTestData.dblMaxILAllPort		= -100.00;
	TotalTestData.dblavgMinILAllPort		= 100.00;
	TotalTestData.dblavgMaxILAllPort		= -100.00;
	for (DWORD i = 0; i < m_InitPara.dwTotalChannel; i++)
	{
		TotalTestData.dblMinPassband[i]	= 100.00;
		TotalTestData.dblMinPassband_half[i]	= 100.00;
		
		TotalTestData.dblMinILPort[i]	= 100.00;
		TotalTestData.dblSumILPort[i]	= 0.0;
		
	}
	TotalTestData.dblMinAdjAllPort		= 100.00;
	TotalTestData.dblMinNonAdjAllPort	= 100.00;
	TotalTestData.dwMinAdjAllPortIndex	= 100;
	TotalTestData.dwMinNonAdjAllPortIndex	= 100;
	TotalTestData.dblMinstopBandAllPort = 100.00;
}

//////////////////////////////////////////////////////////
//函数说明
//   读取SWS扫描的原始数据
//Add by wanxin
//Time：20140603
//////////////////////////////////////////////////////////
BOOL CDataHandleDlg::GetOrigenalDataFromTxt(CString strFileName, CString &strErr)
{
	CStdioFile txtfile(strFileName, CFile::typeText|CFile::modeRead);
	CString	strTemp;
	CString strWriteBuffer;
		CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	PAutoScanParam	pScanParam;
    DWORD	m_dwChannelCount;
	DWORD	m_dwSampleCount;
	DWORD   m_dwSweepCount;
	for (int nindex=0;nindex<4;nindex++)
	{
		m_dwmarkindex[nindex]=0;
	}
	
	file_output = new info_file; 
	
	file_output->point_head = new stAutoScanParam;	//allocate memory
	
	pScanParam = file_output->point_head;
	
	try
	{
		for (DWORD i = 0; i < 5; i++)
		{
			txtfile.ReadString(strTemp);
		}
		
		txtfile.ReadString(strTemp);
		int nPos = strTemp.Find("\"", 2);
		strTemp.Delete(0, nPos+2);
		strTemp.TrimLeft("\"");
		strTemp.TrimRight("\"");
		pScanParam->m_bDoPDL = atoi(strTemp);
		int i = 0;
		for (i = 0; i < 8; i++)
		{
			txtfile.ReadString(strTemp);
		}
		
		txtfile.ReadString(strTemp);
		nPos = strTemp.Find("\"", 2);
		strTemp.Delete(0, nPos+2);
		strTemp.TrimLeft("\"");
		strTemp.TrimRight("\"");
		m_dwSampleCount = pScanParam->m_8164ScanParam.m_dwSampleCount = atol(strTemp);
		
		txtfile.ReadString(strTemp);
		nPos = strTemp.Find("\"", 2);
		strTemp.Delete(0, nPos+2);
		strTemp.TrimLeft("\"");
		strTemp.TrimRight("\"");
		m_dwChannelCount = pScanParam->m_8164ScanParam.m_dwChannelNumber = atoi(strTemp);
		
		file_output->info_channel.index = pScanParam->m_8164ScanParam.m_dwChannelNumber;	
		file_output->length_head = sizeof(stAutoScanParam);
		file_output->length_wl = m_dwSampleCount * sizeof(DWORD);
		
		txtfile.ReadString(strTemp);
		
		if (pScanParam->m_bDoPDL) //channel_info:IL or IL and PDL
		{
			txtfile.ReadString(strTemp);
			nPos = strTemp.Find("\"", 2);
			strTemp.Delete(0, nPos+2);
			strTemp.TrimLeft("\"");
			strTemp.TrimRight("\"");
			m_dwSweepCount = file_output->info_channel.SweepCount = atoi(strTemp);
			
			file_output->info_channel.length = 4*m_dwChannelCount*m_dwSampleCount * sizeof(DWORD);
		}
		else
		{
			//other
		}
		
		for (i = 0; i < 3; i++)
		{
			txtfile.ReadString(strTemp);
		}
		
		file_output->point_Fre = new double[m_dwSampleCount];  //allocate memory
		file_output->point_Fre2 = new double[m_dwSampleCount]; 
		for (i = 0; i < m_dwChannelCount; i++)
		{
			file_output->info_channel.point[i] = new DWORD[4*m_dwSampleCount];  //allocate memory
		}
		double dblfrsqoffse=1000000;
		
		for (DWORD dwIndex = 0; dwIndex < m_dwSampleCount; dwIndex++)
		{
			double	dblTempValue = 0.0;
			txtfile.ReadString(strTemp);
			char *chToken = strtok(strTemp.GetBuffer(1024), "\t");
			dblTempValue = atof(chToken);
			file_output->point_Fre[dwIndex] = dblTempValue;
			file_output->point_Fre2[dwIndex] = dblTempValue-m_InitPara.dblInputspacing;
			strWriteBuffer.Format("%.3f,", file_output->point_Fre[dwIndex]);
			if (fabs(dblTempValue-m_InitPara.dblStartFre)<dblfrsqoffse)
			{
				dblfrsqoffse=fabs(dblTempValue-m_InitPara.dblcheckspacing);
				m_dwmarkindex[0]=dwIndex;
			}
			
			for (i = 0; i < m_dwChannelCount; i++)
			{
				//MAX IL
				chToken = strtok(NULL, "\t");
				file_output->info_channel.point[i][dwIndex] = (DWORD)(fabs(atof(chToken)*1000));
				
				//MIN IL
				chToken = strtok(NULL, "\t");
				file_output->info_channel.point[i][m_dwSampleCount+dwIndex] = (DWORD)(fabs(atof(chToken)*1000));
				
				//AVG IL
				chToken = strtok(NULL, "\t");
				file_output->info_channel.point[i][(2*m_dwSampleCount)+dwIndex] = (DWORD)(fabs(atof(chToken)*1000));
				//file_output->info_channel.point[i][dwIndex] = (DWORD)(fabs(atof(chToken)*1000));
				
				//PDL
				chToken = strtok(NULL, "\t");
				file_output->info_channel.point[i][(3*m_dwSampleCount)+dwIndex] = (DWORD)(fabs(atof(chToken)*1000));
				//	file_output->info_channel.point[i][m_dwSampleCount+dwIndex] = (DWORD)(fabs(atof(chToken)*1000));
				
				//				strWriteBuffer.Format("%d,%d,%d,%d,", file_output->info_channel.point[i][dwIndex],
				//					file_output->info_channel.point[i][m_dwSampleCount+dwIndex],
				//					file_output->info_channel.point[i][2*m_dwSampleCount+dwIndex],
				//					file_output->info_channel.point[i][3*m_dwSampleCount+dwIndex]);
				
			}
		}
		if (m_bsigle)
		{
			if (m_InitPara.dwABmodule>0)
			{
				
				if (m_nTypeAB==1)
				{
                    if ((double)(file_output->info_channel.point[0][m_InitPara.dwABrow]/1000.0)>m_InitPara.dblABIL)
					{
						strTemp.Format("原始数据中%d行的IL:%.2fdbm值大于配置的%.2f,数据可能是B类型,请检查",m_InitPara.dwABrow,(double)(file_output->info_channel.point[0][m_InitPara.dwABrow]/1000.0),m_InitPara.dblABIL);
						pMainWnd->m_plogDlg->LogInfo(strTemp,COLOR_RED);
						throw strTemp.GetBuffer(0);
					}
				}
				else
				{
					if ((double)(file_output->info_channel.point[0][m_InitPara.dwABrow]/1000.0)<m_InitPara.dblABIL)
					{
						strTemp.Format("原始数据中%d行的IL:%.2fdbm值小于配置的%.2f,数据可能是A类型,请检查",m_InitPara.dwABrow,(double)(file_output->info_channel.point[0][m_InitPara.dwABrow]/1000.0),m_InitPara.dblABIL);
						pMainWnd->m_plogDlg->LogInfo(strTemp,COLOR_RED);
						throw strTemp.GetBuffer(0);
					}
				}
				
			}
		}
		if (m_InitPara.dwcheckmodule>0)
		{
			
			if ((double)(file_output->info_channel.point[0][m_InitPara.dwcheckrow]/1000.0)>m_InitPara.dblcheckIL)
			{
				strTemp.Format("原始数据中%d行的IL:%.2fdbm值大于配置的%.2f,请检查！",m_InitPara.dwcheckrow,(double)(file_output->info_channel.point[0][m_InitPara.dwcheckrow]/1000.0),m_InitPara.dblcheckIL);
				throw strTemp.GetBuffer(0);
			}
		}
		/*	DWORD deTemp[4*20000];
		if (m_dwSampleCount<4)
		{
		if (file_output->info_channel.point[0][m_dwmarkindex[0]]>5*1000)
		{
		for (DWORD dwIndex = 0; dwIndex < m_dwSampleCount; dwIndex++)
		{
		deTemp[dwIndex]=file_output->info_channel.point[0][dwIndex];
		deTemp[m_dwSampleCount+dwIndex]=file_output->info_channel.point[0][m_dwSampleCount+dwIndex];
		
		  deTemp[(2*m_dwSampleCount)+dwIndex]=file_output->info_channel.point[0][(2*m_dwSampleCount)+dwIndex];
		  
			deTemp[(3*m_dwSampleCount)+dwIndex]=file_output->info_channel.point[0][(3*m_dwSampleCount)+dwIndex] ;
			
			  file_output->info_channel.point[0][dwIndex]=file_output->info_channel.point[1][dwIndex];
			  file_output->info_channel.point[0][m_dwSampleCount+dwIndex]=file_output->info_channel.point[1][m_dwSampleCount+dwIndex];
			  
				file_output->info_channel.point[0][(2*m_dwSampleCount)+dwIndex]=file_output->info_channel.point[1][(2*m_dwSampleCount)+dwIndex];
				
				  file_output->info_channel.point[0][(3*m_dwSampleCount)+dwIndex]=file_output->info_channel.point[1][(3*m_dwSampleCount)+dwIndex] ;
				  
					file_output->info_channel.point[1][dwIndex]=deTemp[dwIndex];
					file_output->info_channel.point[1][m_dwSampleCount+dwIndex]=deTemp[m_dwSampleCount+dwIndex];
					
					  file_output->info_channel.point[1][(2*m_dwSampleCount)+dwIndex]=deTemp[(2*m_dwSampleCount)+dwIndex];
					  
						file_output->info_channel.point[1][(3*m_dwSampleCount)+dwIndex]=deTemp[(3*m_dwSampleCount)+dwIndex] ;
						
						  }
						  
							}
		}*/
	}
	catch (char *lpszErrMsg)
	{
		if (txtfile != CFile::hFileNull)
		{
			txtfile.Close();
		}
		strErr.Format("%s", lpszErrMsg);
		MessageBox(strErr);
		return FALSE;
	}
	
	txtfile.Close();
	pScanParam = NULL;
	
	return TRUE;
}
//////////////////////////////////////////////////////////
//函数说明
//   获得对应通道的ITU 频率、波长
//Add by wanxin
//Time：20140603
//////////////////////////////////////////////////////////
void CDataHandleDlg::InitializeITUInfo()
{
	DWORD  Itu_f;
	
	Itu_f = (DWORD)(m_InitPara.dblStopFre*10000);
	
	for (int i=0 ;i < m_nTotalChanel; i++)
	{
		//		if (m_bP1P2)
		//		{
		//			if (i%2==0)
		//			{
		//               itu[i].value = (double)Itu_f/10000 - i*m_InitPara.dblInputspacing;
		//			}
		//			else
		//			{
		//              itu[i].value = (double)Itu_f/10000 - (i-1)*m_InitPara.dblInputspacing;
		//			}
		//		}
		//		else
		//		{
		itu[i].value = (double)Itu_f/10000 - i*m_InitPara.dblInputspacing;
		//	}
		itu[i].value_wl = LIGHT / (itu[i].value);
		itu[i].channel_num = -1;
	}
}
//////////////////////////////////////////////////////////
//函数说明
//   计算通道中最大、最小差损
//Add by wanxin
//Time：20140603
//////////////////////////////////////////////////////////
void CDataHandleDlg::MinMaxIL()
{
	//location data
	DWORD	dwSampleCount;
	DWORD*  pdwChannelILArray;
	
	DWORD   max_il		 = 0;
	DWORD   max_il_index = -1;
	DWORD   min_il		 = 0;
	DWORD   min_il_index = -1;
	
	DWORD   max_il_maxline		 = 0;
	DWORD   max_il_index_maxline = -1;
	DWORD   min_il_maxline		 = 0;
	DWORD   min_il_index_maxline = -1;
	
	DWORD   max_il_avgline		 = 0;
	DWORD   max_il_index_avgline = -1;
	DWORD   min_il_avgline		 = 0;
	DWORD   min_il_index_avgline = -1;
	DWORD   avgilvalue=0;
	DWORD   mid_il;	
	DWORD  dwStartIndex, dwStopIndex;
	DWORD  dwThroughStartIndex,dwThroughStopIndex;
	
	BOOL   bConcave;
	
#if 1
	double  dblOffset = (m_InitPara.dblInputspacing); 
#else // we must use the +/- 100GHz Space data here
    double  dblOffset = 70; // it is 100GHz here
#endif
	
	double*  pdblWavelengthArray;
	
	DWORD   dwScanChCount,dwScanChIndex;
	
	// initialize the current channel count 
	
    dwSampleCount = file_output->point_head->m_8164ScanParam.m_dwSampleCount;
	
	// the scan channel count
	dwScanChCount = file_output->info_channel.index;	
	
	for(dwScanChIndex = 0; dwScanChIndex < dwScanChCount;dwScanChIndex++)
	{
		// note: there are only one channel data
		// so the channel IL array must be zero
		DWORD nITUChCount = 0;
		
		pdwChannelILArray = file_output->info_channel.point[dwScanChIndex];
		
		//find out the min_il and max_il of every channel
		for(DWORD dwChannelIndex = 0;dwChannelIndex < (DWORD)m_nTotalChanel ;dwChannelIndex++)
		{
			max_il		 = 0;
			max_il_index = -1;
			min_il		 = 0;
			min_il_index = -1;
			avgilvalue=0;
			// retrieve the wavelength array
			pdblWavelengthArray = file_output->point_Fre;
			if (m_bP1P2)
			{
				if (dwScanChIndex%2!=0)
				{
					pdblWavelengthArray = file_output->point_Fre2;
				}
			}
#if 0			
			min_il = *pdwChannelILArray;
			max_il = *pdwChannelILArray;
#endif		
			dblOffset = (m_InitPara.dblInputspacing); // it is 50GHz here
			
			// find the start and stop index value here
			
			if(!GetDataIndex(pdblWavelengthArray,
				dwSampleCount,
				(DWORD)itu[dwChannelIndex].value,
				dblOffset,
				&dwStartIndex, 
				&dwStopIndex))
			{
				MessageBox("Get the data index error","Error",MB_OK|MB_ICONERROR);
				return;
			}
			
			
			// find the max and min IL index 			
			// the ITU channel is an invalid channel
			if((*(pdwChannelILArray+dwSampleCount*m_InitPara.dwDataType + dwStartIndex) < *(pdwChannelILArray +dwSampleCount*m_InitPara.dwDataType+ (dwStartIndex+dwStopIndex)/2)) ||
				(*(pdwChannelILArray +dwSampleCount*m_InitPara.dwDataType+ dwStopIndex) < *(pdwChannelILArray +dwSampleCount*m_InitPara.dwDataType+ (dwStartIndex+dwStopIndex)/2)) ||
				(*(pdwChannelILArray+dwSampleCount*m_InitPara.dwDataType + (dwStartIndex+dwStopIndex)/2) > 15000)
				)
			{
				// skip to find this channel max and min IL value
				// this channel is an invalid channel			
				// block band
				bConcave = FALSE;						
			}
			else
			{
				// pass band
				bConcave = TRUE;
				// find the clear through band min and max value and index
				// Get the +/-25GHz MaxIL,index and Min IL,index value.
				dblOffset = m_InitPara.dblBW_Offset; //
				// find the start and stop index value here
				
				if(!GetDataIndex(pdblWavelengthArray,
					dwSampleCount,
					(DWORD)itu[dwChannelIndex].value,
					dblOffset,
					&dwThroughStartIndex, 
					&dwThroughStopIndex))
				{
					MessageBox("Get the data index error","Error",MB_OK|MB_ICONERROR);
					return;
				}
				
				
				
				
				// 2005- 12-06 add by yangjie
				//min_il = *(pdwChannelILArray +dwSampleCount+ dwThroughStartIndex);
				max_il = *(pdwChannelILArray + dwThroughStartIndex);
				min_il = *(pdwChannelILArray + dwThroughStartIndex);
				// the ITU channel is valid channel 
				// retrieve the min and max value here
				for(DWORD l = dwThroughStartIndex; l < dwThroughStopIndex;l++)
				{
					
					mid_il=*(pdwChannelILArray + l);
					if( max_il <= mid_il)
					{
						max_il = mid_il;
						max_il_index = l;
					}
					if( min_il >= mid_il)
					{
						min_il = mid_il;
						min_il_index = l;
					}
				}
				max_il_maxline = *(pdwChannelILArray +dwSampleCount+ dwThroughStartIndex);
				min_il_maxline = *(pdwChannelILArray +dwSampleCount+ dwThroughStartIndex);
				// the ITU channel is valid channel 
				// retrieve the min and max value here
				int l = 0;
				for( l = dwThroughStartIndex; l < dwThroughStopIndex;l++)
				{
					
					mid_il=*(pdwChannelILArray +dwSampleCount+ l);
					if( max_il_maxline <= mid_il)
					{
						max_il_maxline = mid_il;
						max_il_index_maxline = l;
					}
					if( min_il_maxline >= mid_il)
					{
						min_il_maxline = mid_il;
						min_il_index_maxline = l;
					}
				}
				
				max_il_avgline = *(pdwChannelILArray +2*dwSampleCount+ dwThroughStartIndex);
				min_il_avgline = *(pdwChannelILArray +2*dwSampleCount+ dwThroughStartIndex);
				// the ITU channel is valid channel 
				// retrieve the min and max value here
				int index=0;
				DWORD ilsum=0;
				for( l = dwThroughStartIndex; l < dwThroughStopIndex;l++)
				{
					
					mid_il=*(pdwChannelILArray +2*dwSampleCount+ l);
					ilsum+=mid_il;
					index++;
					if( max_il_avgline <= mid_il)
					{
						max_il_avgline = mid_il;
						max_il_index_avgline = l;
					}
					if( min_il_avgline >= mid_il)
					{
						min_il_avgline = mid_il;
						min_il_index_avgline = l;
					}
				}
				avgilvalue=ilsum/index;
			}
			
			// record the concave property
			// 2006-03-02 added by yangjie
			if (bConcave)
			{
				
				if(il[nITUChCount].m_bConcave == bConcave)
				{
					MessageBox("扫描数据通道重复!", "错误!", MB_ICONERROR|MB_OKCANCEL);
				}
				else
				{
					il[nITUChCount].m_bConcave = bConcave;
				}
				
				//output the result
				il[nITUChCount].max		= max_il;
				il[nITUChCount].max_index  = max_il_index;
				il[nITUChCount].min		= min_il_maxline;
				il[nITUChCount].min_index  = min_il_index_maxline;
				il[nITUChCount].avgIL=avgilvalue;
				il[nITUChCount].m_dwStartIndex = dwStartIndex;
				il[nITUChCount].m_dwStopIndex  = dwStopIndex;
				il[nITUChCount].m_dwPortIndex = dwScanChIndex;
				//maxline
				maxline_il[nITUChCount].max		= max_il_maxline;
				maxline_il[nITUChCount].max_index  = max_il_index_maxline;
				maxline_il[nITUChCount].min		= min_il_maxline;
				maxline_il[nITUChCount].min_index  = min_il_index_maxline;
				
				maxline_il[nITUChCount].m_dwStartIndex = dwStartIndex;
				maxline_il[nITUChCount].m_dwStopIndex  = dwStopIndex;
				maxline_il[nITUChCount].m_dwPortIndex = dwScanChIndex;
				//minline
				minline_il[nITUChCount].max		= max_il;
				minline_il[nITUChCount].max_index  = max_il_index;
				minline_il[nITUChCount].min		= min_il;
				minline_il[nITUChCount].min_index  = min_il_index;
				
				minline_il[nITUChCount].m_dwStartIndex = dwStartIndex;
				minline_il[nITUChCount].m_dwStopIndex  = dwStopIndex;
				minline_il[nITUChCount].m_dwPortIndex = dwScanChIndex;
				
				//avg
				//minline
				avgline_il[nITUChCount].max		= max_il_avgline;
				avgline_il[nITUChCount].max_index  = max_il_index_avgline;
				avgline_il[nITUChCount].min		= min_il_avgline;
				avgline_il[nITUChCount].min_index  = min_il_index_avgline;
				avgline_il[nITUChCount].avgIL=avgilvalue;
				avgline_il[nITUChCount].m_dwStartIndex = dwStartIndex;
				avgline_il[nITUChCount].m_dwStopIndex  = dwStopIndex;
				avgline_il[nITUChCount].m_dwPortIndex = dwScanChIndex;
				// calculate the channel count per curve
				m_pdwChCountPerCurve[dwScanChIndex]++;
			}
			
			// until to  here the test channel is valid channel
			nITUChCount ++;
			
		}
	}
	
}
BOOL CDataHandleDlg::GetDataIndex(double* pdblDataArray,DWORD dwSampleCount, double dblITUFreq, double dblOffSet, PDWORD pdwStartIndex, PDWORD pdwStopIndex)
{
	DWORD	dwDataIndex;
	//	LONG	lDiff1, lDiff2;
	BOOL	bDataFound = FALSE;
	
	double   dblStartData,dblStopData;
	
	try
	{
#if 0  // 2005-12-06 modified by yangjie
		// Calculate the startData
		dblStartData = DATA_FACTOR*LIGHT/(dblITUFreq - dblOffSet);
		// Calculate the stop data
		dblStopData = DATA_FACTOR*LIGHT/(dblITUFreq + dblOffSet);
#else
		// Calculate the startData
		dblStartData = (dblITUFreq + dblOffSet);
		// Calculate the stop data
		dblStopData = (dblITUFreq - dblOffSet);
#endif
		
		// Is the start data out of range
		if(dblStartData > pdblDataArray[0])
		{
			*pdwStartIndex = 0;
			throw 0;
		}
		
		// Is the stop data out of range
		if(dblStopData < pdblDataArray[dwSampleCount-1]-1.0)
		{
			*pdwStartIndex = dwSampleCount-1;
			throw 0;
		}
		
		// the start data index
		for(dwDataIndex = 0; 
		dwDataIndex < dwSampleCount; dwDataIndex ++)
		{
			if(pdblDataArray[dwDataIndex] <= dblStartData)
			{
				*pdwStartIndex = dwDataIndex-1;
				bDataFound = TRUE;
				break;
			}
		}
		if(!bDataFound)			
			throw 0;
		
		// initialize the dataFound
		bDataFound = FALSE;
		
		// find the stop data index
        for(; dwDataIndex < dwSampleCount; dwDataIndex ++)
		{
			if(pdblDataArray[dwDataIndex] <= dblStopData+0.6)
			{
				*pdwStopIndex = dwDataIndex-1;
				bDataFound = TRUE;
				break;
			}
		}
		
		if(!bDataFound)
			throw 0;
		
		// until to here, the function is OK now
		bDataFound = TRUE;
	}
	
	catch(int nErrorCode)
	{
		nErrorCode = 0;
	}
	
	return bDataFound;
}
//////////////////////////////////////////////////////////
//函数说明
//   计算通道中带宽
//Add by wanxin
//Time：20140603
//////////////////////////////////////////////////////////
void CDataHandleDlg::CwValue(int cw_type)
{
	int     cw_index    = -1;     //the flag of array_cw
	
	DWORD   offset		= 0;
	DWORD   index		= -1;
	DWORD   value		= 0;
	DWORD   value_cw;
	DWORD   value_cw1;
	
	BOOL    bConcave;
	
	DWORD	dwCurveCount,dwCurveIndex;
	DWORD	m_dwSampleCount;
	DWORD*  pdwChannelILArray;
	double*  dblWavelengthArray;
	
	DWORD   dwStartIndex,dwStopIndex;
	int nusedata=0;
	//if requirements of bandwidth vary, here must vary. 
	switch(cw_type)
	{
		// use #define offset_cw_0.5dbBW,here.
	case 0: offset = (DWORD)(m_InitPara.dblFirstPassband*1000);
		cw_index = 0;
		//	nusedata=0;
		break;
		// use #define offset_cw_1dbBW,here.
	case 1: offset = (DWORD)(m_InitPara.dblSecondPassband*1000);
		cw_index = 1;
		//	nusedata=0;
		break;
		// use #define offset_cw_3dbBW,here.
	case 2: offset = (DWORD)(m_InitPara.dblThirdPassband*1000);
		cw_index = 2;
		
		break;
	case 3: offset = (DWORD)(m_InitPara.dblFourthPassband*1000);
		cw_index = 3;
		//	nusedata=0;
		break;
	case 4: offset = (DWORD)(m_InitPara.dblFifthPassband*1000);
		cw_index = 4;
		//	nusedata=1;
		break;
	case 5: offset = (DWORD)(m_InitPara.dblSixthPassband*1000);
		cw_index = 5;
		//	nusedata=1;
		break;
	case 6: offset = (DWORD)(m_InitPara.dblSeventhPassband*1000);
		cw_index = 6;
		//	nusedata=1;
		break;
	case 7: offset = (DWORD)(3*1000);
		cw_index = 7;
		//	nusedata=1;
		break;	
	default:
		break;
	}
	if (cw_index<7)
	{
		if (offset<10000)
		{
			nusedata=m_InitPara.dwMINDataType;
		}
		else
		{
			nusedata=m_InitPara.dwMAXDataType;
		}
	}
	else
	{
		nusedata=m_InitPara.dwDataType;
	}
	
	m_dwSampleCount   = file_output->point_head->m_8164ScanParam.m_dwSampleCount;
	dwCurveCount      = file_output->info_channel.index;	
	//dblWavelengthArray = file_output->point_Fre;
	
	//output result
	for (DWORD i = 0; i < (DWORD)m_nTotalChanel; i++)
	{
		// initialize the index value, -1 means to invalid index
		index = -1;
		if (m_bP1P2)
		{
			if (i%2==0)
			{
				dblWavelengthArray = file_output->point_Fre;
			}
			else
			{
				dblWavelengthArray = file_output->point_Fre2;
			}
		}
		else
		{
			dblWavelengthArray = file_output->point_Fre;
		}
		// get the start index and stop index
#if 0
		dwStartIndex = il[m_nValidITUChCount].m_dwStartIndex;
		dwStopIndex  = il[m_nValidITUChCount].m_dwStopIndex;
#else
		dwStartIndex = il[i].m_dwStartIndex;
		dwStopIndex  = il[i].m_dwStopIndex;
#endif
		
		// get the current curve index
		dwCurveIndex = il[i].m_dwPortIndex;
		
		// the only one channel index
		pdwChannelILArray = file_output->info_channel.point[dwCurveIndex];
		
		// use the curve property
		bConcave = il[i].m_bConcave;
		
		if(bConcave) // pass band
		{
			index = dwStartIndex;
			double a=0,b=0,c=0;
			DWORD l,r;
			switch(nusedata) 
			{
			case 0:
				for ( l = dwStartIndex; l<minline_il[i].max_index;l++)
				{
					value_cw = *(pdwChannelILArray + l);
					value_cw1 = *(pdwChannelILArray + 1 + l);
					
					if (( value_cw >= (minline_il[i].max + offset)) 
						&& ( value_cw1 < (minline_il[i].max + offset)))
					{
						value = value_cw;
						index = l;
						break;			
					}
				}
				
				// Left wavelength index value
				cw[cw_index][i].left_index = index;
				// left wavelength frequency(THz)
				//by dongm-内插找到最好的频率
				a=0,b=0,c=0;
				if (value_cw-minline_il[i].max>offset)
				{
					a=fabs(value_cw-minline_il[i].max - offset)/(double)fabs(value_cw-value_cw1);
				}
				else
				{
					a=fabs(minline_il[i].max + offset-value_cw)/(double)fabs(value_cw1-value_cw);
				}
				b=*(dblWavelengthArray + index)-*(dblWavelengthArray + index+1);
				c=*(dblWavelengthArray + index)-a*b;
				cw[cw_index][i].left_frequency = c;
				// left wavelength value,that is multiply 1000
				cw[cw_index][i].left = LIGHT/(cw[cw_index][i].left_frequency);
				
				// 
				index = dwStopIndex;
				
				//find right point: from the min_index to the stop index
				for ( r = minline_il[i].min_index; r< dwStopIndex;r++)
				{
					value_cw = *(pdwChannelILArray + r);
					value_cw1 = *(pdwChannelILArray + 1 + r);
					
					if (( value_cw <= (minline_il[i].max + offset))
						&& ( value_cw1 > (minline_il[i].max + offset)))
					{
						value = value_cw;
						index = r;
						break;			
					}
				} //end for
				
				// right wavelength index value
				cw[cw_index][i].right_index = index;
				// right frequency
				a=0,b=0,c=0;
				if (value_cw-minline_il[i].max>offset)
				{
					a=fabs(value_cw-minline_il[i].max - offset)/(double)fabs(value_cw-value_cw1);
				}
				else
				{
					a=fabs(minline_il[i].max + offset-value_cw)/(double)fabs(value_cw1-value_cw);
				}
				//a=fabs(value_cw-il[i].min - offset)/(double)fabs(value_cw-value_cw1);
				b=*(dblWavelengthArray + index)-*(dblWavelengthArray + index+1);
				c=*(dblWavelengthArray + index)-a*b;
				cw[cw_index][i].right_frequency =c;
				// right wavelength
				cw[cw_index][i].right = LIGHT/(cw[cw_index][i].right_frequency);
				
				//result : center wavelength value
				cw[cw_index][i].cw = ((cw[cw_index][i].right_frequency + cw[cw_index][i].left_frequency)/2);
				break;
			case 1:
				for ( l = maxline_il[i].max_index; l>dwStartIndex;l--)
				{
					value_cw = *(pdwChannelILArray +m_dwSampleCount+ l);
					value_cw1 = *(pdwChannelILArray +m_dwSampleCount+ 1 + l);
					
					if (( value_cw >= (maxline_il[i].max + offset)) 
						&& ( value_cw1 < (maxline_il[i].max + offset)))
					{
						value = value_cw;
						index = l;
						break;			
					}
				}
				
				// Left wavelength index value
				cw[cw_index][i].left_index = index;
				// left wavelength frequency(THz)
				//by dongm-内插找到最好的频率
				a=0,b=0,c=0;
				if (value_cw-maxline_il[i].max>offset)
				{
					a=fabs(value_cw-maxline_il[i].max - offset)/(double)fabs(value_cw-value_cw1);
				}
				else
				{
					a=fabs(maxline_il[i].max + offset-value_cw)/(double)fabs(value_cw1-value_cw);
				}
				b=*(dblWavelengthArray + index)-*(dblWavelengthArray + index+1);
				c=*(dblWavelengthArray + index)-a*b;
				cw[cw_index][i].left_frequency = c;
				// left wavelength value,that is multiply 1000
				cw[cw_index][i].left = LIGHT/(cw[cw_index][i].left_frequency);
				
				// 
				index = dwStopIndex;
				
				//find right point: from the min_index to the stop index
				
				for ( r = maxline_il[i].min_index; r< dwStopIndex;r++)
				{
					value_cw = *(pdwChannelILArray +m_dwSampleCount+ r);
					value_cw1 = *(pdwChannelILArray+m_dwSampleCount + 1 + r);
					
					if (( value_cw <= (maxline_il[i].max + offset))
						&& ( value_cw1 > (maxline_il[i].max + offset)))
					{
						value = value_cw;
						index = r;
						break;			
					}
				} //end for
				
				// right wavelength index value
				cw[cw_index][i].right_index = index;
				// right frequency
				a=0,b=0,c=0;
				if (value_cw-maxline_il[i].max>offset)
				{
					a=fabs(value_cw-maxline_il[i].max - offset)/(double)fabs(value_cw-value_cw1);
				}
				else
				{
					a=fabs(maxline_il[i].max + offset-value_cw)/(double)fabs(value_cw1-value_cw);
				}
				//a=fabs(value_cw-il[i].min - offset)/(double)fabs(value_cw-value_cw1);
				b=*(dblWavelengthArray + index)-*(dblWavelengthArray + index+1);
				c=*(dblWavelengthArray + index)-a*b;
				cw[cw_index][i].right_frequency =c;
				// right wavelength
				cw[cw_index][i].right = LIGHT/(cw[cw_index][i].right_frequency);
				
				//result : center wavelength value
				cw[cw_index][i].cw = ((cw[cw_index][i].right_frequency + cw[cw_index][i].left_frequency)/2);
				break;
			case 2:
				for ( l = avgline_il[i].max_index; l>dwStartIndex;l--)
				{
					value_cw = *(pdwChannelILArray +2*m_dwSampleCount+ l);
					value_cw1 = *(pdwChannelILArray +2*m_dwSampleCount+ 1 + l);
					
					if (( value_cw >= (avgline_il[i].max + offset)) 
						&& ( value_cw1 < (avgline_il[i].max + offset)))
					{
						value = value_cw;
						index = l;
						break;			
					}
				}
				
				// Left wavelength index value
				cw[cw_index][i].left_index = index;
				// left wavelength frequency(THz)
				//by dongm-内插找到最好的频率
				a=0,b=0,c=0;
				if (value_cw-avgline_il[i].max>offset)
				{
					a=fabs(value_cw-avgline_il[i].max - offset)/(double)fabs(value_cw-value_cw1);
				}
				else
				{
					a=fabs(avgline_il[i].max + offset-value_cw)/(double)fabs(value_cw1-value_cw);
				}
				b=*(dblWavelengthArray + index)-*(dblWavelengthArray + index+1);
				c=*(dblWavelengthArray + index)-a*b;
				cw[cw_index][i].left_frequency = c;
				// left wavelength value,that is multiply 1000
				cw[cw_index][i].left = LIGHT/(cw[cw_index][i].left_frequency);
				
				// 
				index = dwStopIndex;
				
				//find right point: from the min_index to the stop index
				
				for ( r = avgline_il[i].min_index; r< dwStopIndex;r++)
				{
					value_cw = *(pdwChannelILArray +2*m_dwSampleCount+ r);
					value_cw1 = *(pdwChannelILArray+2*m_dwSampleCount + 1 + r);
					
					if (( value_cw <= (avgline_il[i].max + offset))
						&& ( value_cw1 > (avgline_il[i].max + offset)))
					{
						value = value_cw;
						index = r;
						break;			
					}
				} //end for
				
				// right wavelength index value
				cw[cw_index][i].right_index = index;
				// right frequency
				a=0,b=0,c=0;
				if (value_cw-avgline_il[i].max>offset)
				{
					a=fabs(value_cw-avgline_il[i].max - offset)/(double)fabs(value_cw-value_cw1);
				}
				else
				{
					a=fabs(avgline_il[i].max + offset-value_cw)/(double)fabs(value_cw1-value_cw);
				}
				//a=fabs(value_cw-il[i].min - offset)/(double)fabs(value_cw-value_cw1);
				b=*(dblWavelengthArray + index)-*(dblWavelengthArray + index+1);
				c=*(dblWavelengthArray + index)-a*b;
				cw[cw_index][i].right_frequency =c;
				// right wavelength
				cw[cw_index][i].right = LIGHT/(cw[cw_index][i].right_frequency);
				
				//result : center wavelength value
				cw[cw_index][i].cw = ((cw[cw_index][i].right_frequency + cw[cw_index][i].left_frequency)/2);
				break;
			default:
				break;
			}
			
			
		}
		
	}//end for		
}
//函数说明
//   计算通道中带宽
//Add by dongm
//Time：20141104
//////////////////////////////////////////////////////////
void CDataHandleDlg::CwstopValue(int cw_type)
{
	int     cw_index    = -1;     //the flag of array_cw
	
	DWORD   offset		= 0;
	DWORD   index		= -1;
	DWORD   value		= 0;
	DWORD   value_cw;
	DWORD   value_cw1;
	
	BOOL    bConcave;
	
	DWORD	dwCurveCount,dwCurveIndex;
	DWORD	m_dwSampleCount;
	DWORD*  pdwChannelILArray;
	double*  dblWavelengthArray;
	
	DWORD   dwStartIndex,dwStopIndex;
	
	//if requirements of bandwidth vary, here must vary. 
	switch(cw_type)
	{
		// use #define offset_cw_0.5dbBW,here.
	case 0: offset = (DWORD)(m_InitPara.dblFirststopband*1000);
		cw_index = 0;
		break;
		// use #define offset_cw_1dbBW,here.
	case 1: offset = (DWORD)(m_InitPara.dblSecondstopband*1000);
		cw_index = 1;
		break;
		// use #define offset_cw_3dbBW,here.
	case 2: offset = (DWORD)(m_InitPara.dblThirdstopband*1000);
		cw_index = 2;
		break;
	case 3: offset = (DWORD)(m_InitPara.dblFourthstopband*1000);
		cw_index = 3;
		break;
	case 4: offset = (DWORD)(m_InitPara.dblFifthstopband*1000);
		cw_index = 4;
		break;
	case 5: offset = (DWORD)(m_InitPara.dblSixthstopband*1000);
		cw_index = 5;
		break;
		
	default:
		break;
	}
	m_dwSampleCount   = file_output->point_head->m_8164ScanParam.m_dwSampleCount;
	dwCurveCount      = file_output->info_channel.index;	
	//	dblWavelengthArray = file_output->point_Fre;
	
	//output result
	for (DWORD i = 0; i < (DWORD)m_nTotalChanel; i++)
	{
		// initialize the index value, -1 means to invalid index
		index = -1;
		if (m_bP1P2)
		{
			if (i%2==0)
			{
				dblWavelengthArray = file_output->point_Fre;
			}
			else
			{
				dblWavelengthArray = file_output->point_Fre2;
			}
		}
		else
		{
			dblWavelengthArray = file_output->point_Fre;
		}
		// get the start index and stop index
#if 0
		dwStartIndex = il[m_nValidITUChCount].m_dwStartIndex;
		dwStopIndex  = il[m_nValidITUChCount].m_dwStopIndex;
#else
		dwStartIndex = il[i].m_dwStartIndex;
		dwStopIndex  = il[i].m_dwStopIndex;
#endif
		
		// get the current curve index
		dwCurveIndex =abs((long) il[i].m_dwPortIndex-1);
		//dwCurveIndex = il[i].m_dwPortIndex;
		// the only one channel index
		pdwChannelILArray = file_output->info_channel.point[dwCurveIndex];
		
		// use the curve property
		bConcave = il[i].m_bConcave;
		
		if(bConcave) // pass band
		{
			index = dwStartIndex;
			
			//find left point: from start index to the min_index
			for (DWORD l = maxline_il[i].min_index; l>0;l--)
			{
				value_cw = *(pdwChannelILArray +m_dwSampleCount+ l);
				value_cw1 = *(pdwChannelILArray +m_dwSampleCount-1 + l);
				
				if (( value_cw >= (maxline_il[i].min + offset)) 
					&& ( value_cw1 < (maxline_il[i].min + offset)))
				{
					value = value_cw;
					index = l;
					break;			
				}
			}
			
			// Left wavelength index value
			cwstop[cw_index][i].left_index = index;
			// left wavelength frequency(THz)
			//by dongm-内插找到最好的频率
			double a=0,b=0,c=0;
			if (value_cw-maxline_il[i].min>offset)
			{
				a=fabs(value_cw-maxline_il[i].min - offset)/(double)fabs(value_cw-value_cw1);
			}
			else
			{
				a=fabs(il[i].min + offset-value_cw)/(double)fabs(value_cw1-value_cw);
			}
			b=*(dblWavelengthArray + index)-*(dblWavelengthArray + index+1);
			c=*(dblWavelengthArray + index)-a*b;
			cwstop[cw_index][i].left_frequency = c;
			// left wavelength value,that is multiply 1000
			cwstop[cw_index][i].left = LIGHT/(cw[cw_index][i].left_frequency);
			
			// 
			index = dwStopIndex;
			
			//find right point: from the min_index to the stop index
			for (DWORD r = maxline_il[i].min_index; r< dwStopIndex;r++)
			{
				value_cw = *(pdwChannelILArray +m_dwSampleCount+ r);
				value_cw1 = *(pdwChannelILArray +m_dwSampleCount+ 1 + r);
				
				if (( value_cw >= (maxline_il[i].min + offset))
					&& ( value_cw1 <(maxline_il[i].min + offset)))
				{
					value = value_cw;
					index = r;
					break;			
				}
			} //end for
			
			// right wavelength index value
			cwstop[cw_index][i].right_index = index;
			// right frequency
			a=0,b=0,c=0;
            if (value_cw-maxline_il[i].min>offset)
			{
				a=fabs(value_cw-maxline_il[i].min - offset)/(double)fabs(value_cw-value_cw1);
			}
			else
			{
				a=fabs(maxline_il[i].min + offset-value_cw)/(double)fabs(value_cw1-value_cw);
			}
			b=*(dblWavelengthArray + index)-*(dblWavelengthArray + index+1);
			c=*(dblWavelengthArray + index)-a*b;
			cwstop[cw_index][i].right_frequency =c;
			// right wavelength
			cwstop[cw_index][i].right = LIGHT/(cw[cw_index][i].right_frequency);
			
			//result : center wavelength value
			cwstop[cw_index][i].cw = ((cw[cw_index][i].right_frequency + cw[cw_index][i].left_frequency)/2);
		}	
	}//end for		
}
//////////////////////////////////////////////////////////
//函数说明
//   计算通道中实际测试ITU波长索引
//Add by wanxin
//Time：20140603
//////////////////////////////////////////////////////////
void CDataHandleDlg::ItuValue()
{
	double   offset = 10.0;  // note : it is use for 100GHz only
	
	for (int i=0 ;i < m_nTotalChanel; i++)
	{
		//note: l--int;m_dwChannelCount--DWORD(0x)
		for (int l = 0;l< m_nTotalChanel;l++)
		{			
			// use 3dB Bandwidth to judge which ITU grid is
			double value1 = cw[7][l].cw - offset;
			double value2 = cw[7][l].cw + offset;
			
			// The ITU grid must be in the middle of the 3dB bandwidth
			if (m_bP1P2)
			{
				if (i%2!=0)
				{
					if ( (itu[i].value+m_InitPara.dblInputspacing < value2)
						&& (itu[i].value+m_InitPara.dblInputspacing > value1) )
					{
						itu[i].channel_num = l+1;
						break;
					}	
					
				}
				else
				{
					if ( (itu[i].value < value2)
						&& (itu[i].value > value1) )
					{
						itu[i].channel_num = l;
						break;
					}	
				}
			}
			else
			{
				if ( (itu[i].value < value2)
					&& (itu[i].value > value1) )
				{
					itu[i].channel_num = l;
					break;
				}	
			}
			
		}	
		
	}	
}


//////////////////////////////////////////////////////////
//函数说明
//   计算要保存到测试模板中的数据
//Add by wanxin
//Time：20140603
//////////////////////////////////////////////////////////
BOOL CDataHandleDlg::ExcelValue()
{
	//local data
	DWORD	  channel_num;
	BOOL  bConcave;
	CString	strMsg;
	DWORD	dwCurveIndex;
	DWORD	dwCurveCount      = file_output->info_channel.index;	
	
	DWORD i;
	
	for (i=0 ;i <(DWORD)m_nTotalChanel; i++)
	{
		excel[i].itu = itu[i].value_wl;
		excel[i].il_avg = (double)il[i].avgIL/1000;
		
		channel_num = itu[i].channel_num;
		
		// this channel is active channel 
		if (channel_num != -1) 
		{
			// get the port index here
			dwCurveIndex = il[i].m_dwPortIndex;
			
			// use the curve property
			bConcave = il[i].m_bConcave;
			
			if(!bConcave) // block band
			{
				// 0.5dB block bandwidth
				excel[i].bw_05  = fabs(cw[1][channel_num].right_frequency - cw[1][channel_num].left_frequency)*DATA_FACTOR; 
				
				// 3dB clear block
				excel[i].bw_1  = min(fabs(cw[1][channel_num].right_frequency *DATA_FACTOR-itu[i].value),fabs(itu[i].value - DATA_FACTOR*cw[1][channel_num].left_frequency))*2; 
				
				// Max attenuation
				excel[i].iso_adj = MinIlValue(i,channel_num);
				if(excel[i].iso_adj > 60)
				{
					excel[i].iso_adj = 60;
					
				}
			}
			else // pass band
			{
				//calculate the Wavelength
				excel[i].wl = cw[7][channel_num].cw;
				
				// set the port index 
				//				excel[i].m_dwPortIndex = dwCurveIndex;
				
				//calculate WL Accuracy: shift
				excel[i].wl_accuracy = excel[i].wl - itu[i].value;
				
				//calculate MAX_IL
				MaxMinIlValue(i,channel_num, &excel[i].il_max, &excel[i].il_min);
				//MAX IL For All Port
				
				if (excel[i].il_max > TotalTestData.dblMaxILAllPort)
				{
					TotalTestData.dblMaxILAllPort		= excel[i].il_max;
					TotalTestData.dwMaxILAllPortIndex	= channel_num;
				}
				
				if (excel[i].il_min < TotalTestData.dblMinILAllPort)
				{
					TotalTestData.dblMinILAllPort		= excel[i].il_min;
					TotalTestData.dwMinILAllPortIndex	= channel_num;
				}
				//				//avg il
				//					
				//				if (excel[i].il_avg > TotalTestData.dblavgMaxILAllPort)
				//				{
				//					TotalTestData.dblavgMaxILAllPort		= excel[i].il_avg;
				//				
				//				}
				//			
				//				if (excel[i].il_avg < TotalTestData.dblavgMinILAllPort)
				//				{
				//					TotalTestData.dblavgMinILAllPort		= excel[i].il_avg;
				//					
				//				}
				double dblTemp = 0.0;
				
				
				
				
				//Port ISO
				if (m_InitPara.dwTotalChannel<2) 
				{
				}
				else
				{
					excel[i].Portiso_First_Value = PortIsoValue(i, channel_num,  m_InitPara.dblPortISO_First_band);//+/- First band Adj Total ISO
					
					excel[i].Portiso_Second_Value = PortIsoValue(i, channel_num,  m_InitPara.dblPortISO_Second_band);//+/- First band Adj Total ISO
				}
				
				
				//Adj Total ISO
				if (!m_bfourline) 
				{
					
					
					
					excel[i].iso_First_Value = IsoValue(i, channel_num, (m_InitPara.dblInputspacing), (DWORD)(m_InitPara.dblISO_First_band), &dblTemp);//+/- First band Adj Total ISO
					
					
					excel[i].iso_Second_Value = IsoValue(i, channel_num, (m_InitPara.dblInputspacing), (DWORD)(m_InitPara.dblISO_Second_band), &dblTemp);//+/- Second band Adj Total ISO
					
					
					excel[i].iso_Third_Value = IsoValue(i, channel_num, (m_InitPara.dblInputspacing), (DWORD)(m_InitPara.dblISO_Third_band), &dblTemp);//+/- Third band Adj Total ISO
					
					
					excel[i].iso_Fourth_Value = IsoValue(i, channel_num, (m_InitPara.dblInputspacing), (DWORD)(m_InitPara.dblISO_Fourth_band), &dblTemp);//+/- Fourth band Adj Total ISO
					
					
					excel[i].iso_Fifth_Value = IsoValue(i, channel_num, (m_InitPara.dblInputspacing), (DWORD)(m_InitPara.dblISO_Fifth_band), &dblTemp);//+/- Fifth band Adj Total ISO
					
					
					excel[i].iso_Sixth_Value = IsoValue(i, channel_num, (m_InitPara.dblInputspacing), (DWORD)(m_InitPara.dblISO_Sixth_band), &dblTemp);//+/- Fifth band Adj Total ISO
					
					
				}
				else
				{
					
					
					double dblisotemp[6];
					
					excel[i].iso_First_Value = IsoValue(i, channel_num, (m_InitPara.dblInputspacing), (DWORD)(m_InitPara.dblISO_First_band), &dblTemp);//+/- First band Adj Total ISO
					
					
					excel[i].iso_Second_Value= IsoValue(i, channel_num, (m_InitPara.dblInputspacing)*2, (DWORD)(m_InitPara.dblISO_First_band), &dblTemp);//+/- First band Adj Total ISO
					
					if (excel[i].iso_First_Value<excel[i].iso_Second_Value) 
					{
                        excel[i].iso_Third_Value=excel[i].iso_First_Value;
					}
					else
					{
						excel[i].iso_Third_Value=excel[i].iso_Second_Value;
					}
					
					
					
					excel[i].iso_Fourth_Value = IsoValue(i, channel_num, (m_InitPara.dblInputspacing), (DWORD)(m_InitPara.dblISO_Second_band), &dblTemp);//+/- First band Adj Total ISO
					
					
					excel[i].iso_Fifth_Value= IsoValue(i, channel_num, (m_InitPara.dblInputspacing)*2, (DWORD)(m_InitPara.dblISO_Second_band), &dblTemp);//+/- First band Adj Total ISO
					
					if (excel[i].iso_Fourth_Value<excel[i].iso_Fifth_Value) 
					{
                        excel[i].iso_Sixth_Value=excel[i].iso_Fourth_Value;
					}
					else
					{
						excel[i].iso_Sixth_Value=excel[i].iso_Fifth_Value;
					}
				}
				//ISO _Offset
				excel[i].iso_Sixth_Value+=m_InitPara.dblISO_Offset;
				excel[i].iso_Fifth_Value+=m_InitPara.dblISO_Offset;
				excel[i].iso_Fourth_Value +=m_InitPara.dblISO_Offset;
				excel[i].iso_Third_Value+=m_InitPara.dblISO_Offset;
				excel[i].iso_Second_Value+=m_InitPara.dblISO_Offset;
				excel[i].iso_First_Value+=m_InitPara.dblISO_Offset;
				
				//CrossTalk
				IsoValue(i, channel_num, (m_InitPara.dblOutputspacing/2), (DWORD)(m_InitPara.dblCrossTalk_First_band), &excel[i].Total_iso_First_Value);//+/- First band Adj Total ISO
				
				IsoValue(i, channel_num, (m_InitPara.dblOutputspacing/2), (DWORD)(m_InitPara.dblCrossTalk_Second_band), &excel[i].Total_iso_Second_Value);//+/- Second band Adj Total ISO
				
				IsoValue(i, channel_num, (m_InitPara.dblOutputspacing/2), (DWORD)(m_InitPara.dblCrossTalk_Third_band), &excel[i].Total_iso_Third_Value);//+/- Third band Adj Total ISO
				
				IsoValue(i, channel_num, (m_InitPara.dblOutputspacing/2), (DWORD)(m_InitPara.dblCrossTalk_Fourth_band), &excel[i].Total_iso_Fourth_Value);//+/- Fourth band Adj Total ISO
				
				IsoValue(i, channel_num, (m_InitPara.dblOutputspacing/2), (DWORD)(m_InitPara.dblCrossTalk_Fifth_band), &excel[i].Total_iso_Fifth_Value);//+/- Fifth band Adj Total ISO
				
				IsoValue(i, channel_num, (m_InitPara.dblOutputspacing/2), (DWORD)(m_InitPara.dblCrossTalk_Sixth_band), &excel[i].Total_iso_Sixth_Value);//+/- Fifth band Adj Total ISO
				
				//MAX IL FOR PORT1
				if (PORT1 == channel_num%m_InitPara.dwTotalChannel)
				{
					if(excel[i].il_max > TotalTestData.dblMaxILPort[PORT1])
					{
						TotalTestData.dblMaxILPort[PORT1] = excel[i].il_max;
						TotalTestData.dwMaxILPortIndex[PORT1] = channel_num;
					}
					if(excel[i].il_max < TotalTestData.dblMinILPort[PORT1])
					{
						TotalTestData.dblMinILPort[PORT1] = excel[i].il_max;
						TotalTestData.dwMinILPortIndex[PORT1] = channel_num;
					}
					TotalTestData.dblSumILPort[PORT1] += excel[i].il_max;
				}
				//MAX IL FOR PORT2
				else if (PORT2 == channel_num%m_InitPara.dwTotalChannel)
				{
					if(excel[i].il_max > TotalTestData.dblMaxILPort[PORT2])
					{
						TotalTestData.dblMaxILPort[PORT2] = excel[i].il_max;
						TotalTestData.dwMaxILPortIndex[PORT2] = channel_num;
					}
					if(excel[i].il_max < TotalTestData.dblMinILPort[PORT2])
					{
						TotalTestData.dblMinILPort[PORT2] = excel[i].il_max;
						TotalTestData.dwMinILPortIndex[PORT2] = channel_num;
					}
					TotalTestData.dblSumILPort[PORT2] += excel[i].il_max;
				}
				//MAX IL FOR PORT3
				else if (PORT3 == channel_num%m_InitPara.dwTotalChannel)
				{
					if(excel[i].il_max > TotalTestData.dblMaxILPort[PORT3])
					{
						TotalTestData.dblMaxILPort[PORT3] = excel[i].il_max;
						TotalTestData.dwMaxILPortIndex[PORT3] = channel_num;
					}
					if(excel[i].il_max < TotalTestData.dblMinILPort[PORT3])
					{
						TotalTestData.dblMinILPort[PORT3] = excel[i].il_max;
						TotalTestData.dwMinILPortIndex[PORT3] = channel_num;
					}
					TotalTestData.dblSumILPort[PORT3] += excel[i].il_max;
				}
				//MAX IL FOR PORT4
				else if (PORT4 == channel_num%m_InitPara.dwTotalChannel)
				{
					if(excel[i].il_max > TotalTestData.dblMaxILPort[PORT4])
					{
						TotalTestData.dblMaxILPort[PORT4] = excel[i].il_max;
						TotalTestData.dwMaxILPortIndex[PORT4] = channel_num;
					}
					if (excel[i].il_max < TotalTestData.dblMinILPort[PORT4])
					{
						TotalTestData.dblMinILPort[PORT4] = excel[i].il_max;
						TotalTestData.dwMinILPortIndex[PORT4] = channel_num;
					}
					TotalTestData.dblSumILPort[PORT4] += excel[i].il_max;
				}
				
				
				// calculate Ripple
				//  ripple = MaxIL(+/-20GHz) - MinIL(+/-50GHz)
#if 0
				excel[i].ripple =excel[i].il_max - RippleValue(channel_num,i,0.4);  // +/- 50GHz ripple
#else
				//excel[i].ripple = RippleValue(channel_num,i,(DWORD)(m_InitPara.dblRipple_Offset));  // +/- 8GHz ripple
				excel[i].ripple =excel[i].il_max-excel[i].il_min;
#endif
				//MAX IL For All Port
				if (excel[i].ripple > TotalTestData.dblMaxRippleAllPort)
				{
					TotalTestData.dblMaxRippleAllPort	= excel[i].ripple;
					TotalTestData.dwMaxRippleAllPortIndex	= channel_num;
				}
				//MAX IL FOR PORT1
				if (PORT1 == channel_num%m_InitPara.dwTotalChannel&&
					excel[i].ripple > TotalTestData.dblMaxRipplePort[PORT1])
				{
					TotalTestData.dblMaxRipplePort[PORT1] = excel[i].ripple;
					TotalTestData.dwMaxRipplePortIndex[PORT1] = channel_num;
				}
				//MAX IL FOR PORT2
				else if (PORT2 == channel_num%m_InitPara.dwTotalChannel&&
					excel[i].ripple > TotalTestData.dblMaxRipplePort[PORT2])
				{
					TotalTestData.dblMaxRipplePort[PORT2] = excel[i].ripple;
					TotalTestData.dwMaxRipplePortIndex[PORT2] = channel_num;
				}
				//MAX IL FOR PORT3
				else if (PORT3 == channel_num%m_InitPara.dwTotalChannel&&
					excel[i].ripple > TotalTestData.dblMaxRipplePort[PORT3])
				{
					TotalTestData.dblMaxRipplePort[PORT3] = excel[i].ripple;
					TotalTestData.dwMaxRipplePortIndex[PORT3] = channel_num;
				}
				//MAX IL FOR PORT4
				else if (PORT4 == channel_num%m_InitPara.dwTotalChannel&&
					excel[i].ripple > TotalTestData.dblMaxRipplePort[PORT4])
				{
					TotalTestData.dblMaxRipplePort[PORT4] = excel[i].ripple;
					TotalTestData.dwMaxRipplePortIndex[PORT4] = channel_num;
				}
				
				//calculate BW(clear band width)
				// 0.5dB BW > +/-23GHz
#if 1
				excel[i].bw_05 = fabs(cw[0][channel_num].right_frequency - cw[0][channel_num].left_frequency); 
				excel[i].bw_05_half_left=fabs(cw[0][channel_num].left_frequency-itu[i].value);
				excel[i].bw_05_half_right=fabs(cw[0][channel_num].right_frequency-itu[i].value);
				if(fabs(cw[0][channel_num].right_frequency-itu[i].value)>fabs(cw[0][channel_num].left_frequency-itu[i].value))
				{
					excel[i].bw_05_half=fabs(cw[0][channel_num].left_frequency-itu[i].value);
				}
				else
				{
					excel[i].bw_05_half=fabs(cw[0][channel_num].right_frequency-itu[i].value);
				}
				//min passband
				if(TotalTestData.dblMinPassband[0] > excel[i].bw_05)
				{
					TotalTestData.dblMinPassband[0] = excel[i].bw_05;
					TotalTestData.dwMinPassbandIndex[0] = channel_num;
				}
				if(TotalTestData.dblMinPassband_half[0] > excel[i].bw_05_half)
				{
					TotalTestData.dblMinPassband_half[0] = excel[i].bw_05_half;
					TotalTestData.dwMinPassbandIndex_half[0] = channel_num;
				}
				// 1dB BW > +/-28GHz
				excel[i].bw_1  = fabs(cw[1][channel_num].right_frequency - cw[1][channel_num].left_frequency); 
				excel[i].bw_1_half_left=fabs(cw[1][channel_num].left_frequency-itu[i].value);
				excel[i].bw_1_half_right=fabs(cw[1][channel_num].right_frequency-itu[i].value);
				if(fabs(cw[1][channel_num].right_frequency-itu[i].value)>fabs(cw[1][channel_num].left_frequency-itu[i].value))
				{
					excel[i].bw_1_half=fabs(cw[1][channel_num].left_frequency-itu[i].value);
				}
				else
				{
					excel[i].bw_1_half=fabs(cw[1][channel_num].right_frequency-itu[i].value);
				}
				//min passband
				//				if(TotalTestData.dblMinPassband_half[1] > excel[i].bw_1_half)
				//				{
				//					TotalTestData.dblMinPassband_half[1] = excel[i].bw_1_half;
				//					TotalTestData.dwMinPassbandIndex_half[1] = channel_num;
				//				}
				//					if(TotalTestData.dblMinPassband[1] > excel[i].bw_1)
				//				{
				//					TotalTestData.dblMinPassband[1] = excel[i].bw_1;
				//					TotalTestData.dwMinPassbandIndex[1] = channel_num;
				//				}
				// 3dB BW > +/-50GHz
				excel[i].bw_3  = fabs(cw[2][channel_num].right_frequency - cw[2][channel_num].left_frequency); 
				excel[i].bw_3_half_left=fabs(cw[2][channel_num].left_frequency-itu[i].value);
				excel[i].bw_3_half_right=fabs(cw[2][channel_num].right_frequency-itu[i].value);
				if(fabs(cw[2][channel_num].right_frequency-itu[i].value)>fabs(cw[2][channel_num].left_frequency-itu[i].value))
				{
					excel[i].bw_3_half=fabs(cw[2][channel_num].left_frequency-itu[i].value);
				}
				else
				{
					excel[i].bw_3_half=fabs(cw[2][channel_num].right_frequency-itu[i].value);
				}
				//min passband
				//				if(TotalTestData.dblMinPassband[2] > excel[i].bw_3)
				//				{
				//					TotalTestData.dblMinPassband[2] = excel[i].bw_3;
				//					TotalTestData.dwMinPassbandIndex[2] = channel_num;
				//				}
				//					if(TotalTestData.dblMinPassband_half[2] > excel[i].bw_3_half)
				//				{
				//					TotalTestData.dblMinPassband_half[2] = excel[i].bw_3_half;
				//					TotalTestData.dwMinPassbandIndex_half[2] = channel_num;
				//				}
				excel[i].bw_10  = fabs(cw[3][channel_num].right_frequency - cw[3][channel_num].left_frequency); 
				excel[i].bw_10_half_left=fabs(cw[3][channel_num].left_frequency-itu[i].value);
				excel[i].bw_10_half_right=fabs(cw[3][channel_num].right_frequency-itu[i].value);
				if (m_InitPara.dblFourthPassband<10) 
				{
					if(fabs(cw[3][channel_num].right_frequency-itu[i].value)>fabs(cw[3][channel_num].left_frequency-itu[i].value))
					{
						excel[i].bw_10_half=fabs(cw[3][channel_num].left_frequency-itu[i].value);
					}
					else
					{
						excel[i].bw_10_half=fabs(cw[3][channel_num].right_frequency-itu[i].value);
					}
				}
				else
				{
					if(fabs(cw[3][channel_num].right_frequency-itu[i].value)>fabs(cw[3][channel_num].left_frequency-itu[i].value))
					{
						excel[i].bw_10_half=fabs(cw[3][channel_num].right_frequency-itu[i].value);
					}
					else
					{
						excel[i].bw_10_half=fabs(cw[3][channel_num].left_frequency-itu[i].value);
					}
				}
				
				//min passband
				//				if(TotalTestData.dblMinPassband_half[3] <excel[i].bw_10_half)
				//				{
				//					TotalTestData.dblMinPassband_half[3] = excel[i].bw_10_half;
				//					TotalTestData.dwMinPassbandIndex_half[3] = channel_num;
				//				}
				//					if(TotalTestData.dblMinPassband[3] < excel[i].bw_10)
				//				{
				//					TotalTestData.dblMinPassband[3] = excel[i].bw_10;
				//					TotalTestData.dwMinPassbandIndex[3] = channel_num;
				//				}
				excel[i].bw_1705  = fabs(cw[4][channel_num].right_frequency - cw[4][channel_num].left_frequency); 
				excel[i].bw_1705_half_left=fabs(cw[4][channel_num].left_frequency-itu[i].value);
				excel[i].bw_1705_half_right=fabs(cw[4][channel_num].right_frequency-itu[i].value);
				if(fabs(cw[4][channel_num].right_frequency-itu[i].value)>fabs(cw[4][channel_num].left_frequency-itu[i].value))
				{
					excel[i].bw_1705_half=fabs(cw[4][channel_num].right_frequency-itu[i].value);
				}
				else
				{
					excel[i].bw_1705_half=fabs(cw[4][channel_num].left_frequency-itu[i].value);
				}
				//min passband
				//				if(TotalTestData.dblMinPassband_half[4] < excel[i].bw_1705_half)
				//				{
				//					TotalTestData.dblMinPassband_half[4] = excel[i].bw_1705_half;
				//					TotalTestData.dwMinPassbandIndex_half[4] = channel_num;
				//				}
				//					if(TotalTestData.dblMinPassband[4] < excel[i].bw_1705)
				//				{
				//					TotalTestData.dblMinPassband[4] = excel[i].bw_1705;
				//					TotalTestData.dwMinPassbandIndex[4] = channel_num;
				//				}
				//				
				excel[i].bw_20  = fabs(cw[5][channel_num].right_frequency- cw[5][channel_num].left_frequency); 
				excel[i].bw_20_half_left=fabs(cw[5][channel_num].left_frequency-itu[i].value);
				excel[i].bw_20_half_right=fabs(cw[5][channel_num].right_frequency-itu[i].value);
				if(fabs(cw[5][channel_num].right_frequency -itu[i].value)>fabs(cw[5][channel_num].left_frequency-itu[i].value))
				{
					excel[i].bw_20_half=fabs(cw[5][channel_num].right_frequency-itu[i].value);
				}
				else
				{
					excel[i].bw_20_half=fabs(cw[5][channel_num].left_frequency-itu[i].value);
				}
				//min passband
				//				if(TotalTestData.dblMinPassband_half[5] < excel[i].bw_20_half)
				//				{
				//					TotalTestData.dblMinPassband_half[5] = excel[i].bw_20_half;
				//					TotalTestData.dwMinPassbandIndex_half[5] = channel_num;
				//				}
				//					if(TotalTestData.dblMinPassband[5] < excel[i].bw_20)
				//				{
				//					TotalTestData.dblMinPassband[5] = excel[i].bw_20;
				//					TotalTestData.dwMinPassbandIndex[5] = channel_num;
				//				}
				excel[i].bw_25  = fabs(cw[6][channel_num].right_frequency - cw[6][channel_num].left_frequency); 
				excel[i].bw_25_half_left=fabs(cw[6][channel_num].left_frequency-itu[i].value);
				excel[i].bw_25_half_right=fabs(cw[6][channel_num].right_frequency-itu[i].value);
				if(fabs(cw[6][channel_num].right_frequency-itu[i].value)>fabs(cw[6][channel_num].left_frequency-itu[i].value))
				{
					excel[i].bw_25_half=fabs(cw[6][channel_num].right_frequency-itu[i].value);
				}
				else
				{
					excel[i].bw_25_half=fabs(cw[6][channel_num].left_frequency-itu[i].value);
				}
				//min passband
				//				if(TotalTestData.dblMinPassband_half[6] <excel[i].bw_25_half)
				//				{
				//					TotalTestData.dblMinPassband_half[6] = excel[i].bw_25_half;
				//					TotalTestData.dwMinPassbandIndex_half[6] = channel_num;
				//				}
				//				if(TotalTestData.dblMinPassband[6] < excel[i].bw_25)
				//				{
				//					TotalTestData.dblMinPassband[6] = excel[i].bw_25;
				//					TotalTestData.dwMinPassbandIndex[6] = channel_num;
				//				}
				//calculate stopBand 
				//excel[i].stopBand	= IsoValue(i, channel_num, (m_InitPara.dblInputspacing), 4, &dblTemp);
				excel[i].stopBand  = fabs(cwstop[0][channel_num].right_frequency - cwstop[0][channel_num].left_frequency); 
				
#else
				// 2* half min bandwidth
				// 3dB through band
				excel[i].bw_05  = fabs(cw[1][channel_num].right_frequency - cw[1][channel_num].left_frequency)*DATA_FACTOR; 
				
				// 3dB BW > +/-28GHz clear band
				excel[i].bw_1  = min(fabs(cw[1][channel_num].right_frequency *DATA_FACTOR-itu[i].value),fabs(itu[i].value - DATA_FACTOR*cw[1][channel_num].left_frequency))*2; 
				
				// 10dB BW > +/-50GHz
				excel[i].bw_3  = min(fabs(cw[2][channel_num].right_frequency *DATA_FACTOR-itu[i].value),fabs(itu[i].value -  DATA_FACTOR*cw[2][channel_num].left_frequency))*2; 
				
#endif
				
				//calculate PDL here
				if(file_output->point_head->m_bDoPDL)
				{
					// +/-25GHz PDL,Criteria is < 0.5dB
					//					excel[i].pdl_10 = PDLValue(channel_num,i, 0.2); 
					excel[i].pdl_5  = PDLValue(channel_num,i, m_InitPara.dblPDL_Offset);//+/-8GHz PDL
					if (excel[i].pdl_5 > TotalTestData.dblMaxPDLAllPort)
					{
						TotalTestData.dblMaxPDLAllPort	= excel[i].pdl_5;
						TotalTestData.dwMaxPDLAllPortIndex	= channel_num;
					}
					//MAX IL FOR PORT1
					if (PORT1 == channel_num%m_InitPara.dwTotalChannel&&
						excel[i].pdl_5 > TotalTestData.dblMaxPDLPort[PORT1])
					{
						TotalTestData.dblMaxPDLPort[PORT1] = excel[i].pdl_5;
						TotalTestData.dwMaxPDLPortIndex[PORT1] = channel_num;
					}
					//MAX IL FOR PORT2
					else if (PORT2 == channel_num%m_InitPara.dwTotalChannel&&
						excel[i].pdl_5 > TotalTestData.dblMaxPDLPort[PORT2])
					{
						TotalTestData.dblMaxPDLPort[PORT2] = excel[i].pdl_5;
						TotalTestData.dwMaxPDLPortIndex[PORT2] = channel_num;
					}
					//MAX IL FOR PORT3
					else if (PORT3 == channel_num%m_InitPara.dwTotalChannel&&
						excel[i].pdl_5 > TotalTestData.dblMaxPDLPort[PORT3])
					{
						TotalTestData.dblMaxPDLPort[PORT3] = excel[i].pdl_5;
						TotalTestData.dwMaxPDLPortIndex[PORT3] = channel_num;
					}
					//MAX IL FOR PORT4
					else if (PORT4 == channel_num%m_InitPara.dwTotalChannel&&
						excel[i].pdl_5 > TotalTestData.dblMaxPDLPort[PORT4])
					{
						TotalTestData.dblMaxPDLPort[PORT4] = excel[i].pdl_5;
						TotalTestData.dwMaxPDLPortIndex[PORT4] = channel_num;
					}
				}
				// note: this isolation is the absoluted isolation
			}
		}
		// the channel is invalid channel
		else
		{
			excel[i].itu         = NULL;
			excel[i].wl          = NULL;
			excel[i].wl_accuracy = NULL;
			excel[i].il_avg      = NULL;
			excel[i].il_max      = NULL;
			excel[i].ripple      = NULL;
			excel[i].bw_05       = NULL;
			excel[i].bw_1        = NULL;
			excel[i].bw_3        = NULL;
			excel[i].pdl_5       = NULL;
			excel[i].pdl_10      = NULL;
			excel[i].iso_adj     = NULL;
			excel[i].iso_non_adj = NULL;
			//	strMsg.Format("通道%d波长错误!", i+1);
			//	MessageBox(strMsg, "错误!", MB_ICONERROR|MB_OK);
			//	return TRUE;
		}
	}//END FOR
	
	//calculate WDL here
	for (DWORD loop = 0; loop < dwCurveCount; loop++)
	{
		TotalTestData.dblWDLPort[loop] = TotalTestData.dblMaxILPort[loop] - TotalTestData.dblMinILPort[loop];
	}
	//calculate Uniformity here
	TotalTestData.dblUniformityAllPort = OnGainUniformity();
	return TRUE;
}
void CDataHandleDlg::MaxMinIlValue(int excel_num,int channel_num, double *dblmax_il, double *dblmin_il)
{
	//local data
	DWORD *pdwChannelILArray;
	DWORD itu_il_index1;
	DWORD itu_il_index2;
	DWORD loop;
	
	DWORD max_il = 0;
	DWORD min_il = 100000;
	DWORD dwtemp,dwCurveIndex,dwtempmin;
	DWORD	m_dwSampleCount;
	
	
#if 0
	DWORD offset = 12.5   //Find IL +-8GHz;
#else // IL's range is  +-8GHz space
		double offset = m_InitPara.dblIL_Offset; // we must find the +/-8GHz max IL here ?????
#endif
	
	// get the current curve index
	dwCurveIndex		=	il[channel_num].m_dwPortIndex;
	pdwChannelILArray	=	file_output->info_channel.point[dwCurveIndex];
	m_dwSampleCount = file_output->point_head->m_8164ScanParam.m_dwSampleCount;
	double*	pdblWavelengthArray;
	if (m_bP1P2)
	{
		if (channel_num%2==0)
		{
			pdblWavelengthArray = file_output->point_Fre;
		}
		else
		{
			pdblWavelengthArray = file_output->point_Fre2;
		}
	}
	else
	{
		pdblWavelengthArray = file_output->point_Fre;
	}
	//	double*	pdblWavelengthArray	= file_output->point_Fre;
	// left index wavelength
	itu_il_index1 = IL_ITU((itu[excel_num].value - offset),channel_num)-1;
	// right index wavelength
	itu_il_index2 = IL_ITU((itu[excel_num].value + offset),channel_num);
	
	// Compare and exchange the left and right index wavelength
	// It is uselessful here
	if(itu_il_index1 > itu_il_index2)
	{
		loop = itu_il_index1;
		itu_il_index1 = itu_il_index2;
		itu_il_index2 = loop;
	}
	
	// find the max value from the left index to the rigth index
	for(loop = itu_il_index1; loop <= itu_il_index2; loop++)
	{
		dwtemp = *(pdwChannelILArray + loop);
		dwtempmin= *(pdwChannelILArray +m_dwSampleCount+ loop);
		
		if (max_il < dwtemp)
		{
			max_il = dwtemp;
		}
		if (min_il > dwtempmin)
		{
			min_il = dwtempmin;
		}
	}
	
	*dblmax_il = max_il/1000.0;
	
	*dblmin_il = min_il/1000.0;
}
double CDataHandleDlg::IsoValue(int excel_num, int channel_num, double iso_offset, double offset, double *dblAdjTotalISO,int nmodel)
{
	//local data
	DWORD *pdwChannelILArray;
	DWORD itu_il_index1;
	DWORD itu_il_index2;
	DWORD loop;
	DWORD min_il = 100000;
	
	DWORD dwtemp,dwCurveIndex;
	double left_il;
	double right_il;
	
	
	// use #define offset_MaxIL,here.
	DWORD dwCurveCount      = file_output->info_channel.index;
	DWORD m_dwSampleCount = file_output->point_head->m_8164ScanParam.m_dwSampleCount;
	
	// get the current curve index
	dwCurveIndex = il[channel_num].m_dwPortIndex;
	
	// get the MAX_IL value
	pdwChannelILArray = file_output->info_channel.point[dwCurveIndex];
	
    // Left index
	itu_il_index1 = IL_ITU((itu[excel_num].value - iso_offset - offset),channel_num) - 1;
	// Right index
	itu_il_index2 = IL_ITU((itu[excel_num].value - iso_offset + offset),channel_num);
	
	//compare 
	if(itu_il_index1 > itu_il_index2)
	{
		loop = itu_il_index1;
		itu_il_index1 = itu_il_index2;
		itu_il_index2 = loop;
	}
	
	for(loop = itu_il_index1; loop <= itu_il_index2; loop++)
	{
		dwtemp = *(pdwChannelILArray+m_dwSampleCount  + loop);
		
		if (min_il > dwtemp)
		{
			min_il = dwtemp;
		}
	}
	left_il  = min_il/DATA_FACTOR;
	
	min_il = 100000;
	// Left index
	itu_il_index1 = IL_ITU((itu[excel_num].value + iso_offset - offset),channel_num)- 1;
	// Right index
	itu_il_index2 = IL_ITU((itu[excel_num].value + iso_offset + offset),channel_num) ;
	
	//compare 
	if(itu_il_index1 > itu_il_index2)
	{
		loop = itu_il_index1;
		itu_il_index1 = itu_il_index2;
		itu_il_index2 = loop;
	}
	
	for(loop = itu_il_index1; loop <= itu_il_index2; loop++)
	{
		dwtemp = *(pdwChannelILArray +m_dwSampleCount+ loop);
		
		if (min_il > dwtemp)
		{
			min_il = dwtemp;
		}
	}
	right_il = min_il/DATA_FACTOR;
	
	*dblAdjTotalISO = -10*log10(pow(10, (left_il-excel[excel_num].il_max)/-10) + pow(10, (right_il-excel[excel_num].il_max)/-10));
	
	
	if (left_il < right_il)
	{
		left_il = left_il - excel[excel_num].il_max; 
		return left_il;
	}
	else
	{
		right_il = right_il - excel[excel_num].il_max; 
		return right_il;
	}
	
	
}
DWORD CDataHandleDlg::IL_ITU(double itu_f, int channel_num)
{
	
	double	*dblWavelengthArray;
	DWORD	m_dwSampleCount;
	DWORD	index = -1;
	
	//	DWORD   dwtemp;
	//	DWORD   temp;
	
	double	dblItu_wl = itu_f;
	
	//dblWavelengthArray = file_output->point_Fre;	
	if (m_bP1P2)
	{
		if (channel_num%2==0)
		{
			dblWavelengthArray = file_output->point_Fre;
		}
		else
		{
			dblWavelengthArray = file_output->point_Fre2;
		}
	}
	else
	{
		dblWavelengthArray = file_output->point_Fre;
	}
	m_dwSampleCount = file_output->point_head->m_8164ScanParam.m_dwSampleCount;
	
	// Is the start data out of range
	if(dblItu_wl > dblWavelengthArray[0])
	{
		return 0;
	}
	
	// Is the stop data out of range
	if(dblItu_wl < dblWavelengthArray[m_dwSampleCount-1])
	{
		return 0;
	}
	
	// the start data index
	for (DWORD loop = 0; loop < m_dwSampleCount;loop++)
	{
		if(dblWavelengthArray[loop] <= dblItu_wl)
		{
			index = loop;
			break;
		}
	}
	
	// 2005-08-22 add by yangjie
	if(index == -1)
	{
		// the last point is the target value
		index = m_dwSampleCount-1;
	}
	
	return index;
}

double CDataHandleDlg::RippleValue(int channel_num,int excel_num,double offset)
{
	DWORD	right_index_wl = -1;
	DWORD	left_index_wl  = -1;
	
	DWORD   dwCurveIndex;
	double   temp, dbltemp;
	
	double	dblRipple		= -1;
	double	min				= 1e6;
	double	max				= -1;
	double   value_wl		= -1;
	
	//	double   offset_pdl	   = offset;
	
	
	DWORD	*pdwChannelILArray;
	double	*dblWavelengthArray;
	
	DWORD dwCurveCount      = file_output->info_channel.index;	
	//	dblWavelengthArray = file_output->point_Fre;
	if (m_bP1P2)
	{
		if (channel_num%2==0)
		{
			dblWavelengthArray = file_output->point_Fre;
		}
		else
		{
			dblWavelengthArray = file_output->point_Fre2;
		}
	}
	else
	{
		dblWavelengthArray = file_output->point_Fre;
	}
	DWORD	m_dwSampleCount;
	m_dwSampleCount = file_output->point_head->m_8164ScanParam.m_dwSampleCount;
	
	// get the current curve index
	dwCurveIndex = il[channel_num].m_dwPortIndex;
	
	pdwChannelILArray = file_output->info_channel.point[dwCurveIndex];
	
	//find out the right and left limited index from WL_Array 
	for (DWORD loop =0; loop<m_dwSampleCount;loop++)
	{
		dbltemp = *(dblWavelengthArray + loop);
		value_wl = dbltemp;
		
		double temp_itu_wl =itu[channel_num].value + offset;
		
		if ((temp_itu_wl >= value_wl) && (left_index_wl == -1))
		{
			left_index_wl = loop;					
		}
		
		temp_itu_wl = itu[channel_num].value - offset;
		if ((temp_itu_wl >= value_wl) && (right_index_wl == -1))
		{
			right_index_wl = loop;					
		}
		
		if ((right_index_wl != -1) && (left_index_wl != -1))
		{
			value_wl = -1;
			break;
		}
	} //END FOR
	
	if(right_index_wl > left_index_wl)
	{
		dbltemp = right_index_wl;
		right_index_wl = left_index_wl;
		left_index_wl =(DWORD)dbltemp;
	}
	//
	// calculate WDL here
	DWORD loop = 0;
	for (loop = right_index_wl; loop <= left_index_wl; loop++)
	{				
		
		dbltemp = *(pdwChannelILArray+ 2*m_dwSampleCount + loop);
		temp = dbltemp /1000.0;
		if (max < temp)
		{
			max =temp;
		}
		if (min >temp)
		{
			min = temp;
		}
	}
	
	// WDL
#if 1  
	dblRipple = max - min;
#else //ripple = MaxIL(+/-20GHz) - MinIL(+/- 50GHz)
	
	// 2005-12-12 modified by yangjie
	// we only used the min Il here
	//	dblRipple =  min;
	
#endif
	return dblRipple;
}
double CDataHandleDlg::PDLValue(int channel_num,int excel_num, double offset)
{
	double   pdl            = -1;
	
	double   offset_pdl	   = offset;
	double   value_wl = -1;
	double   dbltemp,temp;
	DWORD   dwCurveIndex;
	
	DWORD	right_index_wl = -1;
	DWORD	left_index_wl  = -1;
	
	DWORD	m_dwSampleCount;
	DWORD	*pdwChannelILArray;
	double	*dblWavelengthArray;
	DWORD dwCurveCount      = file_output->info_channel.index;	
	
	//dblWavelengthArray = file_output->point_Fre;	
	if (m_bP1P2)
	{
		if (channel_num%2==0)
		{
			dblWavelengthArray = file_output->point_Fre;
		}
		else
		{
			dblWavelengthArray = file_output->point_Fre2;
		}
	}
	else
	{
		dblWavelengthArray = file_output->point_Fre;
	}
	m_dwSampleCount = file_output->point_head->m_8164ScanParam.m_dwSampleCount;
	
	// get the current curve index
	dwCurveIndex = il[channel_num].m_dwPortIndex;
	
	pdwChannelILArray = file_output->info_channel.point[dwCurveIndex];
	
	
	//find out the right and left limited index from WL_Array 
	double temp_itu_wl = 0.0;
	DWORD loop = 0;
	for (loop =0; loop<m_dwSampleCount;loop++)
	{
		dbltemp = *(dblWavelengthArray + loop);
		temp = dbltemp;
		
		temp_itu_wl = itu[channel_num].value + offset_pdl;
		if ((temp_itu_wl >= temp) && (left_index_wl == -1))
		{
			left_index_wl = loop;					
		}
		//here have a bug
		//	temp_itu_wl = excel[loop].itu -  offset_pdl;
		temp_itu_wl = itu[channel_num].value - offset_pdl;
		if ((temp_itu_wl >= temp) && (right_index_wl == -1))
		{
			right_index_wl = loop;					
		}
		
		if ((right_index_wl != -1) && (left_index_wl != -1))
		{
			value_wl = -1;
			break;
		}
	} //END FOR
	
	
	//compare 
	if(left_index_wl > right_index_wl)
	{
		loop = left_index_wl;
		left_index_wl = right_index_wl;
		right_index_wl = loop;
	}
	
	//find out the max pdl
	for (loop = left_index_wl; loop <= right_index_wl; loop++)
	{
		dbltemp= *(pdwChannelILArray + 3*m_dwSampleCount+ loop);
		temp = dbltemp /1000.0 ;
		if (value_wl<temp)
		{
			value_wl = temp;
		}
	}
	pdl = value_wl;
	
	return pdl;
}
double CDataHandleDlg::OnGainUniformity()
{
	double dblLeftValue = 0.0, dblRightValue = 100.0;
	double dblGainValue = 0.0;
	for (DWORD loop = 0; loop < (DWORD)m_nTotalChanel; loop++)
	{
		if (dblLeftValue < TotalTestData.dblSumILPort[loop]/( m_nTotalChanel/m_InitPara.dwTotalChannel))
		{
			dblLeftValue = TotalTestData.dblSumILPort[loop]/( m_nTotalChanel/m_InitPara.dwTotalChannel);
		}
		if (dblRightValue > TotalTestData.dblSumILPort[loop]/( m_nTotalChanel/m_InitPara.dwTotalChannel))
		{
			dblRightValue = TotalTestData.dblSumILPort[loop]/( m_nTotalChanel/m_InitPara.dwTotalChannel);
		}
	}
	dblGainValue = fabs(dblLeftValue - dblRightValue);
	return dblGainValue;
}
BOOL CDataHandleDlg::ExcelValueFor200G()
{
	//local data
	DWORD	  channel_num;
	BOOL  bConcave;
	CString	strMsg;
	DWORD	dwCurveIndex;
	DWORD	dwCurveCount      = file_output->info_channel.index;	
	
	DWORD i;
	
	for (i=0 ;i < (DWORD)m_nTotalChanel; i++)
	{
		excel[i].itu = itu[i].value_wl;
		
		channel_num = itu[i].channel_num;
		
		// this channel is active channel 
		if (channel_num != -1) 
		{
			// get the port index here
			dwCurveIndex = il[i].m_dwPortIndex;
			
			// use the curve property
			bConcave = il[i].m_bConcave;
			
			if(!bConcave) // block band
			{
				// 0.5dB block bandwitdh
				excel[i].bw_05  = fabs(cw[1][channel_num].right_frequency - cw[1][channel_num].left_frequency)*DATA_FACTOR; 
				
				// 3dB clear block
				excel[i].bw_1  = min(fabs(cw[1][channel_num].right_frequency *DATA_FACTOR-itu[i].value),fabs(itu[i].value - DATA_FACTOR*cw[1][channel_num].left_frequency))*2; 
				
				// Max attenuation
				excel[i].iso_adj = MinIlValue(i,channel_num);
				if(excel[i].iso_adj > 60)
				{
					excel[i].iso_adj = 60;
					
				}
				
			}
			else // pass band
			{
				//calculate the Wavelength
				excel[i].wl = cw[0][channel_num].cw;
				
				// set the port index 
				//				excel[i].m_dwPortIndex = dwCurveIndex;
				
				//calculate WL Accuracy: shift
				excel[i].wl_accuracy = excel[i].wl - itu[i].value;
				
				//calculate MAX_IL
				MaxMinIlValue(i,channel_num, &excel[i].il_max, &excel[i].il_min);
				//MAX IL For All Port
				if (excel[i].il_max > TotalTestData.dblMaxILAllPort)
				{
					TotalTestData.dblMaxILAllPort		= excel[i].il_max;
					TotalTestData.dwMaxILAllPortIndex	= channel_num;
				}
				
				if (excel[i].il_min < TotalTestData.dblMinILAllPort)
				{
					TotalTestData.dblMinILAllPort		= excel[i].il_min;
					TotalTestData.dwMinILAllPortIndex	= channel_num;
				}
				
				double dblTemp = 0.0;
				//calculate Adj ISO&Non_Adj ISO
				excel[i].iso_adj	= IsoValue(i, channel_num, (DWORD)(m_InitPara.dblOutputspacing/2), (DWORD)(m_InitPara.dblAdj_ISO_Offset), &dblTemp);//+/-InputSpacingGHz ISO --- Adj
				if (TotalTestData.dblMinAdjAllPort > excel[i].iso_adj)
				{
					TotalTestData.dblMinAdjAllPort = excel[i].iso_adj;
					TotalTestData.dwMinAdjAllPortIndex = channel_num;
				}
				
				//if (m_bIs50_200G)
				{
					excel[i].iso_non_adj = IsoValue(i, channel_num, (DWORD)(2*m_InitPara.dblInputspacing), (DWORD)(m_InitPara.dblNon_Adj_ISOOffset), &dblTemp);//+/-2*InputSpacingGHz ISO --- Non_Adj
					if (TotalTestData.dblMinNonAdjAllPort > excel[i].iso_non_adj)
					{
						TotalTestData.dblMinNonAdjAllPort = excel[i].iso_non_adj;
						TotalTestData.dwMinNonAdjAllPortIndex = channel_num;
					}
				}
				
				//calculate stopBand +/-4GHz
				excel[i].stopBand	= IsoValue(i, channel_num, (DWORD)(m_InitPara.dblOutputspacing/2), 4, &dblTemp);
				if (TotalTestData.dblMinstopBandAllPort > excel[i].stopBand)
				{
					TotalTestData.dblMinstopBandAllPort = excel[i].stopBand;
					TotalTestData.dwMinstopBandAllPortIndex = channel_num;
				}
				
				//Adj Total ISO
				excel[i].iso_First_Value = IsoValue(i, channel_num, (DWORD)(m_InitPara.dblOutputspacing/2), (DWORD)(m_InitPara.dblISO_First_band), &excel[i].Total_iso_First_Value);//+/- First band Adj Total ISO
				if (TotalTestData.dblMinNonAdjAllPort > excel[i].iso_non_adj)
				{
					TotalTestData.dblMinNonAdjAllPort = excel[i].iso_non_adj;
					TotalTestData.dwMinNonAdjAllPortIndex = channel_num;
				}
				
				excel[i].iso_Second_Value = IsoValue(i, channel_num, (DWORD)(m_InitPara.dblOutputspacing/2), (DWORD)(m_InitPara.dblISO_Second_band), &excel[i].Total_iso_Second_Value);//+/- Second band Adj Total ISO
				if (TotalTestData.dblMinNonAdjAllPort > excel[i].iso_non_adj)
				{
					TotalTestData.dblMinNonAdjAllPort = excel[i].iso_non_adj;
					TotalTestData.dwMinNonAdjAllPortIndex = channel_num;
				}
				
				excel[i].iso_Third_Value = IsoValue(i, channel_num, (DWORD)(m_InitPara.dblOutputspacing/2), (DWORD)(m_InitPara.dblISO_Third_band), &excel[i].Total_iso_Third_Value);//+/- Third band Adj Total ISO
				if (TotalTestData.dblMinNonAdjAllPort > excel[i].iso_non_adj)
				{
					TotalTestData.dblMinNonAdjAllPort = excel[i].iso_non_adj;
					TotalTestData.dwMinNonAdjAllPortIndex = channel_num;
				}
				
				//MAX IL FOR PORT1
				if (PORT1 == channel_num%m_nTotalChanel)
				{
					if(excel[i].il_max > TotalTestData.dblMaxILPort[PORT1])
					{
						TotalTestData.dblMaxILPort[PORT1] = excel[i].il_max;
						TotalTestData.dwMaxILPortIndex[PORT1] = channel_num;
					}
					if(excel[i].il_max < TotalTestData.dblMinILPort[PORT1])
					{
						TotalTestData.dblMinILPort[PORT1] = excel[i].il_max;
						TotalTestData.dwMinILPortIndex[PORT1] = channel_num;
					}
					TotalTestData.dblSumILPort[PORT1] += excel[i].il_max;
				}
				//MAX IL FOR PORT2
				else if (PORT2 == channel_num%m_nTotalChanel)
				{
					if(excel[i].il_max > TotalTestData.dblMaxILPort[PORT2])
					{
						TotalTestData.dblMaxILPort[PORT2] = excel[i].il_max;
						TotalTestData.dwMaxILPortIndex[PORT2] = channel_num;
					}
					if(excel[i].il_max < TotalTestData.dblMinILPort[PORT2])
					{
						TotalTestData.dblMinILPort[PORT2] = excel[i].il_max;
						TotalTestData.dwMinILPortIndex[PORT2] = channel_num;
					}
					TotalTestData.dblSumILPort[PORT2] += excel[i].il_max;
				}
				//MAX IL FOR PORT3
				else if (PORT3 == channel_num%m_nTotalChanel)
				{
					if(excel[i].il_max > TotalTestData.dblMaxILPort[PORT3])
					{
						TotalTestData.dblMaxILPort[PORT3] = excel[i].il_max;
						TotalTestData.dwMaxILPortIndex[PORT3] = channel_num;
					}
					if(excel[i].il_max < TotalTestData.dblMinILPort[PORT3])
					{
						TotalTestData.dblMinILPort[PORT3] = excel[i].il_max;
						TotalTestData.dwMinILPortIndex[PORT3] = channel_num;
					}
					TotalTestData.dblSumILPort[PORT3] += excel[i].il_max;
				}
				//MAX IL FOR PORT4
				else if (PORT4 == channel_num%m_nTotalChanel)
				{
					if(excel[i].il_max > TotalTestData.dblMaxILPort[PORT4])
					{
						TotalTestData.dblMaxILPort[PORT4] = excel[i].il_max;
						TotalTestData.dwMaxILPortIndex[PORT4] = channel_num;
					}
					if (excel[i].il_max < TotalTestData.dblMinILPort[PORT4])
					{
						TotalTestData.dblMinILPort[PORT4] = excel[i].il_max;
						TotalTestData.dwMinILPortIndex[PORT4] = channel_num;
					}
					TotalTestData.dblSumILPort[PORT4] += excel[i].il_max;
				}
				// calculate Ripple
				//  ripple = MaxIL(+/-20GHz) - MinIL(+/-50GHz)
#if 0
				excel[i].ripple =excel[i].il_max - RippleValue(channel_num,i,0.4);  // +/- 50GHz ripple
#else
				excel[i].ripple = RippleValue(channel_num,i,(DWORD)(m_InitPara.dblRipple_Offset));  // +/- 8GHz ripple
#endif
				//MAX IL For All Port
				if (excel[i].ripple > TotalTestData.dblMaxRippleAllPort)
				{
					TotalTestData.dblMaxRippleAllPort	= excel[i].ripple;
					TotalTestData.dwMaxRippleAllPortIndex	= channel_num;
				}
				//MAX IL FOR PORT1
				if (PORT1 == channel_num%m_nTotalChanel&&
					excel[i].ripple > TotalTestData.dblMaxRipplePort[PORT1])
				{
					TotalTestData.dblMaxRipplePort[PORT1] = excel[i].ripple;
					TotalTestData.dwMaxRipplePortIndex[PORT1] = channel_num;
				}
				//MAX IL FOR PORT2
				else if (PORT2 == channel_num%m_nTotalChanel&&
					excel[i].ripple > TotalTestData.dblMaxRipplePort[PORT2])
				{
					TotalTestData.dblMaxRipplePort[PORT2] = excel[i].ripple;
					TotalTestData.dwMaxRipplePortIndex[PORT2] = channel_num;
				}
				//MAX IL FOR PORT3
				else if (PORT3 == channel_num%m_InitPara.dwTotalChannel&&
					excel[i].ripple > TotalTestData.dblMaxRipplePort[PORT3])
				{
					TotalTestData.dblMaxRipplePort[PORT3] = excel[i].ripple;
					TotalTestData.dwMaxRipplePortIndex[PORT3] = channel_num;
				}
				//MAX IL FOR PORT4
				else if (PORT4 == channel_num%m_nTotalChanel&&
					excel[i].ripple > TotalTestData.dblMaxRipplePort[PORT4])
				{
					TotalTestData.dblMaxRipplePort[PORT4] = excel[i].ripple;
					TotalTestData.dwMaxRipplePortIndex[PORT4] = channel_num;
				}
				
				//calculate BW(clear band width)
				// 0.5dB BW > +/-23GHz
#if 1
				excel[i].bw_05 = fabs(cw[0][channel_num].right_frequency - cw[0][channel_num].left_frequency); 
				
				//min passband
				if(TotalTestData.dblMinPassband[0] > excel[i].bw_05)
				{
					TotalTestData.dblMinPassband[0] = excel[i].bw_05;
					TotalTestData.dwMinPassbandIndex[0] = channel_num;
				}
				
				// 1dB BW > +/-28GHz
				excel[i].bw_1  = fabs(cw[1][channel_num].right_frequency - cw[1][channel_num].left_frequency); 
				
				//min passband
				if(TotalTestData.dblMinPassband[1] > excel[i].bw_1)
				{
					TotalTestData.dblMinPassband[1] = excel[i].bw_1;
					TotalTestData.dwMinPassbandIndex[1] = channel_num;
				}
				// 3dB BW > +/-50GHz
				excel[i].bw_3  = fabs(cw[2][channel_num].right_frequency - cw[2][channel_num].left_frequency); 
				
				//min passband
				if(TotalTestData.dblMinPassband[2] > excel[i].bw_3)
				{
					TotalTestData.dblMinPassband[2] = excel[i].bw_3;
					TotalTestData.dwMinPassbandIndex[2] = channel_num;
				}
#else
				// 2* half min bandwidth
				// 3dB through band
				excel[i].bw_05  = fabs(cw[1][channel_num].right_frequency - cw[1][channel_num].left_frequency)*DATA_FACTOR; 
				
				// 3dB BW > +/-28GHz clear band
				excel[i].bw_1  = min(fabs(cw[1][channel_num].right_frequency *DATA_FACTOR-itu[i].value),fabs(itu[i].value - DATA_FACTOR*cw[1][channel_num].left_frequency))*2; 
				
				// 10dB BW > +/-50GHz
				excel[i].bw_3  = min(fabs(cw[2][channel_num].right_frequency *DATA_FACTOR-itu[i].value),fabs(itu[i].value -  DATA_FACTOR*cw[2][channel_num].left_frequency))*2; 
				
#endif
				
				//calculate PDL here
				if(file_output->point_head->m_bDoPDL)
				{
					// +/-25GHz PDL,Criteria is < 0.5dB
					//					excel[i].pdl_10 = PDLValue(channel_num,i, 0.2); 
					excel[i].pdl_5  = PDLValue(channel_num,i, m_InitPara.dblPDL_Offset);//+/-8GHz PDL
					if (excel[i].pdl_5 > TotalTestData.dblMaxPDLAllPort)
					{
						TotalTestData.dblMaxPDLAllPort	= excel[i].pdl_5;
						TotalTestData.dwMaxPDLAllPortIndex	= channel_num;
					}
					//MAX IL FOR PORT1
					if (PORT1 == channel_num%m_nTotalChanel&&
						excel[i].pdl_5 > TotalTestData.dblMaxPDLPort[PORT1])
					{
						TotalTestData.dblMaxPDLPort[PORT1] = excel[i].pdl_5;
						TotalTestData.dwMaxPDLPortIndex[PORT1] = channel_num;
					}
					//MAX IL FOR PORT2
					else if (PORT2 == channel_num%m_nTotalChanel&&
						excel[i].pdl_5 > TotalTestData.dblMaxPDLPort[PORT2])
					{
						TotalTestData.dblMaxPDLPort[PORT2] = excel[i].pdl_5;
						TotalTestData.dwMaxPDLPortIndex[PORT2] = channel_num;
					}
					//MAX IL FOR PORT3
					else if (PORT3 == channel_num%m_nTotalChanel&&
						excel[i].pdl_5 > TotalTestData.dblMaxPDLPort[PORT3])
					{
						TotalTestData.dblMaxPDLPort[PORT3] = excel[i].pdl_5;
						TotalTestData.dwMaxPDLPortIndex[PORT3] = channel_num;
					}
					//MAX IL FOR PORT4
					else if (PORT4 == channel_num%m_nTotalChanel&&
						excel[i].pdl_5 > TotalTestData.dblMaxPDLPort[PORT4])
					{
						TotalTestData.dblMaxPDLPort[PORT4] = excel[i].pdl_5;
						TotalTestData.dwMaxPDLPortIndex[PORT4] = channel_num;
					}
				}
				// note: this isolation is the absoluted isolation
			}
		}
		// the channel is invalid channel
		else
		{
			excel[i].itu         = NULL;
			excel[i].wl          = NULL;
			excel[i].wl_accuracy = NULL;
			excel[i].il_max      = NULL;
			excel[i].ripple      = NULL;
			excel[i].bw_05       = NULL;
			excel[i].bw_1        = NULL;
			excel[i].bw_3        = NULL;
			excel[i].pdl_5       = NULL;
			excel[i].pdl_10      = NULL;
			excel[i].iso_adj     = NULL;
			excel[i].iso_non_adj = NULL;
			strMsg.Format("通道%d波长错误!", i+1);
			MessageBox(strMsg, "错误!", MB_ICONERROR|MB_OK);
			return TRUE;
		}
	}//END FOR
	
	//calculate WDL here
	for (DWORD loop = 0; loop < dwCurveCount; loop++)
	{
		TotalTestData.dblWDLPort[loop] = TotalTestData.dblMaxILPort[loop] - TotalTestData.dblMinILPort[loop];
	}
	//calculate Uniformity here
	TotalTestData.dblUniformityAllPort = OnGainUniformity();
	return FALSE;
	
}
double CDataHandleDlg::MinIlValue(int excel_num, int channel_num)
{
	//local data
	DWORD *pdwChannelILArray;
	DWORD itu_il_index1;
	DWORD itu_il_index2;
	DWORD loop;
	
	DWORD min_il = 0xFFFFFFFF;;
	DWORD dwtemp,dwCurveIndex;
	
	double temp;
	
#if 0
	double offset = 0.11 ;
#else // IL's range is  +-25GHz space
	double offset = 0.13; // we must find the +/-16GHz min IL here ?????
#endif
	
	// get the test curve count here
	DWORD dwCurveCount      = file_output->info_channel.index;	
	
	// left index wavelength
	itu_il_index1 = IL_ITU((itu[excel_num].value - offset),channel_num);
	// right index wavelength
	itu_il_index2 = IL_ITU((itu[excel_num].value + offset),channel_num) - 1;
	
	// Compare and exchange the left and right index wavelength
	// It is uselessful here
	if(itu_il_index1 > itu_il_index2)
	{
		loop = itu_il_index1;
		itu_il_index1 = itu_il_index2;
		itu_il_index2 = loop;
	}
	
	// get the current curve index
	dwCurveIndex = RetrievePortIndex(channel_num,dwCurveCount);
				
	// get the MAX_IL value
	pdwChannelILArray = file_output->info_channel.point[dwCurveIndex];
	
	// find the max value from the left index to the rigth index
	for(loop = itu_il_index1; loop <= itu_il_index2; loop++)
	{
		dwtemp = *(pdwChannelILArray + loop);
		
		if (min_il > dwtemp)
		{
			min_il = dwtemp;
		}
	}
	
	temp = min_il/1000.0;
	
	return temp;
}
DWORD CDataHandleDlg::RetrievePortIndex(DWORD dwActiveChIndex,DWORD dwCurveCount)
{
	
	DWORD dwtemp = 0,dwCurveIndex;
	
	for(dwCurveIndex = 0; dwCurveIndex < dwCurveCount; dwCurveIndex ++)
	{
		if(dwActiveChIndex < dwtemp + m_pdwChCountPerCurve[dwCurveIndex])
		{
			break;
		}
		
		dwtemp += m_pdwChCountPerCurve[dwCurveIndex];
	}
	
	return dwCurveIndex;
}
//////////////////////////////////////////////////////////////////////////////
//函数说明：
//    SWS导表功能，保存导表数据到excel模板中
//Add by wanxin
//Time：20140603
//////////////////////////////////////////////////////////////////////////////
void CDataHandleDlg::OnBtnReport() 
{
	// TODO: Add your control notification handler code here
	CString     strRawDataFileName, strErrMsg;
	CString     strFileName = "", strTemp;
	
	CString		strTempSN, strTempWorkStation, strTemper;
	struct      tm*  pTime = NULL;
	PChSummerize pstChannelParaSummerize = NULL;
	
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	ZeroMemory(&TotalTestData,sizeof(TotalTestData));
	ZeroMemory(il, MAX_PATH* sizeof(info_il));
	g_bprocess =TRUE;
	m_dbl1X4WDL=1000;
	m_dblWDL=1000;
	m_bsigle=FALSE;
	try
	{
		//init globe para field
		UpdateData(TRUE);
		
		
		
		//通过原始扫描文件获得导表后文件名
		if (!GetSWSScanSavePath(m_strSWSReportFile)) 
		{
			throw"获得SWS导表文件路径错误";
		}
		//获得SWS扫描原始数据
		int aa=m_strSWSReportFile.Find("Demux");
		if (-1!=m_strSWSReportFile.Find("Demux"))
		{
			m_bchange=FALSE;
		}
		else
		{
			m_bchange=TRUE;
		}
		if(!GetReportParameter())
		{
			throw "读取ReportParameter.ini失败!";
		}
		
		if (!g_basicobj.IsTheFileExist(m_strScanRawFile))
		{
			throw"扫描原始文件不存在，请确认";
		}
		
		//判断统一导表模板是否存在，并赋值统一导表模板到指定路径下
        strTemp = pMainWnd->m_basicoper.ExtractFilePath();
		
		strReportTemplate.Format("%s\\config\\ExcelTemplate\\Template.csv",g_chrcfgpath);
		
		if (!pMainWnd->m_basicoper.IsTheFileExist(strReportTemplate))
		{
			throw "导表模板不存在，请确认后重新导表!";
		}
		
		
		//		if (!CopyFile(strReportTemplate,m_strSWSReportFile,FALSE))
		//		{
		//			throw "复制模板到相应路径下错误";
		//		}
		
		
		InitAllGlobePoint();
		if(!GetOrigenalDataFromTxt(m_strScanRawFile, strErrMsg))
		{
			throw "读取SWS扫描原始数据错误";
		}
		
		pstChannelParaSummerize = new STChSummerize[file_output->info_channel.index];
		ZeroMemory(pstChannelParaSummerize, file_output->info_channel.index*sizeof(STChSummerize));
		for (DWORD i = 0; i < file_output->info_channel.index; i++)
		{			
			pstChannelParaSummerize[i].dblMinIL		=	1000;
			pstChannelParaSummerize[i].dblavgMinIL		=	1000;
			pstChannelParaSummerize[i].dblMinRipple	=	1000;
			pstChannelParaSummerize[i].dblMaxShift	=	-100;
			pstChannelParaSummerize[i].dblMinShift	=	1000;
			pstChannelParaSummerize[i].dblWDL		=	1000;
			pstChannelParaSummerize[i].dblFirstPortISO	=	1000;
			pstChannelParaSummerize[i].dblSecondPortISO	=	1000;
			
			pstChannelParaSummerize[i].dblFirstAdjISO	=	1000;
			pstChannelParaSummerize[i].dblSecondAdjISO	=	1000;
			pstChannelParaSummerize[i].dblThirdAdjISO	=	1000;
			pstChannelParaSummerize[i].dblFourthAdjISO	=	1000;
			pstChannelParaSummerize[i].dblFifthAdjISO	=	1000;
			pstChannelParaSummerize[i].dblSixthAdjISO	=	1000;
			
			pstChannelParaSummerize[i].dblFirstPassBWMin_half		=	1000;
			pstChannelParaSummerize[i].dblSecondPassBWMin_half		=	1000;
			pstChannelParaSummerize[i].dblThirdPassBWMin_half		=	1000;
			
			pstChannelParaSummerize[i].dblFourthPassBWMin_half		=	-1000;
			pstChannelParaSummerize[i].dblFifthPassBWMin_half		=	-1000;
			pstChannelParaSummerize[i].dblSixthPassBWMin_half		=	-1000;
			pstChannelParaSummerize[i].dblSeventhPassBWMin_half		=	-1000;
			
			pstChannelParaSummerize[i].dblFirstStopband              =   1000;
			pstChannelParaSummerize[i].dblSecondStopband              =   1000;
			pstChannelParaSummerize[i].dblFirstPassBWMin		=	1000;
			pstChannelParaSummerize[i].dblSecondPassBWMin		=	1000;
			pstChannelParaSummerize[i].dblThirdPassBWMin		=	1000;
			
			pstChannelParaSummerize[i].dblFourthPassBWMin		=	-1000;
			pstChannelParaSummerize[i].dblFifthPassBWMin		=	-1000;
			pstChannelParaSummerize[i].dblSixthPassBWMin		=	-1000;
			pstChannelParaSummerize[i].dblSeventhPassBWMin		=-	1000;
			pstChannelParaSummerize[i].dblFirstCrossTalkMin		=	1000;
			pstChannelParaSummerize[i].dblSecondCrossTalkMin	=	1000;
			pstChannelParaSummerize[i].dblThirdCrossTalkMin		=	1000;
			pstChannelParaSummerize[i].dblFourthCrossTalkMin	=	1000;
			pstChannelParaSummerize[i].dblFifthCrossTalkMin		=	1000;
			pstChannelParaSummerize[i].dblSixthCrossTalkMin		=	1000;
			
		}
		
		// initialize the ITU wavelength and frequency firstly
		InitializeITUInfo();
		
		// find the min and max value
		MinMaxIL();
		// calculate the center wavelength @0.5db
		CwValue(0);
		// calculate the center wavelength @1db
		CwValue(1);
		// calculate the center wavelength @3db
		CwValue(2);
		// calculate the center wavelength @10db
		CwValue(3);
		// calculate the center wavelength @17.5db
		CwValue(4);
		// calculate the center wavelength @20db
		CwValue(5);	
		// calculate the center wavelength @25db
		CwValue(6);
		//固定的3dB带宽
		CwValue(7);
		//
		if (m_InitPara.dwTotalChannel<2)
		{
		}
		else
		{
			CwstopValue(0);
		}
		// calculate the ITU value 
		ItuValue();
		
		if (!ExcelValue())
		{
			throw "计算要写入Excel模板的计算参数错误";
		}
		
		
		if (m_pStepShow->b1x4flag)
		{
			WriteDataToExcel1X4(pstChannelParaSummerize);
			//fnSaveSummerize1X4(pstChannelParaSummerize);
		}
		else
		{
			WriteDataToExcel(pstChannelParaSummerize);
			//fnSaveSummerize(pstChannelParaSummerize);
		}
		
		
		
		
		
	}
	catch(char* strErrorMessage)
	{
       	pMainWnd->m_plogDlg->LogInfo(strErrorMessage,COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox(strErrorMessage,"提示",MB_OK);
	}
	catch(...)
	{
		pMainWnd->m_plogDlg->LogInfo("出现未知错误",COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox("出现未知错误","提示",MB_OK);
	}
	
	if (pstChannelParaSummerize != NULL)
	{
		delete [] pstChannelParaSummerize;
		pstChannelParaSummerize = NULL;
	}
	
	//	ReleaseExcel();
	ReleaseAllGlobePoint();
	UpdateData(FALSE);
	g_bprocess = FALSE;
    pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
	pMainWnd->m_plogDlg->LogInfo("导表数据完成",COLOR_BLUE);
	int ntestresult=0;
	ntestresult=Checkdoubletest();
	switch(ntestresult)
	{
	case 0:
         pMainWnd->m_plogDlg->LogInfo("导表数据合格",COLOR_BLUE);		
		break;
	case 1:
        pMainWnd->m_plogDlg->LogInfo("导表数据不合格，需要复测",COLOR_RED);
		break;
	case 2:
        pMainWnd->m_plogDlg->LogInfo("导表数据不合格，差异过大，不需要复测",COLOR_RED);
		break;
	case 3:
        pMainWnd->m_plogDlg->LogInfo("读取导表数据错误，请人工检查导表数据",COLOR_RED);
		break;
		
	default:
		break;
	}
	//m_strSWSReportFile
	ShellExecute(this->m_hWnd, "open", m_strSWSReportFile, NULL, NULL, SW_SHOW);
	//MessageBox("确定该次测试的结果是否上传无纸化，若上传请点击右边的上传无纸化按钮！！！","提示",MB_OK);
	
	
}
void CDataHandleDlg::ReleaseAllGlobePoint()
{
	if (TotalTestData.dblMaxILPort!=NULL) 
	{
		delete	[]TotalTestData.dblMaxILPort; //Release memory
		TotalTestData.dblMaxILPort = NULL;
	}
	if (TotalTestData.dwMaxILPortIndex!=NULL)
	{
		delete	[]TotalTestData.dwMaxILPortIndex;  //Release memory
		TotalTestData.dwMaxILPortIndex = NULL;
	}
    if (TotalTestData.dblMinILPort !=NULL)
	{
		// MIN IL
		delete	[]TotalTestData.dblMinILPort;  //Release memory
		TotalTestData.dblMinILPort = NULL;
    }
	
    if (TotalTestData.dwMinILPortIndex  !=NULL)
	{
		delete	[]TotalTestData.dwMinILPortIndex;  //Release memory
		TotalTestData.dwMinILPortIndex = NULL;
    }
	
	// MAX RIPPLE
	if (TotalTestData.dblMaxRipplePort!=NULL)
	{
		delete	[]TotalTestData.dblMaxRipplePort;  //Release memory
		TotalTestData.dblMaxRipplePort = NULL;
	}
    if (TotalTestData.dwMaxRipplePortIndex!=NULL)
	{
		delete	[]TotalTestData.dwMaxRipplePortIndex;  //Release memory
		TotalTestData.dwMaxRipplePortIndex = NULL;
    }
	if (TotalTestData.dblMaxPDLPort!=NULL)
	{
		// MAX PDL
		delete	[]TotalTestData.dblMaxPDLPort;  //Release memory
		TotalTestData.dblMaxPDLPort = NULL;
	}
	
    if (TotalTestData.dwMaxPDLPortIndex !=NULL)
	{
		delete	[]TotalTestData.dwMaxPDLPortIndex ;  //Release memory
		TotalTestData.dwMaxPDLPortIndex = NULL;
    }
    if (TotalTestData.dblWDLPort!=NULL)
	{
		// WDL
		delete	[]TotalTestData.dblWDLPort;  //Release memory
		TotalTestData.dblWDLPort = NULL;
    }
    if (TotalTestData.dblSumILPort!=NULL)
	{
		delete	[]TotalTestData.dblSumILPort;  //Release memory
		TotalTestData.dblSumILPort = NULL;
    }
	
	if (TotalTestData.dblMinPassband!=NULL)
	{
		delete	[]TotalTestData.dblMinPassband;  //Release memory
		TotalTestData.dblMinPassband = NULL;
	}
	
	if (TotalTestData.dwMinPassbandIndex!=NULL)
	{
		delete	[]TotalTestData.dwMinPassbandIndex;  //Release memory
		TotalTestData.dwMinPassbandIndex = NULL;
	}
	if (TotalTestData.dblMinPassband_half!=NULL)
	{
		delete	[]TotalTestData.dblMinPassband_half;  //Release memory
		TotalTestData.dblMinPassband_half = NULL;
	}
	
	if (TotalTestData.dwMinPassbandIndex_half!=NULL)
	{
		delete	[]TotalTestData.dwMinPassbandIndex_half;  //Release memory
		TotalTestData.dwMinPassbandIndex_half = NULL;
	}
	if (file_output!=NULL)
	{
		if (file_output->point_head !=NULL)
		{
			delete	file_output->point_head;
			file_output->point_head = NULL;//Release memory
		}
		
		if (file_output->point_Fre!=NULL)
		{
			delete	file_output->point_Fre;  //Release memory
			file_output->point_Fre = NULL;//Release memory
		}
		if (file_output->point_Fre2!=NULL)
		{
			delete	file_output->point_Fre2;  //Release memory
			file_output->point_Fre2 = NULL;//Release memory
		}
		
		for (DWORD	i = 0; i < m_InitPara.dwTotalChannel; i++)
		{
			if (file_output->info_channel.point[i]!=NULL)
			{
				delete [] file_output->info_channel.point[i];  //allocate memory
				file_output->info_channel.point[i] = NULL;//Release memory
			}
		}
		if (file_output!=NULL)
		{
			delete	file_output; 
			file_output = NULL;//Release memory
		}
	}
}

void CDataHandleDlg::SetSWSOperDlg(CSWSOperDlg * pDlg)
{
	m_SWSOperPtr = pDlg;
}

BOOL CDataHandleDlg::InitializeExcel()
{
	// time
	/*	struct      tm*  pTime = NULL;
	CString     strTime,str1;
	//open the driver of excel
	LPDISPATCH lpDisp; //接口指针
	COleVariant covOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);
	COleVariant	covTrue((short)TRUE);
	COleVariant	covFalse((short)FALSE);
	//open the driver of excel
	if (!ExcelApp.CreateDispatch("Excel.Application",NULL)) 
	{ 
	return FALSE; 
	} 
	
	  ExcelApp.SetVisible(FALSE); 
	  
		// end add  the product type here
		wbsMyBooks.AttachDispatch(ExcelApp.GetWorkbooks(),true); 
		lpDisp = wbsMyBooks.Open(m_strSWSReportFile,
		covOptional, covOptional, covOptional, covOptional,
		covOptional, covOptional, covOptional, covOptional,
		covOptional, covOptional, covOptional, covOptional,
		covOptional,covOptional
		);
		wbMyBook.AttachDispatch(lpDisp);
		wssMysheets.AttachDispatch(wbMyBook.GetWorksheets(),true);
		if (m_bsigle) 
		{
		if (m_bcheck)
		{
		wsMysheet.AttachDispatch(wssMysheets.GetItem(_variant_t("50-200")),true);
		}
		else
		{
		wsMysheet.AttachDispatch(wssMysheets.GetItem(_variant_t("50-100")),true);
		}
		}
		else
		{
		if (m_pStepShow->b1x4flag)
		{
		wsMysheet.AttachDispatch(wssMysheets.GetItem(_variant_t("50-200")),true);
		}
		else
		{
		wsMysheet.AttachDispatch(wssMysheets.GetItem(_variant_t("50-100")),true);
		}
		}
		
		  rgMyRge.AttachDispatch(wsMysheet.GetCells(),true); 
	*/
	return TRUE;
}


void CDataHandleDlg::ReleaseExcel()
{
	COleVariant	covTrue((short)TRUE);
	COleVariant	covFalse((short)FALSE);
	COleVariant covOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);
	if(wbMyBook != NULL)
	{
		// close the workbook here
		//book.Close(covTrue, COleVariant(""), covOptional);
		//wbMyBook.Save();
		wbMyBook.Close(covTrue, COleVariant(""), covOptional);
		//wbMyBook.Close(_variant_t((short)FALSE),_variant_t((short)FALSE),_variant_t((short)FALSE));
		wbMyBook.ReleaseDispatch(); 
		wbMyBook = NULL;
	}
	
	if(ExcelApp != NULL)
	{
		// close the Excel here
		//delete memory
		rgMyRge.ReleaseDispatch(); 
		wsMysheet.ReleaseDispatch(); 
		wssMysheets.ReleaseDispatch(); 
		wbsMyBooks.ReleaseDispatch(); 
		wbsMyBooks = NULL;
		ExcelApp.Quit();
		ExcelApp.ReleaseDispatch();
		ExcelApp = NULL;
	}
	
}


void CDataHandleDlg::WriteDataToExcel(PChSummerize pstChannelParaSummerize)
{
	//READ REP CONFIG FILE
	
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	CString strcfginfo[5];
	CString strrepw[10];
	CStdioFile strcfgfile(strReportTemplate,CFile::modeRead|CFile::typeText);
    for (int nread=0;nread<2;nread++)
	{
		strcfgfile.ReadString(strcfginfo[nread]);
    }
	strcfgfile.Close();
	DWORD       i;
	CString   strText;	
	BOOL      bConcave;
	double maxIL=-100,minIL=100;
	double avgmaxIL=-100,avgminIL=100;
	strText.Format("PortCount,%d,spec:,",file_output->info_channel.index);
	strrepw[0]=	strText;
	strrepw[1]=	strcfginfo[0]+"\n";
	
	//rgMyRge.SetItem(_variant_t((long)18),_variant_t((long)(4)),_variant_t(strText));
	CString strwriterep;
	CStringArray caTemp;
	//write to the new excel file
	for (i=0 ;i < (DWORD)m_nTotalChanel; i++)
	{
		int iRowTemp = 26;
		int iColTemp = 0;
		if(excel[i].itu != NULL)
		{
			// use the curve property
			bConcave = il[i].m_bConcave;
			
			strwriterep.Empty();
			if(!bConcave) // block band
			{
				// 3dB clear block
				strText.Format("%.2f",excel[i].bw_1);	
				ShowInfoToListBox("Passband 1dB : "+strText);
				rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+8)),_variant_t(strText));
				
				// max attenuation
				strText.Format("%.2f",excel[i].iso_adj);
				ShowInfoToListBox("ISO Adj : "+strText);
				rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+12)),_variant_t(strText));
			}
			else // pass band
			{
				// Center Wavelength
				if (m_bP1P2)
				{
					if (i%2==0)
					{
						strText.Format("%.3f,",excel[i].wl);
					}
					else
					{
						strText.Format("%.3f,",excel[i].wl+50);
					}
				}
				else
				{
					
					strText.Format("%.3f,",excel[i].wl);
				}
				strwriterep+=strText;
				ShowInfoToListBox("ITU Wavelength : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+2)),_variant_t(strText));	
				
				// Center Wavelength shift
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxShift < excel[i].wl_accuracy )
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxShift = excel[i].wl_accuracy;
				}
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinShift > excel[i].wl_accuracy )
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinShift = excel[i].wl_accuracy;
				}
				strText.Format("%.3f,",excel[i].wl_accuracy);
				strwriterep+=strText;
				ShowInfoToListBox("ITU Offset : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+3)),_variant_t(strText));
				
				// Max IL
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxIL < excel[i].il_max)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxIL = excel[i].il_max;
				}
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblavgMaxIL < excel[i].il_avg)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblavgMaxIL = excel[i].il_avg;
				}
				if (maxIL<pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxIL) 
				{
					maxIL=pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxIL;
				}
				if (avgmaxIL<excel[i].il_avg) 
				{
					avgmaxIL=excel[i].il_avg;
				}
				if (avgminIL>excel[i].il_avg) 
				{
					avgminIL=excel[i].il_avg;
				}
				strText.Format("%.3f,",excel[i].il_max);	
				strwriterep+=strText;
				ShowInfoToListBox("MAX IL : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+4)),_variant_t(strText));
				
				// Min IL
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblavgMinIL > excel[i].il_avg)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblavgMinIL = excel[i].il_avg;
				}
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinIL > excel[i].il_min)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinIL = excel[i].il_min;
				}
				if (minIL>pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinIL) 
				{
					minIL=pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinIL;
				}
				
				strText.Format("%.3f,",excel[i].il_min);	
				strwriterep+=strText;
				ShowInfoToListBox("Min IL : "+strText);
//				strText.Format("%.3f,",excel[i].il_avg);	
//				strwriterep+=strText;
//				ShowInfoToListBox("Avg IL : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+5)),_variant_t(strText));
				//Uniforminty
				if(excel[i].il_max < 10)
				{
					// WDL that is ripple
					if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxRipple < excel[i].ripple)
					{
						pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxRipple = excel[i].ripple;
					}
					strText.Format("%.3f,",excel[i].ripple);
					strwriterep+=strText;
					ShowInfoToListBox("Ripple : "+strText);
					//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+6)),_variant_t(strText));
				}
				else
				{
					// WDL that is ripple
					strText.Format("%.2f,",excel[i].ripple);	
					strwriterep+=strText;
					ShowInfoToListBox("Ripple : "+strText);
					//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+6)),_variant_t(strText));
				}
				if(file_output->point_head->m_bDoPDL)
				{
					
					if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblPDL < excel[i].pdl_5)
					{
						pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblPDL = excel[i].pdl_5;
					}
					strText.Format("%.3f,",excel[i].pdl_5);
					strwriterep+=strText;
					ShowInfoToListBox("PDL : "+strText);
					//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+7)),_variant_t(strText));
				}
				else
				{
                   	strText.Format("%.3f,",0);
					strwriterep+=strText;
				}
				//2014.1.15chaoli;
				//Crosstalk_First_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstCrossTalkMin > excel[i].Total_iso_First_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstCrossTalkMin = excel[i].Total_iso_First_Value;
				}
				strText.Format("%.3f,",excel[i].Total_iso_First_Value);	
				strwriterep+=strText;
				ShowInfoToListBox("Crosstalk : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+8)),_variant_t(strText));
				
				//Crosstalk_Second_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondCrossTalkMin > excel[i].Total_iso_Second_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondCrossTalkMin = excel[i].Total_iso_Second_Value;
				}
				strText.Format("%.3f,",excel[i].Total_iso_Second_Value);	
				strwriterep+=strText;
				ShowInfoToListBox("Crosstalk : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+9)),_variant_t(strText));
				
				//Crosstalk_Third_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdCrossTalkMin > excel[i].Total_iso_Third_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdCrossTalkMin = excel[i].Total_iso_Third_Value;
				}
				strText.Format("%.3f,",excel[i].Total_iso_Third_Value);
				strwriterep+=strText;
				ShowInfoToListBox("Crosstalk : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+10)),_variant_t(strText));
				
				//Crosstalk_Fourth_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthCrossTalkMin > excel[i].Total_iso_Fourth_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthCrossTalkMin = excel[i].Total_iso_Fourth_Value;
				}
				strText.Format("%.3f,",excel[i].Total_iso_Fourth_Value);
				strwriterep+=strText;
				ShowInfoToListBox("Crosstalk : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+11)),_variant_t(strText));
				
				//Crosstalk_Fifth_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthCrossTalkMin > excel[i].Total_iso_Fifth_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthCrossTalkMin = excel[i].Total_iso_Fifth_Value;
				}
				strText.Format("%.3f,",excel[i].Total_iso_Fifth_Value);
				strwriterep+=strText;
				ShowInfoToListBox("Crosstalk : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+12)),_variant_t(strText));
				
				//Crosstalk_Sixth_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthCrossTalkMin > excel[i].Total_iso_Sixth_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthCrossTalkMin = excel[i].Total_iso_Sixth_Value;
				}
				strText.Format("%.3f,",excel[i].Total_iso_Sixth_Value);
				strwriterep+=strText;
				ShowInfoToListBox("Crosstalk : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+13)),_variant_t(strText));
				// ISO_Adj_First_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstAdjISO > excel[i].iso_First_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstAdjISO = excel[i].iso_First_Value;
				}
				strText.Format("%.3f,",excel[i].iso_First_Value);	
				strwriterep+=strText;
				ShowInfoToListBox("ISO Adj : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+14)),_variant_t(strText));
				
				// ISO_Adj_Second_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondAdjISO > excel[i].iso_Second_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondAdjISO = excel[i].iso_Second_Value;
				}
				strText.Format("%.3f,",excel[i].iso_Second_Value);
				strwriterep+=strText;
				ShowInfoToListBox("ISO Adj : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+15)),_variant_t(strText));
				
				// ISO_Adj_Third_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdAdjISO > excel[i].iso_Third_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdAdjISO = excel[i].iso_Third_Value;
				}
				strText.Format("%.3f,",excel[i].iso_Third_Value);
				strwriterep+=strText;
				ShowInfoToListBox("ISO Adj : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+16)),_variant_t(strText));
				
				// ISO_Adj_Fourth_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthAdjISO > excel[i].iso_Fourth_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthAdjISO = excel[i].iso_Fourth_Value;
				}
				strText.Format("%.3f,",excel[i].iso_Fourth_Value);
				strwriterep+=strText;
				ShowInfoToListBox("ISO Adj : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+17)),_variant_t(strText));
				
				// ISO_Adj_Fifth_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthAdjISO > excel[i].iso_Fifth_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthAdjISO = excel[i].iso_Fifth_Value;
				}
				strText.Format("%.3f,",excel[i].iso_Fifth_Value);
				strwriterep+=strText;
				ShowInfoToListBox("ISO Adj : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+18)),_variant_t(strText));
				
				// ISO_Adj_Sixth_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthAdjISO > excel[i].iso_Sixth_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthAdjISO = excel[i].iso_Sixth_Value;
				}
				strText.Format("%.3f,",excel[i].iso_Sixth_Value);
				strwriterep+=strText;
				ShowInfoToListBox("ISO Adj : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+19)),_variant_t(strText));
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstPassBWMin_half > excel[i].bw_05_half)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstPassBWMin_half = excel[i].bw_05_half;
				}
				strText.Format("%.3f,%.3f,",excel[i].bw_05_half_left,excel[i].bw_05_half_right);
				strwriterep+=strText;
				ShowInfoToListBox("Passband_half 0.5dB : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+20)),_variant_t(strText));
				
				// 1dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondPassBWMin_half > excel[i].bw_1_half)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondPassBWMin_half = excel[i].bw_1_half;
				}
				//strText.Format("%.3f,",excel[i].bw_1_half);
				strText.Format("%.3f,%.3f,",excel[i].bw_1_half_left,excel[i].bw_1_half_right);
				strwriterep+=strText;
				ShowInfoToListBox("Passband_half 1dB : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+21)),_variant_t(strText));
				
				// 3dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdPassBWMin_half > excel[i].bw_3_half)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdPassBWMin_half = excel[i].bw_3_half;
				}
				//strText.Format("%.3f,",excel[i].bw_3_half);
				strText.Format("%.3f,%.3f,",excel[i].bw_3_half_left,excel[i].bw_3_half_right);
				strwriterep+=strText;
				ShowInfoToListBox("Passband_half 3dB : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+22)),_variant_t(strText));
				
				// 10dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthPassBWMin_half < excel[i].bw_10_half)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthPassBWMin_half = excel[i].bw_10_half;
				}
				//strText.Format("%.3f,",excel[i].bw_10_half);
				strText.Format("%.3f,%.3f,",excel[i].bw_10_half_left,excel[i].bw_10_half_right);
				CString strtemp;
				strtemp=strwriterep;
				strwriterep.Format("%s%s",strtemp,strText);
				//	strwriterep+=strText;
				ShowInfoToListBox("Passband_half 10dB : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+23)),_variant_t(strText));
				
				
				// 17.5dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthPassBWMin_half < excel[i].bw_1705_half)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthPassBWMin_half = excel[i].bw_1705_half;
				}
				//strText.Format("%.3f,",excel[i].bw_1705_half);
				strText.Format("%.3f,%.3f,",excel[i].bw_1705_half_left,excel[i].bw_1705_half_right);
				strwriterep+=strText;
				ShowInfoToListBox("Passband_half 17.5dB : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+24)),_variant_t(strText));
				
				
				// 20dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthPassBWMin_half < excel[i].bw_20_half)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthPassBWMin_half = excel[i].bw_20_half;
				}
				//strText.Format("%.3f,",excel[i].bw_20_half);
				strText.Format("%.3f,%.3f,",excel[i].bw_20_half_left,excel[i].bw_20_half_right);
				strwriterep+=strText;
				ShowInfoToListBox("Passband_half 20dB : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+25)),_variant_t(strText));
				
				
				// 25dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSeventhPassBWMin_half < excel[i].bw_25_half)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSeventhPassBWMin_half = excel[i].bw_25_half;
				}
				//strText.Format("%.3f,",excel[i].bw_25_half);
				strText.Format("%.3f,%.3f,",excel[i].bw_25_half_left,excel[i].bw_25_half_right);
				strwriterep+=strText;
				ShowInfoToListBox("Passband_half 25dB : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+26)),_variant_t(strText));
				
				// 0.5dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstPassBWMin > excel[i].bw_05)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstPassBWMin = excel[i].bw_05;
				}
				strText.Format("%.3f,",excel[i].bw_05);
				strwriterep+=strText;
				ShowInfoToListBox("Passband 0.5dB : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+27)),_variant_t(strText));
				
				// 1dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondPassBWMin > excel[i].bw_1)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondPassBWMin = excel[i].bw_1;
				}
				strText.Format("%.3f,",excel[i].bw_1);	
				strwriterep+=strText;
				ShowInfoToListBox("Passband 1dB : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+28)),_variant_t(strText));
				
				// 3dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdPassBWMin > excel[i].bw_3)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdPassBWMin = excel[i].bw_3;
				}
				strText.Format("%.3f,",excel[i].bw_3);	
				strwriterep+=strText;
				ShowInfoToListBox("Passband 3dB : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+29)),_variant_t(strText));
				
				// 10dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthPassBWMin < excel[i].bw_10)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthPassBWMin = excel[i].bw_10;
				}
				strText.Format("%.3f,",excel[i].bw_10);	
				strwriterep+=strText;
				ShowInfoToListBox("Passband 10dB : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+30)),_variant_t(strText));
				
				
				// 17.5dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthPassBWMin < excel[i].bw_1705)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthPassBWMin = excel[i].bw_1705;
				}
				strText.Format("%.3f,",excel[i].bw_1705);
				strwriterep+=strText;
				ShowInfoToListBox("Passband 17.5dB : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+31)),_variant_t(strText));
				
				
				// 20dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthPassBWMin < excel[i].bw_20)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthPassBWMin = excel[i].bw_20;
				}
				strText.Format("%.3f,",excel[i].bw_20);
				strwriterep+=strText;
				ShowInfoToListBox("Passband 20dB : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+32)),_variant_t(strText));
				
				
				// 25dB BandWidth pass
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSeventhPassBWMin < excel[i].bw_25)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSeventhPassBWMin = excel[i].bw_25;
				}
				strText.Format("%.3f,",excel[i].bw_25);
				strwriterep+=strText;
				ShowInfoToListBox("Passband 25dB : "+strText);
				//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+33)),_variant_t(strText));
				
				// stopband
				strText.Format("%.3f,",excel[i].stopBand);
				strwriterep+=strText;
				ShowInfoToListBox("Stopband : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+34)),_variant_t(strText));
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstStopband > excel[i].stopBand)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstStopband = excel[i].stopBand;
				}
				// ISO_Port_First_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstPortISO > excel[i].Portiso_First_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstPortISO = excel[i].Portiso_First_Value;
				}
				strText.Format("%.3f,",excel[i].Portiso_First_Value);
				strwriterep+=strText;
				ShowInfoToListBox("PortISO Adj : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+35)),_variant_t(strText));
				
				// ISO_Port_Second_band
				if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondPortISO > excel[i].Portiso_Second_Value)
				{
					pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondPortISO = excel[i].Portiso_Second_Value;
				}
				strText.Format("%.3f,",excel[i].Portiso_Second_Value);
				strwriterep+=strText;
				ShowInfoToListBox("PortISO Adj : "+strText);
				//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+36)),_variant_t(strText));
				strText.Format("%.3f,",excel[i].il_avg);	
				strwriterep+=strText;
				ShowInfoToListBox("Avg IL : "+strText);
				
			}
			caTemp.Add(strwriterep+"\n");	
		}
		
	}
	m_dblWDL=avgmaxIL-avgminIL;
	if (m_InitPara.bpdlunifor) 
	{
		pstChannelParaSummerize[0].dblUniforminty = pstChannelParaSummerize[0].dblMaxIL - pstChannelParaSummerize[0].dblMinIL;
		pstChannelParaSummerize[1].dblUniforminty = pstChannelParaSummerize[1].dblMaxIL - pstChannelParaSummerize[1].dblMinIL;
	}
	else
	{
		pstChannelParaSummerize[0].dblUniforminty = pstChannelParaSummerize[0].dblavgMaxIL - pstChannelParaSummerize[0].dblavgMinIL;
		pstChannelParaSummerize[1].dblUniforminty = pstChannelParaSummerize[1].dblavgMaxIL - pstChannelParaSummerize[1].dblavgMinIL;
	}
	
	
	CString  strLine;
	CString strSummerizeFile; ;
	CStdioFile filecsv;
	m_specPara.dblMinShift=10;
	m_specPara.dblPassBWMin_half[0]=100;
	m_specPara.dblPassBWMin_half[1]=100;
	m_specPara.dblPassBWMin_half[2]=100;
	m_specPara.dblPassBWMin[0]=100;
	m_specPara.dblPassBWMin[1]=100;
	m_specPara.dblPassBWMin[2]=100;
	int nIndex = 0;
	int nWriteLineIndex = 0, nReplayIndex = 0;
	
	for ( i = 0 ; i < file_output->info_channel.index; i++)
	{
		strLine.Empty();
		strLine.Format("%d,", i+1);
		
		// MAXIL
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMaxIL);
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(3)),_variant_t(strText));		
		strLine += strText + ",";
		
		if (fabs(pstChannelParaSummerize[i].dblMaxIL)>fabs(m_specPara.dblIL)) 
		{
			m_specPara.dblIL=pstChannelParaSummerize[i].dblMaxIL;
		}
		// MINIL
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMinIL);		
		//rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(4)),_variant_t(strText));
		strLine += strText + ",";
		
		// Uniforminty
		strText.Format("%.3f",pstChannelParaSummerize[i].dblUniforminty);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(5)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblUniforminty>m_specPara.dblUniforminty) 
		{
			m_specPara.dblUniforminty=pstChannelParaSummerize[i].dblUniforminty;
		}
		// PDL
		strText.Format("%.3f",pstChannelParaSummerize[i].dblPDL);	
		//rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(6)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblPDL>m_specPara.dblPDL) 
		{
			m_specPara.dblPDL=pstChannelParaSummerize[i].dblPDL;
		}
		// Ripple
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMaxRipple);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(7)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblMaxRipple>m_specPara.dblRipple) 
		{
			m_specPara.dblRipple=pstChannelParaSummerize[i].dblMaxRipple;
		}
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMinShift);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(8)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblMinShift<m_specPara.dblMinShift) 
		{
			m_specPara.dblMinShift=pstChannelParaSummerize[i].dblMinShift;
		}
		
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMaxShift);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(8)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblMaxShift>m_specPara.dblMaxShift) 
		{
			m_specPara.dblMaxShift=pstChannelParaSummerize[i].dblMaxShift;
		}
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMaxShift-pstChannelParaSummerize[i].dblMinShift);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(8)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblMaxShift-pstChannelParaSummerize[i].dblMinShift>m_specPara.dblFSR) 
		{
			m_specPara.dblFSR=pstChannelParaSummerize[i].dblMaxShift-pstChannelParaSummerize[i].dblMinShift;
		}
		
		
		// First Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstAdjISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(9)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFirstAdjISO<m_specPara.dblAdjISO[0]) 
		{
			m_specPara.dblAdjISO[0]=pstChannelParaSummerize[i].dblFirstAdjISO;
		}
		// Second Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondAdjISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(10)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSecondAdjISO<m_specPara.dblAdjISO[1]) 
		{
			m_specPara.dblAdjISO[1]=pstChannelParaSummerize[i].dblSecondAdjISO;
		}
		// Third Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdAdjISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(11)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblThirdAdjISO<m_specPara.dblAdjISO[2]) 
		{
			m_specPara.dblAdjISO[2]=pstChannelParaSummerize[i].dblThirdAdjISO;
		}
		// Fourth Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFourthAdjISO);	
		//rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(12)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFourthAdjISO<m_specPara.dblAdjISO[3]) 
		{
			m_specPara.dblAdjISO[3]=pstChannelParaSummerize[i].dblFourthAdjISO;
		}
		// Fifth Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFifthAdjISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(13)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFifthAdjISO<m_specPara.dblAdjISO[4]) 
		{
			m_specPara.dblAdjISO[4]=pstChannelParaSummerize[i].dblFifthAdjISO;
		}
		// Sixth Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSixthAdjISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(14)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSixthAdjISO<m_specPara.dblAdjISO[5]) 
		{
			m_specPara.dblAdjISO[5]=pstChannelParaSummerize[i].dblSixthAdjISO;
		}
		// First Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstCrossTalkMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(15)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFirstCrossTalkMin<m_specPara.dblCrossTalkMin[0]) 
		{
			m_specPara.dblCrossTalkMin[0]=pstChannelParaSummerize[i].dblFirstCrossTalkMin;
		}
		// Second Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondCrossTalkMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(16)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSecondCrossTalkMin<m_specPara.dblCrossTalkMin[1]) 
		{
			m_specPara.dblCrossTalkMin[1]=pstChannelParaSummerize[i].dblSecondCrossTalkMin;
		}
		// Third Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdCrossTalkMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(17)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblThirdCrossTalkMin<m_specPara.dblCrossTalkMin[2]) 
		{
			m_specPara.dblCrossTalkMin[2]=pstChannelParaSummerize[i].dblThirdCrossTalkMin;
		}
		// Fourth Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFourthCrossTalkMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(18)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFourthCrossTalkMin<m_specPara.dblCrossTalkMin[3]) 
		{
			m_specPara.dblCrossTalkMin[3]=pstChannelParaSummerize[i].dblFourthCrossTalkMin;
		}
		// Fifth Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFifthCrossTalkMin);	
		//	rgMyRge.SetItem(_variant_t((long)(21+i)),_variant_t((long)(19)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFifthCrossTalkMin<m_specPara.dblCrossTalkMin[4]) 
		{
			m_specPara.dblCrossTalkMin[4]=pstChannelParaSummerize[i].dblFifthCrossTalkMin;
		}
		// Sixth Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSixthCrossTalkMin);	
		//	rgMyRge.SetItem(_variant_t((long)(21+i)),_variant_t((long)(20)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSixthCrossTalkMin<m_specPara.dblCrossTalkMin[5]) 
		{
			m_specPara.dblCrossTalkMin[5]=pstChannelParaSummerize[i].dblSixthCrossTalkMin;
		}
		// First Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(21)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFirstPassBWMin_half<m_specPara.dblPassBWMin_half[0]) 
		{
			m_specPara.dblPassBWMin_half[0]=pstChannelParaSummerize[i].dblFirstPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblFirstPassBWMin<m_specPara.dblPassBWMin[0]) 
		{
			m_specPara.dblPassBWMin[0]=pstChannelParaSummerize[i].dblFirstPassBWMin;
		}
		// Second Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(22)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSecondPassBWMin_half<m_specPara.dblPassBWMin_half[1]) 
		{
			m_specPara.dblPassBWMin_half[1]=pstChannelParaSummerize[i].dblSecondPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblSecondPassBWMin<m_specPara.dblPassBWMin[1]) 
		{
			m_specPara.dblPassBWMin[1]=pstChannelParaSummerize[i].dblSecondPassBWMin;
		}
		// Third Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(23)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblThirdPassBWMin_half<m_specPara.dblPassBWMin_half[2]) 
		{
			m_specPara.dblPassBWMin_half[2]=pstChannelParaSummerize[i].dblThirdPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblThirdPassBWMin<m_specPara.dblPassBWMin[2]) 
		{
			m_specPara.dblPassBWMin[2]=pstChannelParaSummerize[i].dblThirdPassBWMin;
		}
		// Fourth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFourthPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(24)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFourthPassBWMin_half<m_specPara.dblPassBWMin_half[3]) 
		{
			m_specPara.dblPassBWMin_half[3]=pstChannelParaSummerize[i].dblFourthPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblFourthPassBWMin<m_specPara.dblPassBWMin[3]) 
		{
			m_specPara.dblPassBWMin[3]=pstChannelParaSummerize[i].dblFourthPassBWMin;
		}
		// Fifth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFifthPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(25)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFifthPassBWMin_half<m_specPara.dblPassBWMin_half[4]) 
		{
			m_specPara.dblPassBWMin_half[4]=pstChannelParaSummerize[i].dblFifthPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblFifthPassBWMin<m_specPara.dblPassBWMin[4]) 
		{
			m_specPara.dblPassBWMin[4]=pstChannelParaSummerize[i].dblFifthPassBWMin;
		}
		// Sixth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSixthPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(26)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSixthPassBWMin_half<m_specPara.dblPassBWMin_half[5]) 
		{
			m_specPara.dblPassBWMin_half[5]=pstChannelParaSummerize[i].dblSixthPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblSixthPassBWMin<m_specPara.dblPassBWMin[5]) 
		{
			m_specPara.dblPassBWMin[5]=pstChannelParaSummerize[i].dblSixthPassBWMin;
		}
		// Seventh Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSeventhPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(27)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSeventhPassBWMin_half<m_specPara.dblPassBWMin_half[6]) 
		{
			m_specPara.dblPassBWMin_half[6]=pstChannelParaSummerize[i].dblSeventhPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblSeventhPassBWMin<m_specPara.dblPassBWMin[6]) 
		{
			m_specPara.dblPassBWMin[6]=pstChannelParaSummerize[i].dblSeventhPassBWMin;
		}
		// First Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(28)),_variant_t(strText));
		strLine += strText + ",";
		
		// Second Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(29)),_variant_t(strText));
		strLine += strText + ",";
		
		// Third Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(30)),_variant_t(strText));
		strLine += strText + ",";
		
		// Fourth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFourthPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(31)),_variant_t(strText));
		strLine += strText + ",";
		
		// Fifth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFifthPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(32)),_variant_t(strText));
		strLine += strText + ",";
		
		// Sixth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSixthPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(33)),_variant_t(strText));
		strLine += strText + ",";
		
		// Seventh Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSeventhPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(34)),_variant_t(strText));
		strLine += strText + ",";
		
		// first port iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstPortISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(35)),_variant_t(strText));
		strLine += strText + ",";
		
		// second port iso 
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondPortISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(36)),_variant_t(strText));
		strLine += strText + ",";
		
		// first port stopband 
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstStopband);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(37)),_variant_t(strText));
		strLine += strText + ",";
		strText.Format("%.3f",m_dblWDL);
		//	rgMyRge.SetItem(_variant_t((long) (21)),_variant_t((long)(38)),_variant_t(strText));		
		strLine += strText + "\n";
		strrepw[i+3]=strLine;	
		//		if (0 == nWriteLineIndex)
		//		{
		//			caTemp.Add(strLine);
		//		}
		//		else if (0 == nReplayIndex)
		//		{
		//			caTemp.InsertAt(nWriteLineIndex+1+i, strLine);
		//		}
		//		else
		//		{
		//			caTemp.SetAt(nReplayIndex-1+i, strLine);
		//		}
	}
	
	//	caTemp.RemoveAll();
	
	
	
	
	
	
	strLine.Empty();
	strText.Format("%.3f",m_InitPara.dblISO_First_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblISO_Second_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblISO_Third_band);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblISO_Fourth_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblISO_Fifth_band);
	strLine += strText + ",";		
	strText.Format("%.3f",m_InitPara.dblISO_Sixth_band);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblCrossTalk_First_band);
	strLine += strText + ",";		
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Second_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Third_band);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Fourth_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Fifth_band);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Sixth_band);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblFirstPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblSecondPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblThirdPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblFourthPassband);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblFifthPassband);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblSixthPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblSeventhPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblFirstPassband);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblSecondPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblThirdPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblFourthPassband);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblFifthPassband);
	strLine += strText + ",";		
	
	strText.Format("%.3f",m_InitPara.dblSixthPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblSeventhPassband);
	strLine += strText + ",";
	
	
	strText.Format("%.3f",m_InitPara.dblPortISO_First_band);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblPortISO_Second_band);
	strLine += strText + ",";	
	strText.Format("%.3f",m_InitPara.dblFirststopband);
	strLine += strText + "\n";	
	strrepw[2].Format(",Max.,Min.,(dB),(dB),(dB),Min.,Max.,GHz,%s",strLine);
	strrepw[5]="Port1\n";
	strrepw[6]=	strcfginfo[1]+"\n";
	strLine.Empty();	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_First_band);
	strLine += strText + ",";
	//	rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Second_band);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Third_band);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Fourth_band);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Fifth_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Sixth_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblISO_First_band);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblISO_Second_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblISO_Third_band);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblISO_Fourth_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblISO_Fifth_band);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblISO_Sixth_band);
	strLine += strText + ",";
	
	strText.Format("%.1f_half",m_InitPara.dblFirstPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblFirstPassband);
	strLine += strText + ",";	
	
	strText.Format("%.1f_half",m_InitPara.dblSecondPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblSecondPassband);
	strLine += strText + ",";	
	
	strText.Format("%.1f_half",m_InitPara.dblThirdPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblThirdPassband);
	strLine += strText + ",";	
	
	strText.Format("%.1f_half",m_InitPara.dblFourthPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblFourthPassband);
	strLine += strText + ",";	
	
	strText.Format("%.1f_half",m_InitPara.dblFifthPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblFifthPassband);
	strLine += strText + ",";	
	
	strText.Format("%.1f_half",m_InitPara.dblSixthPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblSixthPassband);
	strLine += strText + ",";	
	
	strText.Format("%.1f_half",m_InitPara.dblSeventhPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblSeventhPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblFirstPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblSecondPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblThirdPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblFourthPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblFifthPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblSixthPassband);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblSeventhPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblFirststopband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblPortISO_First_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblPortISO_Second_band);
	strLine += strText + "\n";	
	strrepw[7].Format("(GHz),(GHz),(dB),(dB),(dB),(dB),%s",strLine);
	
	//spec check -0
	
	//	strText.Format("PortCount,%d,spec:,",file_output->info_channel.index);
	//	strrepw[0]=	strText;
	/*
	if (!m_bsigle)
	{
	if (pMainWnd->m_bspeccheck)
	{
	
	  bool btype=FALSE;
	  bool bparacheck=FALSE;
	  CString  strtemp;
	  m_bchoose=FALSE;
	  nworkspec=0;
	  nchoosespecindex=0;
	  m_strspecinfo[nworkspec].Empty();	
	  if (m_specPara.num_fiber>2)
	  {
	  strtemp="四线产品，";
	  }
	  else
	  {
	  strtemp="双线产品，";
	  }
	  
		m_strspecinfo[nworkspec]+=strtemp;	
		if (m_specPara.fiber_common_special>0)
		{
		
		  m_strspecinfo[nworkspec]+="特殊光纤,";
		  
			}
			else
			{
			m_strspecinfo[nworkspec]+="普通光纤,";
			}
			
			  strspecname[nworkspec]=m_specPara.chrFilename;
			  nworkspec++;
			  //index=1,为本身spec预留
			  nworkspec++;
			  for (int nspec=0;nspec<m_nspecsum;nspec++)
			  {
			  btype=FALSE;
			  bparacheck=FALSE;
			  
				if (fabs(m_specPara.inputFSR-m_specgroup[nspec].inputFSR)<0.1) 
				{
				if (fabs(m_specPara.start_freq-m_specgroup[nspec].start_freq)<0.1) 
				{
				if (m_specPara.num_fiber>=m_specgroup[nspec].num_fiber) 
				{
				
				  if (m_specPara.fiber_common_special>=m_specgroup[nspec].fiber_common_special) 
				  {	
				  
					btype=TRUE;
					
					  }
					  
						}
						
						  }
						  }
						  //type check over
						  if (btype)
						  {
						  if (m_specPara.dblIL>m_specgroup[nspec].dblIL)
						  {
						  break;
						  }
						  if (m_specPara.dblUniforminty>m_specgroup[nspec].dblUniforminty)
						  {
						  break;
						  }
						  if (m_specPara.dblPDL>m_specgroup[nspec].dblPDL)
						  {
						  break;
						  }
						  if (m_specPara.dblRipple>m_specgroup[nspec].dblRipple)
						  {
						  break;
						  }
						  if (m_specPara.dblMinShift<m_specgroup[nspec].dblMinShift)
						  {
						  break;
						  }
						  if (m_specPara.dblMaxShift>m_specgroup[nspec].dblMaxShift)
						  {
						  break;
						  }
						  if (m_specPara.dblFSR>m_specgroup[nspec].dblFSR)
						  {
						  break;
						  }
						  bparacheck=TRUE;
						  for (int n=0;n<6;n++)
						  {
						  if (m_specgroup[nspec].dblAdjISO[n]>0.1) 
						  {
						  if (m_specPara.dblAdjISO[n]<m_specgroup[nspec].dblAdjISO[n])
						  {
						  bparacheck=FALSE;
						  break;
						  }
						  }
						  
							
							  }
							  for ( n=0;n<6;n++)
							  {
							  
								if (m_specgroup[nspec].dblCrossTalkMin[n]>0.1) 
								{
								if (m_specPara.dblCrossTalkMin[n]<m_specgroup[nspec].dblCrossTalkMin[n])
								{
								bparacheck=FALSE;
								break;
								}
								}
								
								  }
								  for ( n=0;n<7;n++)
								  {
								  
									if (m_specgroup[nspec].dblPassBWMin[n]>0.1) 
									{
									if (n<3) 
									{
									if (m_specPara.dblPassBWMin[n]<m_specgroup[nspec].dblPassBWMin[n])
									{
									bparacheck=FALSE;
									break;
									}
									}
									else
									{
									if (m_specPara.dblPassBWMin[n]>m_specgroup[nspec].dblPassBWMin[n])
									{
									bparacheck=FALSE;
									break;
									}
									
									  }
									  
										}
										if (m_specgroup[nspec].dblPassBWMin_half[n]>0.1) 
										{
										if (n<3) 
										{
										if (m_specPara.dblPassBWMin_half[n]<m_specgroup[nspec].dblPassBWMin_half[n])
										{
										bparacheck=FALSE;
										break;
										}
										}
										else
										{
										if (m_specPara.dblPassBWMin_half[n]>m_specgroup[nspec].dblPassBWMin_half[n])
										{
										bparacheck=FALSE;
										break;
										}
										
										  }
										  }
										  
											}
											}
											//para check over
											if (bparacheck)
											{
											m_strspecinfo[nworkspec].Empty();
											if (m_specPara.num_fiber>m_specgroup[nspec].num_fiber)
											{
											
											  strtemp="双线产品，";
											  m_strspecinfo[nworkspec]+=strtemp;
											  }
											  if (m_specPara.fiber_common_special>m_specgroup[nspec].fiber_common_special)
											  {
											  
												
												  m_strspecinfo[nworkspec]+="普通光纤,";
												  }
												  //				if (m_specPara.type_new_old>m_specgroup[nspec].type_new_old)
												  //				{
												  //					
												  //					m_strspecinfo[nworkspec]+="老工艺,";
												  //				}
												  if (0==strcmp(m_specPara.chrFilename,m_specgroup[nspec].chrFilename)) 
												  {
												  strspecname[1]=m_specgroup[nspec].chrFilename;
												  }
												  else
												  {
												  strspecname[nworkspec]=m_specgroup[nspec].chrFilename;
												  nworkspec++;
												  }				
												  }
												  }
												  if (!m_bchoose)
												  {
												  specchoose *pDlg= new specchoose;
												  pDlg->SetOperDlg(this);
												  
													pDlg->DoModal();
													m_bchoose=true;
													}
													strrepw[0]+=strspecname[nchoosespecindex].Left(strspecname[nchoosespecindex].GetLength()-4)+"\n";
													}
													else
													{
													strrepw[0]+="\n";
													}
													}
													else
													{
													strrepw[0]+="\n";
													}
*/
		strrepw[0]+="\n";
		//--1
		if (g_basicobj.IsTheFileExist(m_strSWSReportFile))
		{
			//	UINT nRet = MessageBox("文件存在，是否覆盖？", "提示", MB_OK|MB_OKCANCEL);
			//	if ( nRet == IDOK)
			//	{ 
			//		// 保存对话框
			//	}
			//	else
			//	{
			CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
			CFileFind   find; 
			int   resultindex=find.FindFile( m_strSWSReportFile); 
			
			// 取消
			CString strnewfile,strnewfile1;
			int nfile=1;
			while (resultindex!=0)
			{
				strnewfile.Format("%s_%d.csv",m_strSWSReportFile.Left(m_strSWSReportFile.GetLength()-4),nfile);
				//strnewfile=m_strScanFileName.Left(m_strScanFileName.GetLength()-4)+"_1.txt";
				resultindex=find.FindFile(strnewfile);
				nfile++;
			}			
			if (!CopyFile(m_strSWSReportFile,strnewfile,FALSE))
			{
				pMainWnd->m_plogDlg->LogInfo("重命名测试文件失败！",COLOR_RED);
				
			}	
			//	}
		}


		CStdioFile strrepflie(m_strSWSReportFile,CFile::modeCreate|CFile::modeWrite|CFile::typeText);
		for (int nw=0;nw<8;nw++)
		{
			strrepflie.WriteString(strrepw[nw]);
		}
		if (m_InitPara.dwTotalChannel<2) 
		{
			int nw = 0;
			for (nw=0;nw<caTemp.GetSize();nw++) 
			{
				
				strrepflie.WriteString(caTemp.GetAt(nw));
				
				
			}
		}
		else
		{
			int nw = 0;
			for (nw=0;nw<caTemp.GetSize();nw++) 
			{
				if (nw%2==0)
				{
					strrepflie.WriteString(caTemp.GetAt(nw));
				}
				
			}
			strrepflie.WriteString("port2\n");
			for (nw=0;nw<caTemp.GetSize();nw++) 
			{
				if (nw%2==1)
				{
					strrepflie.WriteString(caTemp.GetAt(nw));
				}
				
			}
		}
		strrepflie.Close();
		caTemp.RemoveAll();
}
void CDataHandleDlg::ShowInfoToListBox(CString strMsg)
{
	m_ctrlList.AddString(strMsg);
	m_ctrlList.SendMessage(WM_VSCROLL,SB_PAGEDOWN,0);
}

void CDataHandleDlg::fnSaveSummerize(PChSummerize pstChannelParaSummerize)
{
	CString strText, strLine;
	CString strSummerizeFile; ;
	CStdioFile filecsv;
	CStringArray caTemp;
	int nIndex = 0;
	int nWriteLineIndex = 0, nReplayIndex = 0;
	
	for (DWORD i = 0 ; i < file_output->info_channel.index; i++)
	{
		strLine.Empty();
		strLine.Format("%s,%s,%s,", pstChannelParaSummerize[i].pchSN,
			pstChannelParaSummerize[i].pchWorkStation,
			pstChannelParaSummerize[i].pchTemper);
		
		// MAXIL
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMaxIL);
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(3)),_variant_t(strText));		
		strLine += strText + ",";
		
		// MINIL
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMinIL);		
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(4)),_variant_t(strText));
		strLine += strText + ",";
		
		// Uniforminty
		strText.Format("%.3f",pstChannelParaSummerize[i].dblUniforminty);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(5)),_variant_t(strText));
		strLine += strText + ",";
		
		// PDL
		strText.Format("%.3f",pstChannelParaSummerize[i].dblPDL);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(6)),_variant_t(strText));
		strLine += strText + ",";
		
		// Ripple
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMaxRipple);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(7)),_variant_t(strText));
		strLine += strText + ",";
		
		if (fabs(pstChannelParaSummerize[i].dblMaxShift)>fabs(pstChannelParaSummerize[i].dblMinShift)) 
		{
			strText.Format("%.3f",fabs(pstChannelParaSummerize[i].dblMaxShift));	
			rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(8)),_variant_t(strText));
			strLine += strText + ",";
		}
		else
		{
           	// Min Shift
			strText.Format("%.3f",fabs(pstChannelParaSummerize[i].dblMinShift));	
			rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(8)),_variant_t(strText));
			strLine += strText + ",";
		}
		
		
		
		
		// First Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstAdjISO);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(9)),_variant_t(strText));
		strLine += strText + ",";
		
		// Second Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondAdjISO);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(10)),_variant_t(strText));
		strLine += strText + ",";
		
		// Third Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdAdjISO);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(11)),_variant_t(strText));
		strLine += strText + ",";
		
		// Fourth Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFourthAdjISO);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(12)),_variant_t(strText));
		strLine += strText + ",";
		
		// Fifth Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFifthAdjISO);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(13)),_variant_t(strText));
		strLine += strText + ",";
		
		// Sixth Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSixthAdjISO);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(14)),_variant_t(strText));
		strLine += strText + ",";
		
		// First Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstCrossTalkMin);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(15)),_variant_t(strText));
		strLine += strText + ",";
		
		// Second Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondCrossTalkMin);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(16)),_variant_t(strText));
		strLine += strText + ",";
		
		// Third Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdCrossTalkMin);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(17)),_variant_t(strText));
		strLine += strText + ",";
		
		// Fourth Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFourthCrossTalkMin);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(18)),_variant_t(strText));
		strLine += strText + ",";
		
		// Fifth Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFifthCrossTalkMin);	
		rgMyRge.SetItem(_variant_t((long)(21+i)),_variant_t((long)(19)),_variant_t(strText));
		strLine += strText + ",";
		
		// Sixth Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSixthCrossTalkMin);	
		rgMyRge.SetItem(_variant_t((long)(21+i)),_variant_t((long)(20)),_variant_t(strText));
		strLine += strText + ",";
		
		// First Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstPassBWMin_half);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(21)),_variant_t(strText));
		strLine += strText + ",";
		
		// Second Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondPassBWMin_half);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(22)),_variant_t(strText));
		strLine += strText + ",";
		
		// Third Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdPassBWMin_half);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(23)),_variant_t(strText));
		strLine += strText + ",";
		
		// Fourth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFourthPassBWMin_half);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(24)),_variant_t(strText));
		strLine += strText + ",";
		
		// Fifth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFifthPassBWMin_half);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(25)),_variant_t(strText));
		strLine += strText + "\n";
		
		// Sixth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSixthPassBWMin_half);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(26)),_variant_t(strText));
		strLine += strText + "\n";
		
		// Seventh Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSeventhPassBWMin_half);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(27)),_variant_t(strText));
		strLine += strText + "\n";
		
		// First Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstPassBWMin);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(28)),_variant_t(strText));
		strLine += strText + ",";
		
		// Second Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondPassBWMin);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(29)),_variant_t(strText));
		strLine += strText + ",";
		
		// Third Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdPassBWMin);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(30)),_variant_t(strText));
		strLine += strText + ",";
		
		// Fourth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFourthPassBWMin);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(31)),_variant_t(strText));
		strLine += strText + ",";
		
		// Fifth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFifthPassBWMin);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(32)),_variant_t(strText));
		strLine += strText + "\n";
		
		// Sixth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSixthPassBWMin);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(33)),_variant_t(strText));
		strLine += strText + "\n";
		
		// Seventh Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSeventhPassBWMin);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(34)),_variant_t(strText));
		strLine += strText + "\n";
		
		// first port iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstPortISO);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(35)),_variant_t(strText));
		strLine += strText + "\n";
		
		// second port iso 
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondPortISO);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(36)),_variant_t(strText));
		strLine += strText + "\n";
		
		// first port stopband 
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstStopband);	
		rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(37)),_variant_t(strText));
		strLine += strText + "\n";
		
		if (0 == nWriteLineIndex)
		{
			caTemp.Add(strLine);
		}
		else if (0 == nReplayIndex)
		{
			caTemp.InsertAt(nWriteLineIndex+1+i, strLine);
		}
		else
		{
			caTemp.SetAt(nReplayIndex-1+i, strLine);
		}
	}
	strText.Format("%.3f",m_dblWDL);
	rgMyRge.SetItem(_variant_t((long) (21)),_variant_t((long)(38)),_variant_t(strText));		
	strLine += strText + ",";
	caTemp.RemoveAll();
	int ifirst=8;
	
	for (int ir=0;ir<2;ir++)
	{
		if (ir==0)
		{
			ifirst=8;
		}
		else
		{
			ifirst=44;
		}
		
		strText.Format("%.3f",m_InitPara.dblCrossTalk_First_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblCrossTalk_Second_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+1)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblCrossTalk_Third_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+2)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblCrossTalk_Fourth_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+3)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblCrossTalk_Fifth_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+4)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblCrossTalk_Sixth_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+5)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblISO_First_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+6)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblISO_Second_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+7)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblISO_Third_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+8)),_variant_t(strText));		
		strText.Format("%.3f",m_InitPara.dblISO_Fourth_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+9)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblISO_Fifth_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+10)),_variant_t(strText));		
		strText.Format("%.3f",m_InitPara.dblISO_Sixth_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+11)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblFirstPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+12)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblSecondPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+13)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblThirdPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+14)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblFourthPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+15)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblFifthPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+16)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblSixthPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+17)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblSeventhPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+18)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblFirstPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+19)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblSecondPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+20)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblThirdPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+21)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblFourthPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+22)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblFifthPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+23)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblSixthPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+24)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblSeventhPassband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+25)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblFirststopband);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+26)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblPortISO_First_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+27)),_variant_t(strText));		
		
		strText.Format("%.3f",m_InitPara.dblPortISO_Second_band);
		rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst+28)),_variant_t(strText));		
		
		
	}
	
	strText.Format("%.3f",m_InitPara.dblISO_First_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(9)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblISO_Second_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(10)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblISO_Third_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(11)),_variant_t(strText));		
	strText.Format("%.3f",m_InitPara.dblISO_Fourth_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(12)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblISO_Fifth_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(13)),_variant_t(strText));		
	strText.Format("%.3f",m_InitPara.dblISO_Sixth_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(14)),_variant_t(strText));		
	strText.Format("%.3f",m_InitPara.dblCrossTalk_First_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(15)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Second_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(16)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Third_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(17)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Fourth_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(18)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Fifth_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(19)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Sixth_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(20)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblFirstPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(21)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblSecondPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(22)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblThirdPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(23)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblFourthPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(24)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblFifthPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(25)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblSixthPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(26)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblSeventhPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(27)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblFirstPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(28)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblSecondPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(29)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblThirdPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(30)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblFourthPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(31)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblFifthPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(32)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblSixthPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(33)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblSeventhPassband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(34)),_variant_t(strText));		
	
	
	strText.Format("%.3f",m_InitPara.dblPortISO_First_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(35)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblPortISO_Second_band);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(36)),_variant_t(strText));		
	strText.Format("%.3f",m_InitPara.dblFirststopband);
	rgMyRge.SetItem(_variant_t((long) (20)),_variant_t((long)(37)),_variant_t(strText));
	
	
}
int CDataHandleDlg::Checkdoubletest()
{
	
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	PChSummerize pstChannelParaSummerize = NULL;
	int nPortCount;
	CString strMsg,strtemp;
	int btestok=0;
	try
	{
		
		
		CString strwantstr;
		CStdioFile strrepfile(m_strSWSReportFile,CFile::modeRead|CFile::typeText);
		strrepfile.ReadString(strtemp);
		AfxExtractSubString(strwantstr,strtemp,1,',');
		nPortCount = atoi(strwantstr);
		strrepfile.ReadString(strtemp);
		strrepfile.ReadString(strtemp);			
		
		
		Range range;
		CString strItemName;
		if (m_pStepShow->b1x4flag)
		{
			strrepfile.ReadString(m_strrepvalue[0]); 
			strrepfile.ReadString(m_strrepvalue[1]);
			strrepfile.ReadString(m_strrepvalue[2]); 
			strrepfile.ReadString(m_strrepvalue[3]);
			pstChannelParaSummerize = new STChSummerize[nPortCount];
			ZeroMemory(pstChannelParaSummerize, nPortCount*sizeof(STChSummerize));
			
			if(!GetTestDataFromExcel1X4(pstChannelParaSummerize,nPortCount))
			{
				throw "从Excle模板中获得导表数据错误";
			}
		}
		else
		{
			strrepfile.ReadString(m_strrepvalue[0]); 
			strrepfile.ReadString(m_strrepvalue[1]);
			pstChannelParaSummerize = new STChSummerize[100];
			ZeroMemory(pstChannelParaSummerize, 100*sizeof(STChSummerize));
			
			if(!GetTestDataFromExcel(pstChannelParaSummerize,nPortCount))
			{
				throw "从Excle模板中获得导表数据错误";
			}
			if (pMainWnd->m_bAllCH)
			{
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				for (int nread=0;nread<48;nread++)
				{
					strrepfile.ReadString(m_strrepvalue[49-nread]); 
					Sleep(50);
				}
				strrepfile.ReadString(strtemp);
				int nread = 0;
				for (nread=0;nread<48;nread++)
				{
					Sleep(50);
					strrepfile.ReadString(m_strrepvalue[97-nread]); 
				}
				if(!GetTestDataFromExcelCH(pstChannelParaSummerize,98))
				{
					throw "从Excle模板中获得导表数据错误";
				}
			}
		}
		
		strrepfile.Close();
		
		ShowInfoToListBox("获得导表数据成功");
		
		
		
		if (m_pStepShow->nPortCount>2)
		{
			if (m_pStepShow->nPortCount>4) 
			{
				if (!m_bmux)
				{
					m_pStepShow->nstart=0;
					m_pStepShow->nstop=4;
				}
				else
				{
					m_pStepShow->nstart=4;
					m_pStepShow->nstop=8;
				}
				
			}
			else
			{
				if (m_pStepShow->b1x4flag)
				{
					m_pStepShow->nstart=0;
					m_pStepShow->nstop=m_pStepShow->nPortCount;
				}
				else
				{
					if (!m_bmux)
					{
						m_pStepShow->nstart=0;
						m_pStepShow->nstop=2;
					}
					else
					{
						m_pStepShow->nstart=2;
						m_pStepShow->nstop=4;
					}
					if (pMainWnd->m_bAllCH)
					{
						if (!m_bmux)
						{
							m_pStepShow->nstart=0;
							m_pStepShow->nstop=98;
						}
						else
						{
							m_pStepShow->nstart=98;
							m_pStepShow->nstop=196;
						}
					}
				}
				
			}
			
		}
		else
		{
			m_pStepShow->nstart=0;
			m_pStepShow->nstop=m_pStepShow->nPortCount;
			if (pMainWnd->m_bAllCH) 
			{
				m_pStepShow->nstop=m_pStepShow->nPortCount+96;
			}
		}
		int nstart=m_pStepShow->nstart;
		
		//ISO
		CString strBandWidthname[6];
		strBandWidthname[0].Format("%.3f_50G",m_InitPara.dblISO_First_band);
		strBandWidthname[1].Format("%.3f_100G",m_InitPara.dblISO_First_band);
		strBandWidthname[2].Format("%.3f",m_InitPara.dblISO_First_band);
		strBandWidthname[3].Format("%.3f_50G",m_InitPara.dblISO_Second_band);
		strBandWidthname[4].Format("%.3f_100G",m_InitPara.dblISO_Second_band);
		strBandWidthname[5].Format("%.3f",m_InitPara.dblISO_Second_band);
		//获得Excel导表数据后复制给定义的数据结构体
		//for (int i=0;i<m_pStepShow->nPortCount;i++)
		for (int i=nstart;i<m_pStepShow->nstop;i++)
		{
			// m_pStepShow->stData.nParamCount.
			
			for(int j=0;j<m_pStepShow->stData[i].nParamCount;j++)
			{
				if (m_pStepShow->stData[i].stParamDef[j].strName == "Adj_Iso")
				{
					if (m_pStepShow->b1x4flag)
					{
						
						if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[0]))
						{
							if (pstChannelParaSummerize[i-nstart].dblFirstAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFirstAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblFirstAdjISO>m_InitPara.dblISO_First_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
								
								//ShowInfoToListBox("测试First_band 50G的Isolation不在合格范围内");
							}
							//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstAdjISO;
							
						}
						else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[1]))
						{
							if (pstChannelParaSummerize[i-nstart].dblSecondAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblSecondAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblSecondAdjISO>m_InitPara.dblISO_Second_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
								//ShowInfoToListBox("测试First_band 100G的Isolation不在合格范围内");
							}
							//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondAdjISO;
						}
						else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[2]))
						{
							if (pstChannelParaSummerize[i-nstart].dblThirdAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblThirdAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//ShowInfoToListBox("测试First_band 的Isolation不在合格范围内");
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblThirdAdjISO>m_InitPara.dblISO_Third_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
							}
							//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdAdjISO;
						}
						else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[3]))
						{
							if (pstChannelParaSummerize[i-nstart].dblFourthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFourthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//ShowInfoToListBox("测试Second_band 50G的Isolation不在合格范围内");
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblFourthAdjISO>m_InitPara.dblISO_Fourth_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
							}
							//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthAdjISO;
						}
						else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[4]))
						{
							if (pstChannelParaSummerize[i-nstart].dblFifthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFifthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//ShowInfoToListBox("测试Second_band 100G的Isolation不在合格范围内");
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblFifthAdjISO>m_InitPara.dblISO_Fifth_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
							}
							//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthAdjISO;
						}
						else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[5]))
						{
							if (pstChannelParaSummerize[i-nstart].dblSixthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblSixthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//ShowInfoToListBox("测试Second_band 的Isolation不在合格范围内");
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblSixthAdjISO>m_InitPara.dblISO_Sixth_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
							}
							//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthAdjISO;
						}
						
						
							}
							else
							{
								if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_First_band)< 0.001 ) 
								{
									if (pstChannelParaSummerize[i-nstart].dblFirstAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblFirstAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										//ShowInfoToListBox("测试+/- 4G的Isolation不在合格范围内");
										if (btestok!=2) 
										{
											if (pstChannelParaSummerize[i-nstart].dblFirstAdjISO>m_InitPara.dblISO_First_band_Value) 
											{
												btestok=1;
											}
											else
											{
												btestok=2;
												
											}
										}
									}
									//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstAdjISO;
								}
								else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Second_band)< 0.001)
								{
									if (pstChannelParaSummerize[i-nstart].dblSecondAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblSecondAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										//ShowInfoToListBox("测试+/-6.25G的Isolation不在合格范围内");
										if (btestok!=2) 
										{
											if (pstChannelParaSummerize[i-nstart].dblSecondAdjISO>m_InitPara.dblISO_Second_band_Value) 
											{
												btestok=1;
											}
											else
											{
												btestok=2;
												
											}
										}
									}
									//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondAdjISO;
								}
								else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Third_band)< 0.001)
								{
									if (pstChannelParaSummerize[i-nstart].dblThirdAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblThirdAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										//	ShowInfoToListBox("测试+/-8G的Isolation不在合格范围内");
										if (btestok!=2) 
										{
											if (pstChannelParaSummerize[i-nstart].dblThirdAdjISO>m_InitPara.dblISO_Third_band_Value) 
											{
												btestok=1;
											}
											else
											{
												btestok=2;
												
											}
										}
									}
									//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdAdjISO;
								}
								else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Fourth_band)< 0.001)
								{
									if (pstChannelParaSummerize[i-nstart].dblFourthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblFourthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										//	ShowInfoToListBox("测试+/-10G的Isolation不在合格范围内");
										if (btestok!=2) 
										{
											if (pstChannelParaSummerize[i-nstart].dblFourthAdjISO>m_InitPara.dblISO_Fourth_band_Value) 
											{
												btestok=1;
											}
											else
											{
												btestok=2;
												
											}
										}
									}
									//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthAdjISO;
								}
								else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Fifth_band)< 0.001)
								{
									if (pstChannelParaSummerize[i-nstart].dblFifthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblFifthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										//ShowInfoToListBox("测试+/-12.5G的Isolation不在合格范围内");
										if (btestok!=2) 
										{
											if (pstChannelParaSummerize[i-nstart].dblFifthAdjISO>m_InitPara.dblISO_Fifth_band_Value) 
											{
												btestok=1;
											}
											else
											{
												btestok=2;
												
											}
										}
									}
									//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthAdjISO;
								}
								else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Sixth_band)< 0.001)
								{
									if (pstChannelParaSummerize[i-nstart].dblSixthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblSixthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										//ShowInfoToListBox("测试+/-17G的Isolation不在合格范围内");
										if (btestok!=2) 
										{
											if (pstChannelParaSummerize[i-nstart].dblSixthAdjISO>m_InitPara.dblISO_Sixth_band_Value) 
											{
												btestok=1;
											}
											else
											{
												btestok=2;
												
											}
										}
									}
									//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthAdjISO;
								}
							}
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Crosstalk")
				{
					if (m_pStepShow->b1x4flag)
					{
						if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_First_band)< 0.001 ) 
						{
							if (pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//ShowInfoToListBox("测试+/- 4G的Isolation不在合格范围内");
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin>m_InitPara.dblCrossTalk_First_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
							}
							//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin;
						}
					}
					else
					{
						if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_First_band)< 0.001 ) 
						{
							if (pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//ShowInfoToListBox("测试+/-10 CrossTalk");
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin>m_InitPara.dblCrossTalk_First_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
							}
							//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Second_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblSecondCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblSecondCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//	ShowInfoToListBox("测试+/-12.5G的CrossTalk不在合格范围内");
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblSecondCrossTalkMin>m_InitPara.dblCrossTalk_Second_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
							}
							//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Third_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblThirdCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblThirdCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//	ShowInfoToListBox("测试+/-15G的CrossTalk不在合格范围内");
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblThirdCrossTalkMin>m_InitPara.dblCrossTalk_Third_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
							}
							//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Fourth_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblFourthCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFourthCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//	ShowInfoToListBox("测试+/-20G的CrossTalk不在合格范围内");
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblFourthCrossTalkMin>m_InitPara.dblCrossTalk_Fourth_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
							}
							//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Fifth_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblFifthCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFifthCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//ShowInfoToListBox("测试+/-25G的CrossTalk不在合格范围内");
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblFifthCrossTalkMin>m_InitPara.dblCrossTalk_Fifth_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
							}
							//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Sixth_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblSixthCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblSixthCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//	ShowInfoToListBox("测试+/-30G的CrossTalk不在合格范围内");
								if (btestok!=2) 
								{
									if (pstChannelParaSummerize[i-nstart].dblSixthCrossTalkMin>m_InitPara.dblCrossTalk_Sixth_band_Value) 
									{
										btestok=1;
									}
									else
									{
										btestok=2;
										
									}
								}
							}
							//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthCrossTalkMin;
						}
					}
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Passband")
				{
					if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFirstPassband)< 0.001 ) 
					{
						if (pstChannelParaSummerize[i-nstart].dblFirstPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFirstPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//ShowInfoToListBox("测试+/- 0.5的Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblFirstPassBWMin>m_InitPara.dblFirstPassband_Value) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSecondPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSecondPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSecondPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/-1的Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblSecondPassBWMin>m_InitPara.dblSecondPassband_Value) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblThirdPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblThirdPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblThirdPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//ShowInfoToListBox("测试+/-3的Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblThirdPassBWMin>m_InitPara.dblThirdPassband_Value) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFourthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFourthPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFourthPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/-10的Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblFourthPassBWMin>m_InitPara.dblFourthPassband_Value) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFifthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFifthPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFifthPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/-17.5的Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblFifthPassBWMin>m_InitPara.dblFifthPassband_Value) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSixthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSixthPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSixthPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/-20的Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblSixthPassBWMin>m_InitPara.dblSixthPassband_Value) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSeventhPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/-25的Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin>m_InitPara.dblSeventhPassband_Value) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin;
					}	  
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Half_Clean_Passband")
				{
					if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFirstPassband)< 0.001 ) 
					{
						if (pstChannelParaSummerize[i-nstart].dblFirstPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFirstPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//ShowInfoToListBox("测试+/- 0.5的Half_Clean_Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblFirstPassBWMin_half>m_InitPara.dblFirstPassband_Value_half) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSecondPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSecondPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSecondPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/-1的Half_Clean_Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblSecondPassBWMin_half>m_InitPara.dblSecondPassband_Value_half) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblThirdPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblThirdPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblThirdPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/-3的Half_Clean_Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblThirdPassBWMin_half>m_InitPara.dblThirdPassband_Value_half) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFourthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFourthPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFourthPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/-10的Half_Clean_Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblFourthPassBWMin_half>m_InitPara.dblFourthPassband_Value_half) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFifthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFifthPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFifthPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//ShowInfoToListBox("测试+/-17.5的Half_Clean_Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblFifthPassBWMin_half>m_InitPara.dblFifthPassband_Value_half) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSixthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSixthPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSixthPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/-20的Half_Clean_Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblSixthPassBWMin_half>m_InitPara.dblSixthPassband_Value_half) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSeventhPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/-25G的Half_Clean_Pass_BW不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin_half>m_InitPara.dblSeventhPassband_Value_half) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin_half;
					}	  
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Isolation")
				{
					if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblPortISO_First_band)< 0.001 ) 
					{
						if (pstChannelParaSummerize[i-nstart].dblFirstPortISO > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFirstPortISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/- 12.5G的PORT Isolation不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblFirstPortISO>m_InitPara.dblPortISO_First_band_Value) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstPortISO;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblPortISO_Second_band)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSecondPortISO > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSecondPortISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/-15G的PORT Isolation不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblSecondPortISO>m_InitPara.dblPortISO_Second_band_Value) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondPortISO;
					}				
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Stopband")
				{
					if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFirststopband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFirstStopband > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFirstStopband < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							//	ShowInfoToListBox("测试+/-12.5G的StopBand不在合格范围内");
							if (btestok!=2) 
							{
								if (pstChannelParaSummerize[i-nstart].dblFirstStopband>m_InitPara.dblFirststopband_Value) 
								{
									btestok=1;
								}
								else
								{
									btestok=2;
									
								}
							}
						}
						//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstStopband;
					}	  
					
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "MinShift")
				{
					if (pstChannelParaSummerize[i-nstart].dblMinShift > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblMinShift < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						//	ShowInfoToListBox("测试通道Shift不在合格范围内");
						if (btestok!=2) 
						{
							if (pstChannelParaSummerize[i-nstart].dblMinShift>m_InitPara.MinShift_Value) 
							{
								btestok=1;
							}
							else
							{
								btestok=2;
								
							}
						}
					}
					//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMinShift;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Shift")
				{
					if (pstChannelParaSummerize[i-nstart].dblMaxShift > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblMaxShift < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						//	ShowInfoToListBox("测试通道Shift不在合格范围内");
						if (btestok!=2) 
						{
							if (pstChannelParaSummerize[i-nstart].dblMaxShift<m_InitPara.MaxShift_Value) 
							{
								btestok=1;
							}
							else
							{
								btestok=2;
								
							}
						}
					}
					//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMaxShift;
				}
				
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Uniformity")
				{
					if (pstChannelParaSummerize[i-nstart].dblUniforminty > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblUniforminty < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						//	ShowInfoToListBox("测试通道Uniform不在合格范围内");
						if (btestok!=2) 
						{
							if (pstChannelParaSummerize[i-nstart].dblUniforminty<m_InitPara.Uniformity_Value) 
							{
								btestok=1;
							}
							else
							{
								btestok=2;
								
							}
						}
					}
					//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblUniforminty;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Ripple")
				{
					if ( pstChannelParaSummerize[i-nstart].dblMaxRipple > m_pStepShow->stData[i].stParamDef[j].dbMax
						||  pstChannelParaSummerize[i-nstart].dblMaxRipple < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						//	ShowInfoToListBox("测试通道Ripple不在合格范围内");
						if (btestok!=2) 
						{
							if (pstChannelParaSummerize[i-nstart].dblMaxRipple<m_InitPara.Ripple_Value) 
							{
								btestok=1;
							}
							else
							{
								btestok=2;
								
							}
						}
					}
					//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMaxRipple;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "PDL")
				{
					if (pstChannelParaSummerize[i-nstart].dblPDL > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblPDL < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						//	ShowInfoToListBox("测试通道PDL不在合格范围内");
						if (btestok!=2) 
						{
							if (pstChannelParaSummerize[i-nstart].dblPDL<m_InitPara.PDL_Value) 
							{
								btestok=1;
							}
							else
							{
								btestok=2;
								
							}
						}
					}
					//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblPDL;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "MaxIL")
				{
					if (pstChannelParaSummerize[i-nstart].dblMaxIL > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblMaxIL < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						//	ShowInfoToListBox("测试通道最大差损不在合格范围内");
						if (btestok!=2) 
						{
							if (pstChannelParaSummerize[i-nstart].dblMaxIL<m_InitPara.MaxIL_Value) 
							{
								btestok=1;
							}
							else
							{
								btestok=2;
								
							}
						}
					}
					//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMaxIL;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "MinIL")
				{
					if (pstChannelParaSummerize[i-nstart].dblMinIL > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblMinIL < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						//		ShowInfoToListBox("测试通道最小差损不在合格范围内");
						if (btestok!=2) 
						{
							if (pstChannelParaSummerize[i-nstart].dblMinIL>m_InitPara.MaxIL_Value) 
							{
								btestok=1;
							}
							else
							{
								btestok=2;
								
							}
						}
					}
					//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMinIL;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "WDL")
				{
					if (pstChannelParaSummerize[0].dblWDL > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[0].dblWDL < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						//	ShowInfoToListBox("测试通道WDL不在合格范围内");
						if (btestok!=2) 
						{
							if (pstChannelParaSummerize[i-nstart].dblWDL<m_InitPara.WDL_Value) 
							{
								btestok=1;
							}
							else
							{
								btestok=2;
								
							}
						}
					}
					//	m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[0].dblWDL;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "TDL")
				{
					
					m_pStepShow->stData[i].stParamDef[j].dbValue = 0.0;
				}
			}
			
		}
		
	}
	catch (char* strMsg)
	{
		pMainWnd->m_plogDlg->LogInfo(strMsg,COLOR_RED);
		btestok=3;
		//pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		//	MessageBox(strMsg,"提示",MB_OK);
	}
	catch(...)
	{
		pMainWnd->m_plogDlg->LogInfo("出现未知错误",COLOR_RED);
		//pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		//	MessageBox("出现未知错误","提示",MB_OK);
		btestok=3;
	}
	if (pstChannelParaSummerize!=NULL)
	{
		delete [] pstChannelParaSummerize;
		pstChannelParaSummerize =NULL;
	}
	
	return btestok;
	
}
/////////////////////////////////////////////////////////////////////////
//函数说明：
//    根据不同测试步骤读取不同的导表文件，并填写相应数据到无纸化模板中
//Add by wanxin
//Time：20140624
/////////////////////////////////////////////////////////////////////////
void CDataHandleDlg::OnBtnSendPaperless() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	PChSummerize pstChannelParaSummerize = NULL;
	m_bsigle=false;

	if(!GetReportParameter())
	{
		throw "读取ReportParameter.ini失败!";
	}
	int nPortCount;
	CString strMsg,strtemp;
	g_bprocess = TRUE;
	m_bmux=TRUE;
	int nTestT=0;
//	ASSERT(m_SWSOperPtr);
//   
//	if (!m_SWSOperPtr->GetSWSScanSavePath(strtemp))
//	{
//		return ;
//	}
	try
	{
		m_ctrlList.ResetContent();
		// m_InitPara.dblRoomT
		//获得导表后文件名
		//	BOOL	m_bcheckH;
		//	BOOL	m_bcheckL;
		//	BOOL	m_bcheckR;
		int ntestfile=0;
		if (m_SWSOperPtr->m_nProductType>2)
		{
			ntestfile=3;
		}
		else
		{
            ntestfile=2;
		}
		
		for (int nT=0;nT<3;nT++)
		{
			if (m_bcheckR&&(nT==0))
			{
				m_dbSetTemp=m_InitPara.dblRoomT;
			}		
			else if(m_bcheckL&&(nT==1))
			{
				m_dbSetTemp=m_InitPara.dblLowT;
			}		
			else if(m_bcheckH&&(nT==2))
			{
				m_dbSetTemp=m_InitPara.dblHighT;
			}
			else
			{
				continue;
			}
			
			for (int n=1;n<ntestfile;n++)
			{
				m_SWSOperPtr->m_nCheckMux=n;
				if (!GetPaperlessPath(m_strSWSReportFile))
				{			
					throw "获得SWS导表文件名错误";
				}
				if (!g_basicobj.IsTheFileExist(m_strSWSReportFile))
				{
					strtemp.Format("文件%s找不到，请检查！",m_strSWSReportFile);
					MessageBox(strtemp);
					return;
				}
				//读取导表模板中的数据
				//		if (!InitializeExcel())
				//		{
				//			throw "初始化Excel模板错误";
				//		}
				CString strwantstr;
				CStdioFile strrepfile(m_strSWSReportFile,CFile::modeRead|CFile::typeText);
				strrepfile.ReadString(strtemp);
				AfxExtractSubString(strwantstr,strtemp,1,',');
				nPortCount = atoi(strwantstr);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				
				
				
				Range range;
				CString strItemName;
				if (m_pStepShow->b1x4flag)
				{
					strrepfile.ReadString(m_strrepvalue[0]); 
					strrepfile.ReadString(m_strrepvalue[1]);
					strrepfile.ReadString(m_strrepvalue[2]); 
					strrepfile.ReadString(m_strrepvalue[3]);
					pstChannelParaSummerize = new STChSummerize[nPortCount];
					ZeroMemory(pstChannelParaSummerize, nPortCount*sizeof(STChSummerize));
					
					if(!GetTestDataFromExcel1X4(pstChannelParaSummerize,nPortCount))
					{
						throw "从Excle模板中获得导表数据错误";
					}
				}
				else
				{
					strrepfile.ReadString(m_strrepvalue[0]); 
					strrepfile.ReadString(m_strrepvalue[1]);
					pstChannelParaSummerize = new STChSummerize[100];
					ZeroMemory(pstChannelParaSummerize, 100*sizeof(STChSummerize));
					
					if(!GetTestDataFromExcel(pstChannelParaSummerize,nPortCount))
					{
						throw "从Excle模板中获得导表数据错误";
					}
					if (pMainWnd->m_bAllCH)
					{
						strrepfile.ReadString(strtemp);
						strrepfile.ReadString(strtemp);
						strrepfile.ReadString(strtemp);
						for (int nread=0;nread<48;nread++)
						{
							strrepfile.ReadString(m_strrepvalue[49-nread]); 
							Sleep(50);
						}
						strrepfile.ReadString(strtemp);
						int nread = 0;
						for (nread=0;nread<48;nread++)
						{
							Sleep(50);
							strrepfile.ReadString(m_strrepvalue[97-nread]); 
						}
						if(!GetTestDataFromExcelCH(pstChannelParaSummerize,98))
						{
							throw "从Excle模板中获得导表数据错误";
						}
					}
				}
				
				strrepfile.Close();
				
				ShowInfoToListBox("获得导表数据成功");
				
				
				
				if (m_pStepShow->nPortCount>2)
				{
					if (m_pStepShow->nPortCount>4) 
					{
						if (!m_bmux)
						{
							m_pStepShow->nstart=0;
							m_pStepShow->nstop=4;
						}
						else
						{
							m_pStepShow->nstart=4;
							m_pStepShow->nstop=8;
						}
						
					}
					else
					{
						if (m_pStepShow->b1x4flag)
						{
							m_pStepShow->nstart=0;
							m_pStepShow->nstop=m_pStepShow->nPortCount;
						}
						else
						{
							if (!m_bmux)
							{
								m_pStepShow->nstart=0;
								m_pStepShow->nstop=2;
							}
							else
							{
								m_pStepShow->nstart=2;
								m_pStepShow->nstop=4;
							}
							if (pMainWnd->m_bAllCH)
							{
								if (!m_bmux)
								{
									m_pStepShow->nstart=0;
									m_pStepShow->nstop=98;
								}
								else
								{
									m_pStepShow->nstart=98;
									m_pStepShow->nstop=196;
								}
							}
						}
						
					}
					
				}
				else
				{
					m_pStepShow->nstart=0;
					m_pStepShow->nstop=m_pStepShow->nPortCount;
					if (pMainWnd->m_bAllCH) 
					{
						m_pStepShow->nstop=m_pStepShow->nPortCount+96;
					}
				}
				int nstart=m_pStepShow->nstart;
				
				//ISO
				CString strBandWidthname[6];
				strBandWidthname[0].Format("%.3f_50G",m_InitPara.dblISO_First_band);
				strBandWidthname[1].Format("%.3f_100G",m_InitPara.dblISO_First_band);
				strBandWidthname[2].Format("%.3f",m_InitPara.dblISO_First_band);
				strBandWidthname[3].Format("%.3f_50G",m_InitPara.dblISO_Second_band);
				strBandWidthname[4].Format("%.3f_100G",m_InitPara.dblISO_Second_band);
				strBandWidthname[5].Format("%.3f",m_InitPara.dblISO_Second_band);
				//获得Excel导表数据后复制给定义的数据结构体
				//for (int i=0;i<m_pStepShow->nPortCount;i++)
				for (int i=nstart;i<m_pStepShow->nstop;i++)
				{
					// m_pStepShow->stData.nParamCount.
					
					for(int j=0;j<m_pStepShow->stData[i].nParamCount;j++)
					{
						if (m_pStepShow->stData[i].stParamDef[j].strName == "Adj_Iso")
						{
							if (m_pStepShow->b1x4flag)
							{
								
								if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[0]))
								{
									if (pstChannelParaSummerize[i-nstart].dblFirstAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblFirstAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										ShowInfoToListBox("测试First_band 的Isolation不在合格范围内");
									}
									m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstAdjISO;
									
								}
								else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[1]))
								{
									if (pstChannelParaSummerize[i-nstart].dblSecondAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblSecondAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										ShowInfoToListBox("测试Second_band 的Isolation不在合格范围内");
									}
									m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondAdjISO;
								}
								else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[2]))
								{
									if (pstChannelParaSummerize[i-nstart].dblThirdAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblThirdAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										ShowInfoToListBox("测试First_band 的Isolation不在合格范围内");
									}
									m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdAdjISO;
								}
								else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[3]))
								{
									if (pstChannelParaSummerize[i-nstart].dblFourthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblFourthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										ShowInfoToListBox("测试Second_band 50G的Isolation不在合格范围内");
									}
									m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthAdjISO;
								}
								else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[4]))
								{
									if (pstChannelParaSummerize[i-nstart].dblFifthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblFifthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										ShowInfoToListBox("测试Second_band 100G的Isolation不在合格范围内");
									}
									m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthAdjISO;
								}
								else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[5]))
								{
									if (pstChannelParaSummerize[i-nstart].dblSixthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblSixthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										ShowInfoToListBox("测试Second_band 的Isolation不在合格范围内");
									}
									m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthAdjISO;
								}
								
								
							}
							else
							{
								if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_First_band)< 0.001 ) 
								{
									if (pstChannelParaSummerize[i-nstart].dblFirstAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblFirstAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										ShowInfoToListBox("测试+/- 4G的Isolation不在合格范围内");
									}
									m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstAdjISO;
								}
								else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Second_band)< 0.001)
								{
									if (pstChannelParaSummerize[i-nstart].dblSecondAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblSecondAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										ShowInfoToListBox("测试+/-6.25G的Isolation不在合格范围内");
									}
									m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondAdjISO;
								}
								else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Third_band)< 0.001)
								{
									if (pstChannelParaSummerize[i-nstart].dblThirdAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblThirdAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										ShowInfoToListBox("测试+/-8G的Isolation不在合格范围内");
									}
									m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdAdjISO;
								}
								else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Fourth_band)< 0.001)
								{
									if (pstChannelParaSummerize[i-nstart].dblFourthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblFourthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										ShowInfoToListBox("测试+/-10G的Isolation不在合格范围内");
									}
									m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthAdjISO;
								}
								else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Fifth_band)< 0.001)
								{
									if (pstChannelParaSummerize[i-nstart].dblFifthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblFifthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										ShowInfoToListBox("测试+/-12.5G的Isolation不在合格范围内");
									}
									m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthAdjISO;
								}
								else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Sixth_band)< 0.001)
								{
									if (pstChannelParaSummerize[i-nstart].dblSixthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
										|| pstChannelParaSummerize[i-nstart].dblSixthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
									{
										ShowInfoToListBox("测试+/-17G的Isolation不在合格范围内");
									}
									m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthAdjISO;
								}
							}
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Crosstalk")
				{
					if (m_pStepShow->b1x4flag)
					{
						if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_First_band)< 0.001 ) 
						{
							if (pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/- 4G的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin;
						}
					}
					else
					{
						if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_First_band)< 0.001 ) 
						{
							if (pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-10 CrossTalk");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Second_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblSecondCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblSecondCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-12.5G的CrossTalk不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Third_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblThirdCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblThirdCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-15G的CrossTalk不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Fourth_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblFourthCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFourthCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-20G的CrossTalk不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Fifth_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblFifthCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFifthCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-25G的CrossTalk不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Sixth_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblSixthCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblSixthCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-30G的CrossTalk不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthCrossTalkMin;
						}
					}
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Passband")
				{
					if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFirstPassband)< 0.001 ) 
					{
						if (pstChannelParaSummerize[i-nstart].dblFirstPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFirstPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/- 0.5的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSecondPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSecondPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSecondPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-1的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblThirdPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblThirdPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblThirdPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-3的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFourthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFourthPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFourthPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-10的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFifthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFifthPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFifthPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-17.5的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSixthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSixthPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSixthPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-20的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSeventhPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-25的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin;
					}	  
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Half_Clean_Passband")
				{
					if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFirstPassband)< 0.001 ) 
					{
						if (pstChannelParaSummerize[i-nstart].dblFirstPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFirstPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/- 0.5的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSecondPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSecondPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSecondPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-1的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblThirdPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblThirdPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblThirdPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-3的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFourthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFourthPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFourthPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-10的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFifthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFifthPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFifthPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-17.5的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSixthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSixthPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSixthPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-20的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSeventhPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-25G的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin_half;
					}	  
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Isolation")
				{
					if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblPortISO_First_band)< 0.001 ) 
					{
						if (pstChannelParaSummerize[i-nstart].dblFirstPortISO > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFirstPortISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/- 12.5G的PORT Isolation不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstPortISO;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblPortISO_Second_band)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSecondPortISO > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSecondPortISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-15G的PORT Isolation不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondPortISO;
					}				
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Stopband")
				{
					if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFirststopband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFirstStopband > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFirstStopband < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-12.5G的StopBand不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstStopband;
					}	  
					
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "MinShift")
				{
					if (pstChannelParaSummerize[i-nstart].dblMinShift > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblMinShift < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道Shift不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMinShift;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Shift")
				{
					if (pstChannelParaSummerize[i-nstart].dblMaxShift > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblMaxShift < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道Shift不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMaxShift;
				}
				
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Uniformity")
				{
					if (pstChannelParaSummerize[i-nstart].dblUniforminty > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblUniforminty < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道Uniform不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblUniforminty;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Ripple")
				{
					if ( pstChannelParaSummerize[i-nstart].dblMaxRipple > m_pStepShow->stData[i].stParamDef[j].dbMax
						||  pstChannelParaSummerize[i-nstart].dblMaxRipple < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道Ripple不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMaxRipple;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "PDL")
				{
					if (pstChannelParaSummerize[i-nstart].dblPDL > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblPDL < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道PDL不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblPDL;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "MaxIL")
				{
					if (pstChannelParaSummerize[i-nstart].dblMaxIL > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblMaxIL < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道最大差损不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMaxIL;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "MinIL")
				{
					if (pstChannelParaSummerize[i-nstart].dblMinIL > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblMinIL < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道最小差损不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMinIL;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "WDL")
				{
					if (pstChannelParaSummerize[0].dblWDL > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[0].dblWDL < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道WDL不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[0].dblWDL;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "TDL")
				{
					
					m_pStepShow->stData[i].stParamDef[j].dbValue = 0.0;
				}
			}
			
		}
		
		
		if(m_dbSetTemp <5.0)
		{
			//根据不同测试步骤，保存不同数据到XML文件中
			if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"low",m_pStepShow)) 
			{
				throw"保存测试数据到无纸化模板中错误";	
			}
		}
		else if(m_dbSetTemp > 20 && m_dbSetTemp < 45)
		{
			//根据不同测试步骤，保存不同数据到XML文件中
			
			if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"room",m_pStepShow)) 
			{
				throw"保存测试数据到无纸化模板中错误";	
			}
		}
		else if(m_dbSetTemp > 45)
		{
			//根据不同测试步骤，保存不同数据到XML文件中
			if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"high",m_pStepShow)) 
			{
				throw"保存测试数据到无纸化模板中错误";	
			}
		}
			
		}
	}

	ShowInfoToListBox("填写无纸化数据成功");
	//上传无纸化数据
	if (!pMainWnd->SetFileByMSMQ(pMainWnd->m_strXMLFile))
	{
		throw"上传无纸化数据未成功";
	}

	strMsg.Format("%s-%s测试数据上传无纸化成功!",m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
	pMainWnd->m_plogDlg->LogInfo(strMsg,COLOR_BLUE);
	pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);

	strMsg.Format("%s-%s步骤测试完成\n 请点击信息加载进入下一个步骤测试",m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
	AfxMessageBox(strMsg);

	}
	catch (char* strMsg)
	{
		pMainWnd->m_plogDlg->LogInfo(strMsg,COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox(strMsg,"提示",MB_OK);
	}
	catch(...)
	{
		pMainWnd->m_plogDlg->LogInfo("出现未知错误",COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox("出现未知错误","提示",MB_OK);
	}
	if (pstChannelParaSummerize!=NULL)
	{
		delete [] pstChannelParaSummerize;
		pstChannelParaSummerize =NULL;
	}
	g_bprocess = FALSE;
}
void CDataHandleDlg::UPpaperless(CString strPath,bool bmux)
{
	
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	PChSummerize pstChannelParaSummerize = NULL;
	m_bsigle=false;
	//	if(!GetReportParameter())
	//	{
	//		throw "读取ReportParameter.ini失败!";
	//	}
	int nPortCount;
	CString strMsg,strtemp;
	g_bprocess = TRUE;
	m_bmux=TRUE;
	try
	{
		m_ctrlList.ResetContent();
		
		CString strwantstr;
		CStdioFile strrepfile(strPath,CFile::modeRead|CFile::typeText);
        strrepfile.ReadString(strtemp);
		AfxExtractSubString(strwantstr,strtemp,1,',');
		nPortCount = atoi(strwantstr);
		strrepfile.ReadString(strtemp);
		strrepfile.ReadString(strtemp);
		
		
		
		Range range;
		CString strItemName;
		if (m_pStepShow->b1x4flag)
		{
			strrepfile.ReadString(m_strrepvalue[0]); 
			strrepfile.ReadString(m_strrepvalue[1]);
			strrepfile.ReadString(m_strrepvalue[2]); 
			strrepfile.ReadString(m_strrepvalue[3]);
			pstChannelParaSummerize = new STChSummerize[nPortCount];
			ZeroMemory(pstChannelParaSummerize, nPortCount*sizeof(STChSummerize));
			
			if(!GetTestDataFromExcel1X4(pstChannelParaSummerize,nPortCount))
			{
				throw "从Excle模板中获得导表数据错误";
			}
		}
		else
		{
			strrepfile.ReadString(m_strrepvalue[0]); 
			strrepfile.ReadString(m_strrepvalue[1]);
			pstChannelParaSummerize = new STChSummerize[100];
			ZeroMemory(pstChannelParaSummerize, 100*sizeof(STChSummerize));
			
			if(!GetTestDataFromExcel(pstChannelParaSummerize,nPortCount))
			{
				throw "从Excle模板中获得导表数据错误";
			}
			if (pMainWnd->m_bAllCH)
			{
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				for (int nread=0;nread<48;nread++)
				{
					strrepfile.ReadString(m_strrepvalue[49-nread]); 
					Sleep(50);
				}
				strrepfile.ReadString(strtemp);
				int nread = 0;
				for (nread=0;nread<48;nread++)
				{
					Sleep(50);
					strrepfile.ReadString(m_strrepvalue[97-nread]); 
				}
				if(!GetTestDataFromExcelCH(pstChannelParaSummerize,98))
				{
					throw "从Excle模板中获得导表数据错误";
				}
			}
		}
		
		strrepfile.Close();
		//	ReleaseExcel();
		ShowInfoToListBox("获得导表数据成功");
		
		//根据测试步骤信息填写相应的参数到无纸化模板中
		//		if (m_pStepShow->nPortCount !=nPortCount ) 
		//		{
		//			throw "实际测试Port总数与配置Port总数不一致";
		//		}
		
		if (m_pStepShow->nPortCount>2)
		{
			if (m_pStepShow->nPortCount>4) 
			{
				if (!bmux)
				{
					m_pStepShow->nstart=0;
					m_pStepShow->nstop=4;
				}
				else
				{
					m_pStepShow->nstart=4;
					m_pStepShow->nstop=8;
				}
				
			}
			else
			{
				if (m_pStepShow->b1x4flag)
				{
					m_pStepShow->nstart=0;
					m_pStepShow->nstop=m_pStepShow->nPortCount;
				}
				else
				{
					if (!bmux)
					{
						m_pStepShow->nstart=0;
						m_pStepShow->nstop=2;
					}
					else
					{
						m_pStepShow->nstart=2;
						m_pStepShow->nstop=4;
					}
					if (pMainWnd->m_bAllCH)
					{
						if (!bmux)
						{
							m_pStepShow->nstart=0;
							m_pStepShow->nstop=98;
						}
						else
						{
							m_pStepShow->nstart=98;
							m_pStepShow->nstop=196;
						}
					}
				}
				
			}
			
		}
		else
		{
			m_pStepShow->nstart=0;
			m_pStepShow->nstop=m_pStepShow->nPortCount;
			if (pMainWnd->m_bAllCH) 
			{
				m_pStepShow->nstop=m_pStepShow->nPortCount+96;
			}
		}
		int nstart=m_pStepShow->nstart;
		
		//ISO
		CString strBandWidthname[6];
		strBandWidthname[0].Format("%.3f_50G",m_InitPara.dblISO_First_band);
		strBandWidthname[1].Format("%.3f_100G",m_InitPara.dblISO_First_band);
		strBandWidthname[2].Format("%.3f",m_InitPara.dblISO_First_band);
		strBandWidthname[3].Format("%.3f_50G",m_InitPara.dblISO_Second_band);
		strBandWidthname[4].Format("%.3f_100G",m_InitPara.dblISO_Second_band);
		strBandWidthname[5].Format("%.3f",m_InitPara.dblISO_Second_band);
		//获得Excel导表数据后复制给定义的数据结构体
		//for (int i=0;i<m_pStepShow->nPortCount;i++)
		for (int i=nstart;i<m_pStepShow->nstop;i++)
		{
			// m_pStepShow->stData.nParamCount.
			
			for(int j=0;j<m_pStepShow->stData[i].nParamCount;j++)
			{
				if (m_pStepShow->stData[i].stParamDef[j].strName == "Adj_Iso")
				{
					if (m_pStepShow->b1x4flag)
					{
						
						if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[0]))
						{
							if (pstChannelParaSummerize[i-nstart].dblFirstAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFirstAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试First_band 50G的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstAdjISO;
							
						}
						else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[1]))
						{
							if (pstChannelParaSummerize[i-nstart].dblSecondAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblSecondAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试First_band 100G的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondAdjISO;
						}
						else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[2]))
						{
							if (pstChannelParaSummerize[i-nstart].dblThirdAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblThirdAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试First_band 的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdAdjISO;
						}
						else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[3]))
						{
							if (pstChannelParaSummerize[i-nstart].dblFourthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFourthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试Second_band 50G的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthAdjISO;
						}
						else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[4]))
						{
							if (pstChannelParaSummerize[i-nstart].dblFifthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFifthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试Second_band 100G的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthAdjISO;
						}
						else if (0==strcmp(m_pStepShow->stData[i].stParamDef[j].strBandWidth,strBandWidthname[5]))
						{
							if (pstChannelParaSummerize[i-nstart].dblSixthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblSixthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试Second_band 的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthAdjISO;
						}
						
						
					}
					else
					{
						if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_First_band)< 0.001 ) 
						{
							if (pstChannelParaSummerize[i-nstart].dblFirstAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFirstAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/- 4G的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstAdjISO;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Second_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblSecondAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblSecondAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-6.25G的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondAdjISO;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Third_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblThirdAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblThirdAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-8G的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdAdjISO;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Fourth_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblFourthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFourthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-10G的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthAdjISO;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Fifth_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblFifthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFifthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-12.5G的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthAdjISO;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblISO_Sixth_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblSixthAdjISO > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblSixthAdjISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-17G的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthAdjISO;
						}
					}
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Crosstalk")
				{
					if (m_pStepShow->b1x4flag)
					{
						if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_First_band)< 0.001 ) 
						{
							if (pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/- 4G的Isolation不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin;
						}
					}
					else
					{
						if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_First_band)< 0.001 ) 
						{
							if (pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-10 CrossTalk");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Second_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblSecondCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblSecondCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-12.5G的CrossTalk不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Third_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblThirdCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblThirdCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-15G的CrossTalk不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Fourth_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblFourthCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFourthCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-20G的CrossTalk不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Fifth_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblFifthCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblFifthCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-25G的CrossTalk不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthCrossTalkMin;
						}
						else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblCrossTalk_Sixth_band)< 0.001)
						{
							if (pstChannelParaSummerize[i-nstart].dblSixthCrossTalkMin > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i-nstart].dblSixthCrossTalkMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								ShowInfoToListBox("测试+/-30G的CrossTalk不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthCrossTalkMin;
						}
					}
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Passband")
				{
					if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFirstPassband)< 0.001 ) 
					{
						if (pstChannelParaSummerize[i-nstart].dblFirstPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFirstPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/- 0.5的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSecondPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSecondPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSecondPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-1的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblThirdPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblThirdPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblThirdPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-3的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFourthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFourthPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFourthPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-10的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFifthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFifthPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFifthPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-17.5的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSixthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSixthPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSixthPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-20的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthPassBWMin;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSeventhPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-25的Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin;
					}	  
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Half_Clean_Passband")
				{
					if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFirstPassband)< 0.001 ) 
					{
						if (pstChannelParaSummerize[i-nstart].dblFirstPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFirstPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/- 0.5的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSecondPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSecondPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSecondPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-1的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblThirdPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblThirdPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblThirdPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-3的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblThirdPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFourthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFourthPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFourthPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-10的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFourthPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFifthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFifthPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFifthPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-17.5的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFifthPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSixthPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSixthPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSixthPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-20的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSixthPassBWMin_half;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblSeventhPassband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin_half > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin_half < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-25G的Half_Clean_Pass_BW不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSeventhPassBWMin_half;
					}	  
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Isolation")
				{
					if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblPortISO_First_band)< 0.001 ) 
					{
						if (pstChannelParaSummerize[i-nstart].dblFirstPortISO > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFirstPortISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/- 12.5G的PORT Isolation不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstPortISO;
					}
					else if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblPortISO_Second_band)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblSecondPortISO > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblSecondPortISO < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-15G的PORT Isolation不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblSecondPortISO;
					}				
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Stopband")
				{
					if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_InitPara.dblFirststopband)< 0.001)
					{
						if (pstChannelParaSummerize[i-nstart].dblFirstStopband > m_pStepShow->stData[i].stParamDef[j].dbMax
							|| pstChannelParaSummerize[i-nstart].dblFirstStopband < m_pStepShow->stData[i].stParamDef[j].dbMin)
						{
							ShowInfoToListBox("测试+/-12.5G的StopBand不在合格范围内");
						}
						m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblFirstStopband;
					}	  
					
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "MinShift")
				{
					if (pstChannelParaSummerize[i-nstart].dblMinShift > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblMinShift < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道Shift不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMinShift;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Shift")
				{
					if (pstChannelParaSummerize[i-nstart].dblMaxShift > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblMaxShift < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道Shift不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMaxShift;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Uniformity")
				{
					if (pstChannelParaSummerize[i-nstart].dblUniforminty > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblUniforminty < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道Uniform不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblUniforminty;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "Ripple")
				{
					if ( pstChannelParaSummerize[i-nstart].dblMaxRipple > m_pStepShow->stData[i].stParamDef[j].dbMax
						||  pstChannelParaSummerize[i-nstart].dblMaxRipple < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道Ripple不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMaxRipple;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "PDL")
				{
					if (pstChannelParaSummerize[i-nstart].dblPDL > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblPDL < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道PDL不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblPDL;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "MaxIL")
				{
					if (pstChannelParaSummerize[i-nstart].dblMaxIL > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblMaxIL < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道最大差损不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMaxIL;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "MinIL")
				{
					if (pstChannelParaSummerize[i-nstart].dblMinIL > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[i-nstart].dblMinIL < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道最小差损不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i-nstart].dblMinIL;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "WDL")
				{
					if (pstChannelParaSummerize[0].dblWDL > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| pstChannelParaSummerize[0].dblWDL < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道WDL不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[0].dblWDL;
				}
				else if (m_pStepShow->stData[i].stParamDef[j].strName == "TDL")
				{
					
					m_pStepShow->stData[i].stParamDef[j].dbValue = 0.0;
				}
			}
			
		}
		
		
		if(m_dbSetTemp <5.0)
		{
			//根据不同测试步骤，保存不同数据到XML文件中
			if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"low",m_pStepShow)) 
			{
				throw"保存测试数据到无纸化模板中错误";	
			}
		}
		else if(m_dbSetTemp > 20 && m_dbSetTemp < 45)
		{
			//根据不同测试步骤，保存不同数据到XML文件中
			
			if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"room",m_pStepShow)) 
			{
				throw"保存测试数据到无纸化模板中错误";	
			}
		}
		else if(m_dbSetTemp > 45)
		{
			//根据不同测试步骤，保存不同数据到XML文件中
			if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"high",m_pStepShow)) 
			{
				throw"保存测试数据到无纸化模板中错误";	
			}
		}
		//}
		ShowInfoToListBox("填写无纸化数据成功");
		
		
	}
	catch (char* strMsg)
	{
		pMainWnd->m_plogDlg->LogInfo(strMsg,COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox(strMsg,"提示",MB_OK);
	}
	catch(...)
	{
		pMainWnd->m_plogDlg->LogInfo("出现未知错误",COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox("出现未知错误","提示",MB_OK);
	}
	if (pstChannelParaSummerize!=NULL)
	{
		delete [] pstChannelParaSummerize;
		pstChannelParaSummerize =NULL;
	}
	
}
/////////////////////////////////////////////////////////////////////////
//函数说明：
//    从导表Excel模板中获得测试数据
//Add by wanxin
//Time：20140624
/////////////////////////////////////////////////////////////////////////
BOOL CDataHandleDlg::GetTestDataFromExcel(PChSummerize pstPortParaSummerize,int nPortCount)
{
   	CString strText, strLine;
	CString strSummerizeFile; ;
	CStdioFile filecsv;
	CStringArray caTemp;
	int nIndex = 0;
	int nWriteLineIndex = 0, nReplayIndex = 0;  
	
	CString strvalue[50];
	for (int i = 0 ; i < nPortCount; i++)
	{
		int m=0;
		int n=1;
		char *s=m_strrepvalue[i].GetBuffer(m_strrepvalue[i].GetLength());
		char *p;
		char *d=",";
		
		p = strtok(s,d); 
		while(p)
		{
			strvalue[m].Format("%s",p);
			p=strtok(NULL,d);
			m++;
		} 
		// MAXIL
		
		pstPortParaSummerize[i].dblMaxIL= atof(strvalue[n]);n++;
		
		
		pstPortParaSummerize[i].dblMinIL= atof(strvalue[n]);n++;
		
		// Uniforminty
		
		pstPortParaSummerize[i].dblUniforminty= atof(strvalue[n]);n++;
		
		// PDL
		if (atof(strvalue[n])<0.05)
		{
			pstPortParaSummerize[i].dblPDL= 0.05;
		}
		else
		{
			pstPortParaSummerize[i].dblPDL= atof(strvalue[n]);
		}
		
		n++;
		
		// Ripple
		
		pstPortParaSummerize[i].dblMaxRipple= atof(strvalue[n]);n++;
		//Max shift
		pstPortParaSummerize[i].dblMaxShift= atof(strvalue[n]);n++;
		// Min Shift
		pstPortParaSummerize[i].dblMinShift= atof(strvalue[n]);n++;
		//  FSR
		
		pstPortParaSummerize[i].dblFSR= atof(strvalue[n]);n++;
		
		
		
		
		// First Adj iso
		
		pstPortParaSummerize[i].dblFirstAdjISO= atof(strvalue[n]);n++;
		
		// Second Adj iso
		
		pstPortParaSummerize[i].dblSecondAdjISO= atof(strvalue[n]);n++;
		
		// Third Adj iso
		
		pstPortParaSummerize[i].dblThirdAdjISO= atof(strvalue[n]);n++;
		
		// Fourth Adj iso
		
		pstPortParaSummerize[i].dblFourthAdjISO=atof(strvalue[n]);n++;
		
		// Fifth Adj iso
		
		pstPortParaSummerize[i].dblFifthAdjISO= atof(strvalue[n]);n++;
		
		// Sixth Adj iso
		
		pstPortParaSummerize[i].dblSixthAdjISO= atof(strvalue[n]);n++;
		
		// First Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblFirstCrossTalkMin= atof(strvalue[n]);n++;
		
		// Second Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblSecondCrossTalkMin= atof(strvalue[n]);n++;
		
		// Third Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblThirdCrossTalkMin= atof(strvalue[n]);n++;
		
		// Fourth Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblFourthCrossTalkMin= atof(strvalue[n]);n++;
		
		// Fifth Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblFifthCrossTalkMin= atof(strvalue[n]);n++;
		
		// Sixth Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblSixthCrossTalkMin= atof(strvalue[n]);n++;
		
		// First Pass band
		
		pstPortParaSummerize[i].dblFirstPassBWMin_half= atof(strvalue[n]);n++;
		
		// Second Pass band
		
		pstPortParaSummerize[i].dblSecondPassBWMin_half= atof(strvalue[n]);n++;
		
		// Third Pass band
		
		pstPortParaSummerize[i].dblThirdPassBWMin_half= atof(strvalue[n]);n++;
		
		// Fourth Pass band
		
		pstPortParaSummerize[i].dblFourthPassBWMin_half= atof(strvalue[n]);n++;
		
		// Fifth Pass band
		
		pstPortParaSummerize[i].dblFifthPassBWMin_half= atof(strvalue[n]);n++;
		
		// Sixth Pass band
		
		pstPortParaSummerize[i].dblSixthPassBWMin_half= atof(strvalue[n]);n++;
		
		// Seventh Pass band
		
		pstPortParaSummerize[i].dblSeventhPassBWMin_half= atof(strvalue[n]);n++;
		
		
		// First Pass band
		
		pstPortParaSummerize[i].dblFirstPassBWMin= atof(strvalue[n]);n++;
		
		// Second Pass band
		
		pstPortParaSummerize[i].dblSecondPassBWMin= atof(strvalue[n]);n++;
		
		// Third Pass band
		
		pstPortParaSummerize[i].dblThirdPassBWMin= atof(strvalue[n]);n++;
		
		// Fourth Pass band
		
		pstPortParaSummerize[i].dblFourthPassBWMin= atof(strvalue[n]);n++;
		
		// Fifth Pass band
		
		pstPortParaSummerize[i].dblFifthPassBWMin= atof(strvalue[n]);n++;
		
		// Sixth Pass band
		
		pstPortParaSummerize[i].dblSixthPassBWMin= atof(strvalue[n]);n++;
		
		// Seventh Pass band
		
		pstPortParaSummerize[i].dblSeventhPassBWMin= atof(strvalue[n]);n++;
		// First Port ISO
		
		pstPortParaSummerize[i].dblFirstPortISO= atof(strvalue[n]);n++;
		// Second Port ISO
		
		pstPortParaSummerize[i].dblSecondPortISO= atof(strvalue[n]);n++;
		// First stopband
		
		pstPortParaSummerize[i].dblFirstStopband= atof(strvalue[n]);n++;
		pstPortParaSummerize[i].dblWDL= atof(strvalue[n]);n++;
	}
	
	return TRUE;
}
BOOL CDataHandleDlg::GetTestDataFromExcelCH(PChSummerize pstPortParaSummerize,int nPortCount)
{
   	CString strText, strLine;
	CString strSummerizeFile; ;
	CStdioFile filecsv;
	CStringArray caTemp;
	int nIndex = 0;
	int nWriteLineIndex = 0, nReplayIndex = 0;  
	
	CString strvalue[100];
	for (int i = 2 ; i < nPortCount; i++)
	{
		int m=0;
		int n=1;
		char *s=m_strrepvalue[i].GetBuffer(m_strrepvalue[i].GetLength());
		char *p;
		char *d=",";
		
		p = strtok(s,d); 
		while(p)
		{
			strvalue[m].Format("%s",p);
			p=strtok(NULL,d);
			m++;
		} 
		// MAXIL
		pstPortParaSummerize[i].dblMaxShift= atof(strvalue[n]);n++;
		pstPortParaSummerize[i].dblMaxIL= atof(strvalue[n]);n++;
		
		
		pstPortParaSummerize[i].dblMinIL= atof(strvalue[n]);n++;
		
		// avg
	//	n++;
		
		// Ripple
		
		pstPortParaSummerize[i].dblMaxRipple= atof(strvalue[n]);n++;
		// PDL
		if (atof(strvalue[n])<0.05)
		{
			pstPortParaSummerize[i].dblPDL= 0.05;
		}
		else
		{
			pstPortParaSummerize[i].dblPDL= atof(strvalue[n]);
		}
		
		n++;
		// First Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblFirstCrossTalkMin= atof(strvalue[n]);n++;
		
		// Second Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblSecondCrossTalkMin= atof(strvalue[n]);n++;
		
		// Third Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblThirdCrossTalkMin= atof(strvalue[n]);n++;
		
		// Fourth Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblFourthCrossTalkMin= atof(strvalue[n]);n++;
		
		// Fifth Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblFifthCrossTalkMin= atof(strvalue[n]);n++;
		
		// Sixth Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblSixthCrossTalkMin= atof(strvalue[n]);n++;
		
		
		
		
		
		
		// First Adj iso
		
		pstPortParaSummerize[i].dblFirstAdjISO= atof(strvalue[n]);n++;
		
		// Second Adj iso
		
		pstPortParaSummerize[i].dblSecondAdjISO= atof(strvalue[n]);n++;
		
		// Third Adj iso
		
		pstPortParaSummerize[i].dblThirdAdjISO= atof(strvalue[n]);n++;
		
		// Fourth Adj iso
		
		pstPortParaSummerize[i].dblFourthAdjISO=atof(strvalue[n]);n++;
		
		// Fifth Adj iso
		
		pstPortParaSummerize[i].dblFifthAdjISO= atof(strvalue[n]);n++;
		
		// Sixth Adj iso
		
		pstPortParaSummerize[i].dblSixthAdjISO= atof(strvalue[n]);n++;
		
		
		
		// First Pass band
		double dblhalfpassbw1=0,dblhalfpassbw2=0,dblhalfpassbw=0;
		dblhalfpassbw1=atof(strvalue[n]);n++;
		dblhalfpassbw2=atof(strvalue[n]);n++;
		if (dblhalfpassbw1>dblhalfpassbw2)
		{
			dblhalfpassbw=dblhalfpassbw2;
		}
		else
		{
			dblhalfpassbw=dblhalfpassbw1;
		}
		pstPortParaSummerize[i].dblFirstPassBWMin_half=dblhalfpassbw; 
		
		// Second Pass band
		dblhalfpassbw1=atof(strvalue[n]);n++;
		dblhalfpassbw2=atof(strvalue[n]);n++;
		if (dblhalfpassbw1>dblhalfpassbw2)
		{
			dblhalfpassbw=dblhalfpassbw2;
		}
		else
		{
			dblhalfpassbw=dblhalfpassbw1;
		}
		pstPortParaSummerize[i].dblSecondPassBWMin_half=dblhalfpassbw; 
		//	pstPortParaSummerize[i].dblSecondPassBWMin_half= atof(strvalue[n]);n++;
		
		// Third Pass band
		dblhalfpassbw1=atof(strvalue[n]);n++;
		dblhalfpassbw2=atof(strvalue[n]);n++;
		if (dblhalfpassbw1>dblhalfpassbw2)
		{
			dblhalfpassbw=dblhalfpassbw2;
		}
		else
		{
			dblhalfpassbw=dblhalfpassbw1;
		}
		pstPortParaSummerize[i].dblThirdPassBWMin_half=dblhalfpassbw; 
		//	pstPortParaSummerize[i].dblThirdPassBWMin_half= atof(strvalue[n]);n++;
		
		// Fourth Pass band
		dblhalfpassbw1=atof(strvalue[n]);n++;
		dblhalfpassbw2=atof(strvalue[n]);n++;
		if (dblhalfpassbw1>dblhalfpassbw2)
		{
			dblhalfpassbw=dblhalfpassbw2;
		}
		else
		{
			dblhalfpassbw=dblhalfpassbw1;
		}
		pstPortParaSummerize[i].dblFourthPassBWMin_half=dblhalfpassbw; 
		//	pstPortParaSummerize[i].dblFourthPassBWMin_half= atof(strvalue[n]);n++;
		
		// Fifth Pass band
		dblhalfpassbw1=atof(strvalue[n]);n++;
		dblhalfpassbw2=atof(strvalue[n]);n++;
		if (dblhalfpassbw1>dblhalfpassbw2)
		{
			dblhalfpassbw=dblhalfpassbw2;
		}
		else
		{
			dblhalfpassbw=dblhalfpassbw1;
		}
		pstPortParaSummerize[i].dblFifthPassBWMin_half=dblhalfpassbw; 
		//	pstPortParaSummerize[i].dblFifthPassBWMin_half= atof(strvalue[n]);n++;
		
		// Sixth Pass band
		dblhalfpassbw1=atof(strvalue[n]);n++;
		dblhalfpassbw2=atof(strvalue[n]);n++;
		if (dblhalfpassbw1>dblhalfpassbw2)
		{
			dblhalfpassbw=dblhalfpassbw2;
		}
		else
		{
			dblhalfpassbw=dblhalfpassbw1;
		}
		pstPortParaSummerize[i].dblSixthPassBWMin_half=dblhalfpassbw; 
		//	pstPortParaSummerize[i].dblSixthPassBWMin_half= atof(strvalue[n]);n++;
		
		// Seventh Pass band
		dblhalfpassbw1=atof(strvalue[n]);n++;
		dblhalfpassbw2=atof(strvalue[n]);n++;
		if (dblhalfpassbw1>dblhalfpassbw2)
		{
			dblhalfpassbw=dblhalfpassbw2;
		}
		else
		{
			dblhalfpassbw=dblhalfpassbw1;
		}
		pstPortParaSummerize[i].dblSeventhPassBWMin_half=dblhalfpassbw; 
		//	pstPortParaSummerize[i].dblSeventhPassBWMin_half= atof(strvalue[n]);n++;
		
		
		// First Pass band
		
		pstPortParaSummerize[i].dblFirstPassBWMin= atof(strvalue[n]);n++;
		
		// Second Pass band
		
		pstPortParaSummerize[i].dblSecondPassBWMin= atof(strvalue[n]);n++;
		
		// Third Pass band
		
		pstPortParaSummerize[i].dblThirdPassBWMin= atof(strvalue[n]);n++;
		
		// Fourth Pass band
		
		pstPortParaSummerize[i].dblFourthPassBWMin= atof(strvalue[n]);n++;
		
		// Fifth Pass band
		
		pstPortParaSummerize[i].dblFifthPassBWMin= atof(strvalue[n]);n++;
		
		// Sixth Pass band
		
		pstPortParaSummerize[i].dblSixthPassBWMin= atof(strvalue[n]);n++;
		
		// Seventh Pass band
		
		pstPortParaSummerize[i].dblSeventhPassBWMin= atof(strvalue[n]);n++;
		// First stopband
		
		pstPortParaSummerize[i].dblFirstStopband= atof(strvalue[n]);n++;
		// First Port ISO
		
		pstPortParaSummerize[i].dblFirstPortISO= atof(strvalue[n]);n++;
		// Second Port ISO
		
		pstPortParaSummerize[i].dblSecondPortISO= atof(strvalue[n]);n++;
		
		//pstPortParaSummerize[i].dblWDL= atof(strvalue[n]);n++;
	}
	
	return TRUE;
}
void CDataHandleDlg::RecursiveFindFile(CString strfolder, CString *strfilename,CString *strfilepath,DWORD *dwfielsum,CString strfiletype)
{
	CFileFind ff; 
	DWORD index=0;
	BOOL bFind = ff.FindFile(strfolder + "\\*.*"); 
	CString strtempfile;
	while(bFind)   
	{       
		bFind = ff.FindNextFile(); 
		if (ff.IsDots() || ff.IsSystem() || ff.IsHidden())
			continue;   
		
		if (!ff.IsDirectory())    
		{          
			strtempfile=ff.GetFileName(); 
			unsigned int loc = strtempfile.Find( strfiletype, 0 );	
			
			if( loc != -1 ) 
			{
				strfilename[index] = strtempfile; 
				strfilepath[index]=ff.GetFilePath();
				index++;	
				
			}
			
			
		} 
		else
		{
			strtempfile=ff.GetFileName(); 
			strfilename[index] = strtempfile; 
			strfilepath[index]=ff.GetFilePath();
			index++;		
		}
		
		
	} 
	
	*dwfielsum=index;
	
}
void CDataHandleDlg::WriteDataToExcel1X4(PChSummerize pstChannelParaSummerize)
{
	
	
	CString strcfginfo[5];
	CString strrepw[10];
	CStdioFile strcfgfile(strReportTemplate,CFile::modeRead|CFile::typeText);
    for (int nread=0;nread<3;nread++)
	{
		strcfgfile.ReadString(strcfginfo[nread]);
    }
	strcfgfile.Close();
				DWORD       i;
				CString   strText;	
				BOOL      bConcave;
				double maxIL=-100,minIL=100;
				double avgmaxIL=-100,avgminIL=100;
				strText.Format("PortCount,%d\n",file_output->info_channel.index);
				strrepw[0]=	strText;
				strrepw[1]=	strcfginfo[0]+"\n";
				
				//rgMyRge.SetItem(_variant_t((long)18),_variant_t((long)(4)),_variant_t(strText));
				CString strwriterep;
				CStringArray caTemp;
				
				//write to the new excel file
				for (i=0 ;i < (DWORD)m_nTotalChanel; i++)
				{
					int iRowTemp = 31;
					int iColTemp = 1;
					if(excel[i].itu != NULL)
					{
						// use the curve property
						bConcave = il[i].m_bConcave;
						strwriterep.Empty();
						
						if(!bConcave) // block band
						{
							// 3dB clear block
							strText.Format("%.2f",excel[i].bw_1);	
							ShowInfoToListBox("Passband 1dB : "+strText);
							rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+8)),_variant_t(strText));
							
							// max attenuation
							strText.Format("%.2f",excel[i].iso_adj);
							ShowInfoToListBox("ISO Adj : "+strText);
							rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+12)),_variant_t(strText));
						}
						else // pass band
						{
							// Center Wavelength
							strText.Format("%.3f",excel[i].wl);
							ShowInfoToListBox("ITU Wavelength : "+strText);
							strwriterep+=strText+",";
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+2)),_variant_t(strText));	
							
							// Center Wavelength shift
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxShift < excel[i].wl_accuracy )
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxShift = excel[i].wl_accuracy;
							}
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinShift > excel[i].wl_accuracy )
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinShift = excel[i].wl_accuracy;
							}
							strText.Format("%.3f",excel[i].wl_accuracy);
							ShowInfoToListBox("ITU Offset : "+strText);
							strwriterep+=strText+",";
							
							
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+3)),_variant_t(strText));
							
							// Max IL
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxIL < excel[i].il_max)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxIL = excel[i].il_max;
							}
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblavgMaxIL < excel[i].il_avg)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblavgMaxIL = excel[i].il_avg;
							}
							if (maxIL<pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxIL) 
							{
								maxIL=pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxIL;
							}
							if (avgmaxIL<excel[i].il_avg) 
							{
								avgmaxIL=excel[i].il_avg;
							}
							if (avgminIL>excel[i].il_avg) 
							{
								avgminIL=excel[i].il_avg;
							}
							strText.Format("%.3f",excel[i].il_max);		
							ShowInfoToListBox("MAX IL : "+strText);
							strwriterep+=strText+",";
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+4)),_variant_t(strText));
							
							// Min IL
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblavgMinIL > excel[i].il_avg)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblavgMinIL = excel[i].il_avg;
							}
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinIL > excel[i].il_min)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinIL = excel[i].il_min;
							}
							if (minIL>pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinIL) 
							{
								minIL=pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinIL;
							}
							strText.Format("%.3f",excel[i].il_min);		
							ShowInfoToListBox("MAX IL : "+strText);
							strwriterep+=strText+",";
//							strText.Format("%.3f,",excel[i].il_avg);	
//							strwriterep+=strText;
//							ShowInfoToListBox("Avg IL : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+5)),_variant_t(strText));
							//Uniforminty
							if(excel[i].il_max < 10)
							{
								// WDL that is ripple
								if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxRipple < excel[i].ripple)
								{
									pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxRipple = excel[i].ripple;
								}
								strText.Format("%.3f",excel[i].ripple);	
								ShowInfoToListBox("Ripple : "+strText);
								strwriterep+=strText+",";
								//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+6)),_variant_t(strText));
							}
							else
							{
								// WDL that is ripple
								strText.Format("%.2f",excel[i].ripple);	
								ShowInfoToListBox("Ripple : "+strText);
								strwriterep+=strText+",";
								//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+6)),_variant_t(strText));
							}
							
							
							if(file_output->point_head->m_bDoPDL)
							{
								
								if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblPDL < excel[i].pdl_5)
								{
									pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblPDL = excel[i].pdl_5;
								}
								strText.Format("%.3f",excel[i].pdl_5);
								ShowInfoToListBox("PDL : "+strText);
								strwriterep+=strText+",";
								//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+7)),_variant_t(strText));
							}
							else
							{
								strText.Format("%.3f",0);
								ShowInfoToListBox("PDL : "+strText);
								strwriterep+=strText+",";
							}
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstCrossTalkMin > excel[i].Total_iso_First_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstCrossTalkMin = excel[i].Total_iso_First_Value;
							}
							strText.Format("%.3f,",excel[i].Total_iso_First_Value);	
							strwriterep+=strText;
							ShowInfoToListBox("Crosstalk : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+8)),_variant_t(strText));
							
							//Crosstalk_Second_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondCrossTalkMin > excel[i].Total_iso_Second_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondCrossTalkMin = excel[i].Total_iso_Second_Value;
							}
							strText.Format("%.3f,",excel[i].Total_iso_Second_Value);	
							strwriterep+=strText;
							ShowInfoToListBox("Crosstalk : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+9)),_variant_t(strText));
							
							//Crosstalk_Third_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdCrossTalkMin > excel[i].Total_iso_Third_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdCrossTalkMin = excel[i].Total_iso_Third_Value;
							}
							strText.Format("%.3f,",excel[i].Total_iso_Third_Value);
							strwriterep+=strText;
							ShowInfoToListBox("Crosstalk : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+10)),_variant_t(strText));
							
							//Crosstalk_Fourth_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthCrossTalkMin > excel[i].Total_iso_Fourth_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthCrossTalkMin = excel[i].Total_iso_Fourth_Value;
							}
							strText.Format("%.3f,",excel[i].Total_iso_Fourth_Value);
							strwriterep+=strText;
							ShowInfoToListBox("Crosstalk : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+11)),_variant_t(strText));
							
							//Crosstalk_Fifth_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthCrossTalkMin > excel[i].Total_iso_Fifth_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthCrossTalkMin = excel[i].Total_iso_Fifth_Value;
							}
							strText.Format("%.3f,",excel[i].Total_iso_Fifth_Value);
							strwriterep+=strText;
							ShowInfoToListBox("Crosstalk : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+12)),_variant_t(strText));
							
							//Crosstalk_Sixth_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthCrossTalkMin > excel[i].Total_iso_Sixth_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthCrossTalkMin = excel[i].Total_iso_Sixth_Value;
							}
							strText.Format("%.3f,",excel[i].Total_iso_Sixth_Value);
							strwriterep+=strText;
							ShowInfoToListBox("Crosstalk : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+13)),_variant_t(strText));
							// ISO_Adj_First_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstAdjISO > excel[i].iso_First_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstAdjISO = excel[i].iso_First_Value;
							}
							strText.Format("%.3f,",excel[i].iso_First_Value);	
							strwriterep+=strText;
							ShowInfoToListBox("ISO Adj : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+14)),_variant_t(strText));
							
							// ISO_Adj_Second_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondAdjISO > excel[i].iso_Second_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondAdjISO = excel[i].iso_Second_Value;
							}
							strText.Format("%.3f,",excel[i].iso_Second_Value);
							strwriterep+=strText;
							ShowInfoToListBox("ISO Adj : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+15)),_variant_t(strText));
							
							// ISO_Adj_Third_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdAdjISO > excel[i].iso_Third_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdAdjISO = excel[i].iso_Third_Value;
							}
							strText.Format("%.3f,",excel[i].iso_Third_Value);
							strwriterep+=strText;
							ShowInfoToListBox("ISO Adj : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+16)),_variant_t(strText));
							
							// ISO_Adj_Fourth_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthAdjISO > excel[i].iso_Fourth_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthAdjISO = excel[i].iso_Fourth_Value;
							}
							strText.Format("%.3f,",excel[i].iso_Fourth_Value);
							strwriterep+=strText;
							ShowInfoToListBox("ISO Adj : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+17)),_variant_t(strText));
							
							// ISO_Adj_Fifth_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthAdjISO > excel[i].iso_Fifth_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthAdjISO = excel[i].iso_Fifth_Value;
							}
							strText.Format("%.3f,",excel[i].iso_Fifth_Value);
							strwriterep+=strText;
							ShowInfoToListBox("ISO Adj : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+18)),_variant_t(strText));
							
							// ISO_Adj_Sixth_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthAdjISO > excel[i].iso_Sixth_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthAdjISO = excel[i].iso_Sixth_Value;
							}
							strText.Format("%.3f,",excel[i].iso_Sixth_Value);
							strwriterep+=strText;
							ShowInfoToListBox("ISO Adj : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+19)),_variant_t(strText));
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstPassBWMin_half > excel[i].bw_05_half)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstPassBWMin_half = excel[i].bw_05_half;
							}
							strText.Format("%.3f,%.3f,",excel[i].bw_05_half_left,excel[i].bw_05_half_right);
							strwriterep+=strText;
							ShowInfoToListBox("Passband_half 0.5dB : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+20)),_variant_t(strText));
							
							// 1dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondPassBWMin_half > excel[i].bw_1_half)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondPassBWMin_half = excel[i].bw_1_half;
							}
							//strText.Format("%.3f,",excel[i].bw_1_half);
							strText.Format("%.3f,%.3f,",excel[i].bw_1_half_left,excel[i].bw_1_half_right);
							strwriterep+=strText;
							ShowInfoToListBox("Passband_half 1dB : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+21)),_variant_t(strText));
							
							// 3dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdPassBWMin_half > excel[i].bw_3_half)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdPassBWMin_half = excel[i].bw_3_half;
							}
							//strText.Format("%.3f,",excel[i].bw_3_half);
							strText.Format("%.3f,%.3f,",excel[i].bw_3_half_left,excel[i].bw_3_half_right);
							strwriterep+=strText;
							ShowInfoToListBox("Passband_half 3dB : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+22)),_variant_t(strText));
							
							// 10dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthPassBWMin_half < excel[i].bw_10_half)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthPassBWMin_half = excel[i].bw_10_half;
							}
							//strText.Format("%.3f,",excel[i].bw_10_half);
							strText.Format("%.3f,%.3f,",excel[i].bw_10_half_left,excel[i].bw_10_half_right);
							strwriterep+=strText;
							ShowInfoToListBox("Passband_half 10dB : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+23)),_variant_t(strText));
							
							
							// 17.5dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthPassBWMin_half < excel[i].bw_1705_half)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthPassBWMin_half = excel[i].bw_1705_half;
							}
							//strText.Format("%.3f,",excel[i].bw_1705_half);
							strText.Format("%.3f,%.3f,",excel[i].bw_1705_half_left,excel[i].bw_1705_half_right);
							strwriterep+=strText;
							ShowInfoToListBox("Passband_half 17.5dB : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+24)),_variant_t(strText));
							
							
							// 20dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthPassBWMin_half < excel[i].bw_20_half)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthPassBWMin_half = excel[i].bw_20_half;
							}
							//strText.Format("%.3f,",excel[i].bw_20_half);
							strText.Format("%.3f,%.3f,",excel[i].bw_20_half_left,excel[i].bw_20_half_right);
							strwriterep+=strText;
							ShowInfoToListBox("Passband_half 20dB : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+25)),_variant_t(strText));
							
							
							// 25dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSeventhPassBWMin_half < excel[i].bw_25_half)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSeventhPassBWMin_half = excel[i].bw_25_half;
							}
							//strText.Format("%.3f,",excel[i].bw_25_half);
							strText.Format("%.3f,%.3f,",excel[i].bw_25_half_left,excel[i].bw_25_half_right);
							strwriterep+=strText;
							ShowInfoToListBox("Passband_half 25dB : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+26)),_variant_t(strText));
							
							// 0.5dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstPassBWMin > excel[i].bw_05)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstPassBWMin = excel[i].bw_05;
							}
							strText.Format("%.3f,",excel[i].bw_05);
							strwriterep+=strText;
							ShowInfoToListBox("Passband 0.5dB : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+27)),_variant_t(strText));
							
							// 1dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondPassBWMin > excel[i].bw_1)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondPassBWMin = excel[i].bw_1;
							}
							strText.Format("%.3f,",excel[i].bw_1);	
							strwriterep+=strText;
							ShowInfoToListBox("Passband 1dB : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+28)),_variant_t(strText));
							
							// 3dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdPassBWMin > excel[i].bw_3)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblThirdPassBWMin = excel[i].bw_3;
							}
							strText.Format("%.3f,",excel[i].bw_3);	
							strwriterep+=strText;
							ShowInfoToListBox("Passband 3dB : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+29)),_variant_t(strText));
							
							// 10dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthPassBWMin < excel[i].bw_10)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFourthPassBWMin = excel[i].bw_10;
							}
							strText.Format("%.3f,",excel[i].bw_10);	
							strwriterep+=strText;
							ShowInfoToListBox("Passband 10dB : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+30)),_variant_t(strText));
							
							
							// 17.5dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthPassBWMin < excel[i].bw_1705)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFifthPassBWMin = excel[i].bw_1705;
							}
							strText.Format("%.3f,",excel[i].bw_1705);
							strwriterep+=strText;
							ShowInfoToListBox("Passband 17.5dB : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+31)),_variant_t(strText));
							
							
							// 20dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthPassBWMin < excel[i].bw_20)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSixthPassBWMin = excel[i].bw_20;
							}
							strText.Format("%.3f,",excel[i].bw_20);
							strwriterep+=strText;
							ShowInfoToListBox("Passband 20dB : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+32)),_variant_t(strText));
							
							
							// 25dB BandWidth pass
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSeventhPassBWMin < excel[i].bw_25)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSeventhPassBWMin = excel[i].bw_25;
							}
							strText.Format("%.3f,",excel[i].bw_25);
							strwriterep+=strText;
							ShowInfoToListBox("Passband 25dB : "+strText);
							//rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+33)),_variant_t(strText));
							
							// stopband
							strText.Format("%.3f,",excel[i].stopBand);
							strwriterep+=strText;
							ShowInfoToListBox("Stopband : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+34)),_variant_t(strText));
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstStopband > excel[i].stopBand)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstStopband = excel[i].stopBand;
							}
							// ISO_Port_First_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstPortISO > excel[i].Portiso_First_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblFirstPortISO = excel[i].Portiso_First_Value;
							}
							strText.Format("%.3f,",excel[i].Portiso_First_Value);
							strwriterep+=strText;
							ShowInfoToListBox("PortISO Adj : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+35)),_variant_t(strText));
							
							// ISO_Port_Second_band
							if (pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondPortISO > excel[i].Portiso_Second_Value)
							{
								pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblSecondPortISO = excel[i].Portiso_Second_Value;
							}
							strText.Format("%.3f,",excel[i].Portiso_Second_Value);
							strwriterep+=strText;
							ShowInfoToListBox("PortISO Adj : "+strText);
							//	rgMyRge.SetItem(_variant_t((long) (iRowTemp+(i/m_InitPara.dwTotalChannel))),_variant_t((long)(iColTemp+36)),_variant_t(strText));
							
								strText.Format("%.3f,",excel[i].il_avg);	
							strwriterep+=strText;
							ShowInfoToListBox("Avg IL : "+strText);
							
							
			}
			caTemp.Add(strwriterep+"\n");	
			
		}			
		if (m_InitPara.bpdlunifor) 
		{
			pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblUniforminty = pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMaxIL - pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblMinIL;
		}
		else
		{
			pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblUniforminty = pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblavgMaxIL - pstChannelParaSummerize[i%m_InitPara.dwTotalChannel].dblavgMinIL;
		}
		
	}
	
	m_dbl1X4WDL=avgmaxIL-avgminIL;
	
	CString  strLine;
	CString strSummerizeFile; ;
	CStdioFile filecsv;
	
	int nIndex = 0;
	int nWriteLineIndex = 0, nReplayIndex = 0;
	
	for ( i = 0 ; i < file_output->info_channel.index; i++)
	{
		strLine.Empty();
		strLine.Format("%d,", i+1);
		
		// MAXIL
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMaxIL);
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(3)),_variant_t(strText));		
		strLine += strText + ",";
		
		if (pstChannelParaSummerize[i].dblMaxIL>m_specPara.dblIL) 
		{
			m_specPara.dblIL=pstChannelParaSummerize[i].dblMaxIL;
		}
		// MINIL
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMinIL);		
		//rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(4)),_variant_t(strText));
		strLine += strText + ",";
		
		// Uniforminty
		strText.Format("%.3f",pstChannelParaSummerize[i].dblUniforminty);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(5)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblUniforminty>m_specPara.dblUniforminty) 
		{
			m_specPara.dblUniforminty=pstChannelParaSummerize[i].dblUniforminty;
		}
		// PDL
		strText.Format("%.3f",pstChannelParaSummerize[i].dblPDL);	
		//rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(6)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblPDL>m_specPara.dblPDL) 
		{
			m_specPara.dblPDL=pstChannelParaSummerize[i].dblPDL;
		}
		// Ripple
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMaxRipple);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(7)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblMaxRipple>m_specPara.dblRipple) 
		{
			m_specPara.dblRipple=pstChannelParaSummerize[i].dblMaxRipple;
		}
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMinShift);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(8)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblMinShift<m_specPara.dblMinShift) 
		{
			m_specPara.dblMinShift=pstChannelParaSummerize[i].dblMinShift;
		}
		
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMaxShift);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(8)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblMaxShift>m_specPara.dblMaxShift) 
		{
			m_specPara.dblMaxShift=pstChannelParaSummerize[i].dblMaxShift;
		}
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMaxShift-pstChannelParaSummerize[i].dblMinShift);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(8)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblMaxShift-pstChannelParaSummerize[i].dblMinShift>m_specPara.dblFSR) 
		{
			m_specPara.dblFSR=pstChannelParaSummerize[i].dblMaxShift-pstChannelParaSummerize[i].dblMinShift;
		}
		
		
		// First Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstAdjISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(9)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFirstAdjISO>m_specPara.dblAdjISO[0]) 
		{
			m_specPara.dblAdjISO[0]=pstChannelParaSummerize[i].dblFirstAdjISO;
		}
		// Second Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondAdjISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(10)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSecondAdjISO>m_specPara.dblAdjISO[1]) 
		{
			m_specPara.dblAdjISO[1]=pstChannelParaSummerize[i].dblSecondAdjISO;
		}
		// Third Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdAdjISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(11)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblThirdAdjISO>m_specPara.dblAdjISO[2]) 
		{
			m_specPara.dblAdjISO[2]=pstChannelParaSummerize[i].dblThirdAdjISO;
		}
		// Fourth Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFourthAdjISO);	
		//rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(12)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFourthAdjISO>m_specPara.dblAdjISO[3]) 
		{
			m_specPara.dblAdjISO[3]=pstChannelParaSummerize[i].dblFourthAdjISO;
		}
		// Fifth Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFifthAdjISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(13)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFifthAdjISO>m_specPara.dblAdjISO[4]) 
		{
			m_specPara.dblAdjISO[4]=pstChannelParaSummerize[i].dblFifthAdjISO;
		}
		// Sixth Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSixthAdjISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(14)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSixthAdjISO>m_specPara.dblAdjISO[5]) 
		{
			m_specPara.dblAdjISO[5]=pstChannelParaSummerize[i].dblSixthAdjISO;
		}
		// First Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstCrossTalkMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(15)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFirstCrossTalkMin>m_specPara.dblCrossTalkMin[0]) 
		{
			m_specPara.dblCrossTalkMin[0]=pstChannelParaSummerize[i].dblFirstCrossTalkMin;
		}
		// Second Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondCrossTalkMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(16)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSecondCrossTalkMin>m_specPara.dblCrossTalkMin[1]) 
		{
			m_specPara.dblCrossTalkMin[1]=pstChannelParaSummerize[i].dblSecondCrossTalkMin;
		}
		// Third Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdCrossTalkMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(17)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblThirdCrossTalkMin>m_specPara.dblCrossTalkMin[2]) 
		{
			m_specPara.dblCrossTalkMin[2]=pstChannelParaSummerize[i].dblThirdCrossTalkMin;
		}
		// Fourth Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFourthCrossTalkMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(18)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFourthCrossTalkMin>m_specPara.dblCrossTalkMin[3]) 
		{
			m_specPara.dblCrossTalkMin[3]=pstChannelParaSummerize[i].dblFourthCrossTalkMin;
		}
		// Fifth Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFifthCrossTalkMin);	
		//	rgMyRge.SetItem(_variant_t((long)(21+i)),_variant_t((long)(19)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFifthCrossTalkMin>m_specPara.dblCrossTalkMin[4]) 
		{
			m_specPara.dblCrossTalkMin[4]=pstChannelParaSummerize[i].dblFifthCrossTalkMin;
		}
		// Sixth Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSixthCrossTalkMin);	
		//	rgMyRge.SetItem(_variant_t((long)(21+i)),_variant_t((long)(20)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSixthCrossTalkMin>m_specPara.dblCrossTalkMin[5]) 
		{
			m_specPara.dblCrossTalkMin[5]=pstChannelParaSummerize[i].dblSixthCrossTalkMin;
		}
		// First Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(21)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFirstPassBWMin_half<m_specPara.dblPassBWMin_half[0]) 
		{
			m_specPara.dblPassBWMin_half[0]=pstChannelParaSummerize[i].dblFirstPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblFirstPassBWMin<m_specPara.dblPassBWMin[0]) 
		{
			m_specPara.dblPassBWMin[0]=pstChannelParaSummerize[i].dblFirstPassBWMin;
		}
		// Second Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(22)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSecondPassBWMin_half<m_specPara.dblPassBWMin_half[1]) 
		{
			m_specPara.dblPassBWMin_half[1]=pstChannelParaSummerize[i].dblSecondPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblSecondPassBWMin<m_specPara.dblPassBWMin[1]) 
		{
			m_specPara.dblPassBWMin[1]=pstChannelParaSummerize[i].dblSecondPassBWMin;
		}
		// Third Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(23)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblThirdPassBWMin_half<m_specPara.dblPassBWMin_half[2]) 
		{
			m_specPara.dblPassBWMin_half[2]=pstChannelParaSummerize[i].dblThirdPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblThirdPassBWMin<m_specPara.dblPassBWMin[2]) 
		{
			m_specPara.dblPassBWMin[2]=pstChannelParaSummerize[i].dblThirdPassBWMin;
		}
		// Fourth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFourthPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(24)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFourthPassBWMin_half>m_specPara.dblPassBWMin_half[3]) 
		{
			m_specPara.dblPassBWMin_half[3]=pstChannelParaSummerize[i].dblFourthPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblFourthPassBWMin>m_specPara.dblPassBWMin[3]) 
		{
			m_specPara.dblPassBWMin[3]=pstChannelParaSummerize[i].dblFourthPassBWMin;
		}
		// Fifth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFifthPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(25)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblFifthPassBWMin_half>m_specPara.dblPassBWMin_half[4]) 
		{
			m_specPara.dblPassBWMin_half[4]=pstChannelParaSummerize[i].dblFifthPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblFifthPassBWMin>m_specPara.dblPassBWMin[4]) 
		{
			m_specPara.dblPassBWMin[4]=pstChannelParaSummerize[i].dblFifthPassBWMin;
		}
		// Sixth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSixthPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(26)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSixthPassBWMin_half>m_specPara.dblPassBWMin_half[5]) 
		{
			m_specPara.dblPassBWMin_half[5]=pstChannelParaSummerize[i].dblSixthPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblSixthPassBWMin>m_specPara.dblPassBWMin[5]) 
		{
			m_specPara.dblPassBWMin[5]=pstChannelParaSummerize[i].dblSixthPassBWMin;
		}
		// Seventh Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSeventhPassBWMin_half);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(27)),_variant_t(strText));
		strLine += strText + ",";
		if (pstChannelParaSummerize[i].dblSeventhPassBWMin_half>m_specPara.dblPassBWMin_half[6]) 
		{
			m_specPara.dblPassBWMin_half[6]=pstChannelParaSummerize[i].dblSeventhPassBWMin_half;
		}
		if (pstChannelParaSummerize[i].dblSeventhPassBWMin>m_specPara.dblPassBWMin[6]) 
		{
			m_specPara.dblPassBWMin[6]=pstChannelParaSummerize[i].dblSeventhPassBWMin;
		}
		// First Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(28)),_variant_t(strText));
		strLine += strText + ",";
		
		// Second Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(29)),_variant_t(strText));
		strLine += strText + ",";
		
		// Third Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(30)),_variant_t(strText));
		strLine += strText + ",";
		
		// Fourth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFourthPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(31)),_variant_t(strText));
		strLine += strText + ",";
		
		// Fifth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFifthPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(32)),_variant_t(strText));
		strLine += strText + ",";
		
		// Sixth Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSixthPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(33)),_variant_t(strText));
		strLine += strText + ",";
		
		// Seventh Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSeventhPassBWMin);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(34)),_variant_t(strText));
		strLine += strText + ",";
		
		// first port iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstPortISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(35)),_variant_t(strText));
		strLine += strText + ",";
		
		// second port iso 
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondPortISO);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(36)),_variant_t(strText));
		strLine += strText + ",";
		
		// first port stopband 
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstStopband);	
		//	rgMyRge.SetItem(_variant_t((long) (21+i)),_variant_t((long)(37)),_variant_t(strText));
		strLine += strText + ",";
		strText.Format("%.3f",m_dbl1X4WDL);
		//	rgMyRge.SetItem(_variant_t((long) (21)),_variant_t((long)(38)),_variant_t(strText));		
		strLine += strText + "\n";
		strrepw[i+3]=strLine;	
	}
	
	
	//	caTemp.RemoveAll();
	
	strLine.Empty();
	strText.Format("%.3f_50G",m_InitPara.dblISO_First_band);
	strLine += strText + ",";
	
	strText.Format("%.3f_100G",m_InitPara.dblISO_First_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblISO_First_band);
	strLine += strText + ",";
	strText.Format("%.1f_50G",m_InitPara.dblISO_Second_band);
	strLine += strText + ",";
	
	strText.Format("%.1f_100G",m_InitPara.dblISO_Second_band);
	strLine += strText + ",";		
	strText.Format("%.3f",m_InitPara.dblISO_Second_band);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblCrossTalk_First_band);
	strLine += strText + ",";		
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Second_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Third_band);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Fourth_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Fifth_band);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Sixth_band);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblFirstPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblSecondPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblThirdPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblFourthPassband);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblFifthPassband);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblSixthPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblSeventhPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblFirstPassband);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblSecondPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblThirdPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblFourthPassband);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblFifthPassband);
	strLine += strText + ",";		
	
	strText.Format("%.3f",m_InitPara.dblSixthPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblSeventhPassband);
	strLine += strText + ",";
	
	
	strText.Format("%.3f",m_InitPara.dblPortISO_First_band);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblPortISO_Second_band);
	strLine += strText + ",";	
	strText.Format("%.3f",m_InitPara.dblFirststopband);
	strLine += strText + "\n";	
	strrepw[2].Format(",Max.,Min.,(dB),(dB),(dB),Min.,Max.,GHz,%s",strLine);
	
    strrepw[7]="\n";
	strrepw[8]=strcfginfo[2]+"\n";
	strLine.Empty();	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_First_band);
	strLine += strText + ",";
	//	rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(ifirst)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Second_band);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Third_band);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Fourth_band);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Fifth_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_Sixth_band);
	strLine += strText + ",";
	
	strText.Format("%.1f_50G",m_InitPara.dblISO_First_band);
	strLine += strText + ",";
	
	strText.Format("%.1f_100G",m_InitPara.dblISO_First_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblISO_First_band);
	strLine += strText + ",";
	strText.Format("%.1f_50G",m_InitPara.dblISO_Second_band);
	strLine += strText + ",";
	
	strText.Format("%.1f_100G",m_InitPara.dblISO_Second_band);
	strLine += strText + ",";		
	strText.Format("%.3f",m_InitPara.dblISO_Second_band);
	strLine += strText + ",";
	
	strText.Format("%.1f_half",m_InitPara.dblFirstPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblFirstPassband);
	strLine += strText + ",";	
	
	strText.Format("%.1f_half",m_InitPara.dblSecondPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblSecondPassband);
	strLine += strText + ",";	
	
	strText.Format("%.1f_half",m_InitPara.dblThirdPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblThirdPassband);
	strLine += strText + ",";	
	
	strText.Format("%.1f_half",m_InitPara.dblFourthPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblFourthPassband);
	strLine += strText + ",";	
	
	strText.Format("%.1f_half",m_InitPara.dblFifthPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblFifthPassband);
	strLine += strText + ",";	
	
	strText.Format("%.1f_half",m_InitPara.dblSixthPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblSixthPassband);
	strLine += strText + ",";	
	
	strText.Format("%.1f_half",m_InitPara.dblSeventhPassband);
	strLine += strText + ",";	
	strText.Format("%.1f_right",m_InitPara.dblSeventhPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblFirstPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblSecondPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblThirdPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblFourthPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblFifthPassband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblSixthPassband);
	strLine += strText + ",";
	strText.Format("%.3f",m_InitPara.dblSeventhPassband);
	strLine += strText + ",";	
	
	strText.Format("%.3f",m_InitPara.dblFirststopband);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblPortISO_First_band);
	strLine += strText + ",";
	
	strText.Format("%.3f",m_InitPara.dblPortISO_Second_band);
	strLine += strText + "\n";	
	strrepw[9].Format(",(GHz),(GHz),(dB),(dB),(dB),(dB),%s",strLine);
	if (g_basicobj.IsTheFileExist(m_strSWSReportFile))
	{
		int resultindex=0;
		//		UINT nRet = MessageBox("文件存在，是否覆盖？", "提示", MB_OK|MB_OKCANCEL);
		//		if ( nRet == IDOK)
		//		{ 
		//			// 保存对话框
		//		}
		//		else
		//		{
		CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
		CFileFind   find; 
		resultindex=find.FindFile( m_strSWSReportFile); 
		
		// 取消
		CString strnewfile,strnewfile1;
		int nfile=1;
		while (resultindex!=0)
		{
			strnewfile.Format("%s_%d.csv",m_strSWSReportFile.Left(m_strSWSReportFile.GetLength()-4),nfile);
			//strnewfile=m_strScanFileName.Left(m_strScanFileName.GetLength()-4)+"_1.txt";
			resultindex=find.FindFile(strnewfile);
			nfile++;
		}			
		if (!CopyFile(m_strSWSReportFile,strnewfile,FALSE))
		{
			pMainWnd->m_plogDlg->LogInfo("重命名测试文件失败！",COLOR_RED);
			
		}			
		
		//		}
	}
	CStdioFile strrepflie(m_strSWSReportFile,CFile::modeCreate|CFile::modeWrite|CFile::typeText);
	for (int nw=0;nw<10;nw++)
	{
		strrepflie.WriteString(strrepw[nw]);
	}
	int nw = 0;
	for (nw=0;nw<caTemp.GetSize();nw++) 
	{
		if (nw%4==0)
		{
			strrepflie.WriteString("Prot1,"+caTemp.GetAt(nw));
		}
		
	}
	
	for (nw=0;nw<caTemp.GetSize();nw++) 
	{
		if (nw%4==1)
		{
			strrepflie.WriteString("Prot2,"+caTemp.GetAt(nw));
		}
		
	}
	for (nw=0;nw<caTemp.GetSize();nw++) 
	{
		if (nw%4==2)
		{
			strrepflie.WriteString("Prot3,"+caTemp.GetAt(nw));
		}
		
	}
	for (nw=0;nw<caTemp.GetSize();nw++) 
	{
		if (nw%4==3)
		{
			strrepflie.WriteString("Prot4,"+caTemp.GetAt(nw));
		}
		
	}
	strrepflie.Close();
	caTemp.RemoveAll();
	
	
}


BOOL CDataHandleDlg::GetTestDataFromExcel1X4(PChSummerize pstPortParaSummerize, int nPortCount)
{
	CString strText, strLine;
	CString strSummerizeFile; ;
	CStdioFile filecsv;
	CStringArray caTemp;
	int nIndex = 0;
	int nWriteLineIndex = 0, nReplayIndex = 0;
	
	CString strItemName;
	
	CString strvalue[50];
	for (int i = 0 ; i < nPortCount; i++)
	{
		int m=0;
		int n=1;
		char *s=m_strrepvalue[i].GetBuffer(m_strrepvalue[i].GetLength());
		char *p;
		char *d=",";
		
		p = strtok(s,d); 
		while(p)
		{
			strvalue[m].Format("%s",p);
			p=strtok(NULL,d);
			m++;
		} 
		
		// MAXIL
		
		pstPortParaSummerize[i].dblMaxIL= atof(strvalue[n]);n++;
		
		
		pstPortParaSummerize[i].dblMinIL= atof(strvalue[n]);n++;
		
		// Uniforminty
		
		pstPortParaSummerize[i].dblUniforminty= atof(strvalue[n]);n++;
		
		// PDL
		
		pstPortParaSummerize[i].dblPDL= atof(strvalue[n]);n++;
		
		// Ripple
		
		pstPortParaSummerize[i].dblMaxRipple= atof(strvalue[n]);n++;
		// Max Shift
		pstPortParaSummerize[i].dblMaxShift= atof(strvalue[n]);n++;
		//min shift
		pstPortParaSummerize[i].dblMinShift= atof(strvalue[n]);n++;
		
		//  Shift FSR
		
		pstPortParaSummerize[i].dblFSR= atof(strvalue[n]);n++;
		
		
		
		
		// First Adj iso
		
		pstPortParaSummerize[i].dblFirstAdjISO= atof(strvalue[n]);n++;
		
		// Second Adj iso
		
		pstPortParaSummerize[i].dblSecondAdjISO= atof(strvalue[n]);n++;
		
		// Third Adj iso
		
		pstPortParaSummerize[i].dblThirdAdjISO= atof(strvalue[n]);n++;
		
		// Fourth Adj iso
		
		pstPortParaSummerize[i].dblFourthAdjISO=atof(strvalue[n]);n++;
		
		// Fifth Adj iso
		
		pstPortParaSummerize[i].dblFifthAdjISO= atof(strvalue[n]);n++;
		
		// Sixth Adj iso
		
		pstPortParaSummerize[i].dblSixthAdjISO= atof(strvalue[n]);n++;
		
		// First Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblFirstCrossTalkMin= atof(strvalue[n]);n++;
		
		// Second Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblSecondCrossTalkMin= atof(strvalue[n]);n++;
		
		// Third Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblThirdCrossTalkMin= atof(strvalue[n]);n++;
		
		// Fourth Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblFourthCrossTalkMin= atof(strvalue[n]);n++;
		
		// Fifth Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblFifthCrossTalkMin= atof(strvalue[n]);n++;
		
		// Sixth Cross Min Cross Talk
		
		pstPortParaSummerize[i].dblSixthCrossTalkMin= atof(strvalue[n]);n++;
		
		// First Pass band
		
		pstPortParaSummerize[i].dblFirstPassBWMin_half= atof(strvalue[n]);n++;
		
		// Second Pass band
		
		pstPortParaSummerize[i].dblSecondPassBWMin_half= atof(strvalue[n]);n++;
		
		// Third Pass band
		
		pstPortParaSummerize[i].dblThirdPassBWMin_half= atof(strvalue[n]);n++;
		
		// Fourth Pass band
		
		pstPortParaSummerize[i].dblFourthPassBWMin_half= atof(strvalue[n]);n++;
		
		// Fifth Pass band
		
		pstPortParaSummerize[i].dblFifthPassBWMin_half= atof(strvalue[n]);n++;
		
		// Sixth Pass band
		
		pstPortParaSummerize[i].dblSixthPassBWMin_half= atof(strvalue[n]);n++;
		
		// Seventh Pass band
		
		pstPortParaSummerize[i].dblSeventhPassBWMin_half= atof(strvalue[n]);n++;
		
		
		// First Pass band
		
		pstPortParaSummerize[i].dblFirstPassBWMin= atof(strvalue[n]);n++;
		
		// Second Pass band
		
		pstPortParaSummerize[i].dblSecondPassBWMin= atof(strvalue[n]);n++;
		
		// Third Pass band
		
		pstPortParaSummerize[i].dblThirdPassBWMin= atof(strvalue[n]);n++;
		
		// Fourth Pass band
		
		pstPortParaSummerize[i].dblFourthPassBWMin= atof(strvalue[n]);n++;
		
		// Fifth Pass band
		
		pstPortParaSummerize[i].dblFifthPassBWMin= atof(strvalue[n]);n++;
		
		// Sixth Pass band
		
		pstPortParaSummerize[i].dblSixthPassBWMin= atof(strvalue[n]);n++;
		
		// Seventh Pass band
		
		pstPortParaSummerize[i].dblSeventhPassBWMin= atof(strvalue[n]);n++;
		// First Port ISO
		
		pstPortParaSummerize[i].dblFirstPortISO= atof(strvalue[n]);n++;
		// Second Port ISO
		
		pstPortParaSummerize[i].dblSecondPortISO= atof(strvalue[n]);n++;
		// First stopband
		
		pstPortParaSummerize[i].dblFirstStopband= atof(strvalue[n]);n++;
		pstPortParaSummerize[i].dblWDL= atof(strvalue[n]);n++;
		
		
	}
	
	return TRUE;
}

void CDataHandleDlg::fnSaveSummerize1X4(PChSummerize pstChannelParaSummerize)
{
	CString strText, strLine;
	CString strSummerizeFile; ;
	CStdioFile filecsv;
	CStringArray caTemp;
	int nIndex = 0;
	int nWriteLineIndex = 0, nReplayIndex = 0;
	
	for (DWORD i = 0 ; i < file_output->info_channel.index; i++)
	{
		strLine.Empty();
		strLine.Format("%s,%s,%s,", pstChannelParaSummerize[i].pchSN,
			pstChannelParaSummerize[i].pchWorkStation,
			pstChannelParaSummerize[i].pchTemper);
		
		// MAXIL
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMaxIL);
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(5)),_variant_t(strText));		
		strLine += strText + ",";
		
		// MINIL
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMinIL);		
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(6)),_variant_t(strText));
		strLine += strText + ",";
		
		// Uniforminty
		strText.Format("%.3f",pstChannelParaSummerize[i].dblUniforminty);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(15)),_variant_t(strText));
		strLine += strText + ",";
		
		// PDL
		strText.Format("%.3f",pstChannelParaSummerize[i].dblPDL);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(8)),_variant_t(strText));
		strLine += strText + ",";
		
		// Ripple
		strText.Format("%.3f",pstChannelParaSummerize[i].dblMaxRipple);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(7)),_variant_t(strText));
		strLine += strText + ",";
		
		// Max Shift
		strText.Format("%.3f",fabs(pstChannelParaSummerize[i].dblMaxShift));	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(4)),_variant_t(strText));
		strLine += strText + ",";
		
		
		// First Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstAdjISO);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(9)),_variant_t(strText));
		strLine += strText + ",";
		
		// Second Adj iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondAdjISO);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(10)),_variant_t(strText));
		strLine += strText + ",";
		
		// First Port iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstPortISO);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(17)),_variant_t(strText));
		strLine += strText + ",";
		
		// Second Port iso
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondPortISO);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(18)),_variant_t(strText));
		strLine += strText + ",";
		
		// First Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstPassBWMin);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(11)),_variant_t(strText));
		strLine += strText + ",";
		
		// Second Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondPassBWMin);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(12)),_variant_t(strText));
		strLine += strText + ",";
		
		// Third Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdPassBWMin);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(13)),_variant_t(strText));
		strLine += strText + ",";
		
		
		// stop band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstStopband);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(14)),_variant_t(strText));
		strLine += strText + "\n";
		// First Cross Min Cross Talk
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstCrossTalkMin);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(19)),_variant_t(strText));
		strLine += strText + "\n";
		// First Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblFirstPassBWMin_half);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(20)),_variant_t(strText));
		strLine += strText + "\n";
		
		// Second Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblSecondPassBWMin_half);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(21)),_variant_t(strText));
		strLine += strText + "\n";
		
		// Third Pass band
		strText.Format("%.3f",pstChannelParaSummerize[i].dblThirdPassBWMin_half);	
		rgMyRge.SetItem(_variant_t((long) (23+i)),_variant_t((long)(22)),_variant_t(strText));
		strLine += strText + "\n";
		if (0 == nWriteLineIndex)
		{
			caTemp.Add(strLine);
		}
		else if (0 == nReplayIndex)
		{
			caTemp.InsertAt(nWriteLineIndex+1+i, strLine);
		}
		else
		{
			caTemp.SetAt(nReplayIndex-1+i, strLine);
		}
	}
	strText.Format("%.3f",m_dbl1X4WDL);
	rgMyRge.SetItem(_variant_t((long) (23)),_variant_t((long)(16)),_variant_t(strText));		
	
	caTemp.RemoveAll();
	strText.Format("%.3f",m_InitPara.dblISO_First_band);
	rgMyRge.SetItem(_variant_t((long) (30)),_variant_t((long)(9)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblISO_Second_band);
	rgMyRge.SetItem(_variant_t((long) (30)),_variant_t((long)(10)),_variant_t(strText));		
	strText.Format("%.3f",m_InitPara.dblFirstPassband);
	rgMyRge.SetItem(_variant_t((long) (30)),_variant_t((long)(11)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblSecondPassband);
	rgMyRge.SetItem(_variant_t((long) (30)),_variant_t((long)(12)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblThirdPassband);
	rgMyRge.SetItem(_variant_t((long) (30)),_variant_t((long)(13)),_variant_t(strText));		
	strText.Format("%.3f",m_InitPara.dblFirststopband);
	rgMyRge.SetItem(_variant_t((long) (30)),_variant_t((long)(14)),_variant_t(strText));		
	strText.Format("%.3f",m_InitPara.dblPortISO_First_band);
	rgMyRge.SetItem(_variant_t((long) (30)),_variant_t((long)(15)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblPortISO_Second_band);
	rgMyRge.SetItem(_variant_t((long) (30)),_variant_t((long)(16)),_variant_t(strText));		
	
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_First_band);
	rgMyRge.SetItem(_variant_t((long) (30)),_variant_t((long)(17)),_variant_t(strText));		
	strText.Format("%.3f",m_InitPara.dblFirstPassband);
	rgMyRge.SetItem(_variant_t((long) (30)),_variant_t((long)(18)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblSecondPassband);
	rgMyRge.SetItem(_variant_t((long) (30)),_variant_t((long)(19)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblThirdPassband);
	rgMyRge.SetItem(_variant_t((long) (30)),_variant_t((long)(20)),_variant_t(strText));		
	
	
	strText.Format("%.3f",m_InitPara.dblISO_First_band);
	rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(9)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblISO_Second_band);
	rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(10)),_variant_t(strText));		
	strText.Format("%.3f",m_InitPara.dblFirstPassband);
	rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(11)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblSecondPassband);
	rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(12)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblThirdPassband);
	rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(13)),_variant_t(strText));		
	strText.Format("%.3f",m_InitPara.dblFirststopband);
	rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(14)),_variant_t(strText));		
	strText.Format("%.3f",m_InitPara.dblPortISO_First_band);
	rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(17)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblPortISO_Second_band);
	rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(18)),_variant_t(strText));		
	
	
	strText.Format("%.3f",m_InitPara.dblCrossTalk_First_band);
	rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(19)),_variant_t(strText));		
	strText.Format("%.3f",m_InitPara.dblFirstPassband);
	rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(20)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblSecondPassband);
	rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(21)),_variant_t(strText));		
	
	strText.Format("%.3f",m_InitPara.dblThirdPassband);
	rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(22)),_variant_t(strText));		
	
}

double CDataHandleDlg::PortIsoValue(int excel_num, int channel_num, double iso_offset)
{
	DWORD *pdwChannelILArray,*pdwChannelILArrayISO;
	DWORD itu_il_index1;
	DWORD itu_il_index2;
	DWORD loop;
	double dblPortISO=0;
	DWORD max_il = 0;
	DWORD min_il = 100000;
	DWORD dwtemp,dwCurveIndex,dwtempISO;
	
	DWORD	m_dwSampleCount;
	
	
	// get the current curve index
	dwCurveIndex		=	il[channel_num].m_dwPortIndex;
	pdwChannelILArray	=	file_output->info_channel.point[dwCurveIndex];
	pdwChannelILArrayISO=  file_output->info_channel.point[abs((long)dwCurveIndex-1)];
	//double*	pdblWavelengthArray	= file_output->point_Fre;
	double*	pdblWavelengthArray;
	if (m_bP1P2)
	{
		if (channel_num%2==0)
		{
			pdblWavelengthArray = file_output->point_Fre;
		}
		else
		{
			pdblWavelengthArray = file_output->point_Fre2;
		}
	}
	else
	{
		pdblWavelengthArray = file_output->point_Fre;
	}
	m_dwSampleCount = file_output->point_head->m_8164ScanParam.m_dwSampleCount;
	// left index wavelength
	itu_il_index1 = IL_ITU((itu[excel_num].value - iso_offset),channel_num)-1;
	// right index wavelength
	itu_il_index2 = IL_ITU((itu[excel_num].value + iso_offset),channel_num);
	
	// Compare and exchange the left and right index wavelength
	// It is uselessful here
	if(itu_il_index1 > itu_il_index2)
	{
		loop = itu_il_index1;
		itu_il_index1 = itu_il_index2;
		itu_il_index2 = loop;
	}
	
	// find the max value from the left index to the rigth index
	for(loop = itu_il_index1; loop <= itu_il_index2; loop++)
	{
		dwtemp = *(pdwChannelILArray + loop);
		dwtempISO=*(pdwChannelILArrayISO+m_dwSampleCount + loop);
		if (max_il < dwtemp)
		{
			max_il = dwtemp;
		}
		if (min_il > dwtempISO)
		{
			min_il = dwtempISO;
		}
	}
	
	dblPortISO = min_il/1000.0-max_il/1000.0;
	
	return dblPortISO;
}

void CDataHandleDlg::OnDoReport() 
{
	// TODO: Add your control notification handler code here
	
	CString     strRawDataFileName, strErrMsg;
	CString     strFileName = "", strTemp;
	
	CString		strTempSN, strTempWorkStation, strTemper;
	struct      tm*  pTime = NULL;
	PChSummerize pstChannelParaSummerize = NULL;
	
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	ZeroMemory(&TotalTestData,sizeof(TotalTestData));
	ZeroMemory(il, MAX_PATH* sizeof(info_il));
	g_bprocess =TRUE;
	m_dbl1X4WDL=1000;
	m_dblWDL=1000;
	UpdateData(TRUE);
	m_bsigle=TRUE;
	
	m_strScanRawFile=m_strdatepath;//分析的数据文件名
	
	try
	{
		//init globe para field
		UpdateData(TRUE);
		
		if(!GetReportParameter())
		{
			throw "读取ReportParameter.ini失败!";
		}
		
		InitAllGlobePoint();
		//通过原始扫描文件获得导表后文件名
		m_strSWSReportFile = m_strScanRawFile;
		
		int nPos;
		nPos = m_strSWSReportFile.Replace(".txt",".csv");
		if (nPos ==0) 
		{
			AfxMessageBox("获得导表文件名错误");
			return ;
		}
		
		
		
		if (!g_basicobj.IsTheFileExist(m_strScanRawFile))
		{
			throw"扫描原始文件不存在，请确认";
		}
		
		//判断统一导表模板是否存在，并赋值统一导表模板到指定路径下
        strTemp = pMainWnd->m_basicoper.ExtractFilePath();
		
		strReportTemplate.Format("%s\\config\\ExcelTemplate\\Template.csv",g_chrcfgpath);
		
		if (!pMainWnd->m_basicoper.IsTheFileExist(strReportTemplate))
		{
			throw "导表模板不存在，请确认后重新导表!";
		}
		
		
		//		if (!CopyFile(strReportTemplate,m_strSWSReportFile,FALSE))
		//		{
		//			throw "复制模板到相应路径下错误";
		//		}
		//		
		
		
		if(!GetOrigenalDataFromTxt(m_strScanRawFile, strErrMsg))
		{
			throw "读取SWS扫描原始数据错误";
		}
		
		pstChannelParaSummerize = new STChSummerize[file_output->info_channel.index];
		ZeroMemory(pstChannelParaSummerize, file_output->info_channel.index*sizeof(STChSummerize));
		for (DWORD i = 0; i < file_output->info_channel.index; i++)
		{			
			pstChannelParaSummerize[i].dblMinIL		=	1000;
			pstChannelParaSummerize[i].dblavgMinIL		=	1000;
			pstChannelParaSummerize[i].dblMinRipple	=	1000;
			pstChannelParaSummerize[i].dblMaxShift	=	-1000;
			pstChannelParaSummerize[i].dblMinShift	=	1000;
			pstChannelParaSummerize[i].dblWDL		=	1000;
			pstChannelParaSummerize[i].dblFirstPortISO	=	1000;
			pstChannelParaSummerize[i].dblSecondPortISO	=	1000;
			
			pstChannelParaSummerize[i].dblFirstAdjISO	=	1000;
			pstChannelParaSummerize[i].dblSecondAdjISO	=	1000;
			pstChannelParaSummerize[i].dblThirdAdjISO	=	1000;
			pstChannelParaSummerize[i].dblFourthAdjISO	=	1000;
			pstChannelParaSummerize[i].dblFifthAdjISO	=	1000;
			pstChannelParaSummerize[i].dblSixthAdjISO	=	1000;
			
			pstChannelParaSummerize[i].dblFirstPassBWMin_half		=	1000;
			pstChannelParaSummerize[i].dblSecondPassBWMin_half		=	1000;
			pstChannelParaSummerize[i].dblThirdPassBWMin_half		=	1000;
			
			pstChannelParaSummerize[i].dblFourthPassBWMin_half		=	-1000;
			pstChannelParaSummerize[i].dblFifthPassBWMin_half		=	-1000;
			pstChannelParaSummerize[i].dblSixthPassBWMin_half		=	-1000;
			pstChannelParaSummerize[i].dblSeventhPassBWMin_half		=	-1000;
			
			pstChannelParaSummerize[i].dblFirstStopband              =   1000;
			pstChannelParaSummerize[i].dblSecondStopband              =   1000;
			pstChannelParaSummerize[i].dblFirstPassBWMin		=	1000;
			pstChannelParaSummerize[i].dblSecondPassBWMin		=	1000;
			pstChannelParaSummerize[i].dblThirdPassBWMin		=	1000;
			
			pstChannelParaSummerize[i].dblFourthPassBWMin		=	-1000;
			pstChannelParaSummerize[i].dblFifthPassBWMin		=	-1000;
			pstChannelParaSummerize[i].dblSixthPassBWMin		=	-1000;
			pstChannelParaSummerize[i].dblSeventhPassBWMin		=-	1000;
			pstChannelParaSummerize[i].dblFirstCrossTalkMin		=	1000;
			pstChannelParaSummerize[i].dblSecondCrossTalkMin	=	1000;
			pstChannelParaSummerize[i].dblThirdCrossTalkMin		=	1000;
			pstChannelParaSummerize[i].dblFourthCrossTalkMin	=	1000;
			pstChannelParaSummerize[i].dblFifthCrossTalkMin		=	1000;
			pstChannelParaSummerize[i].dblSixthCrossTalkMin		=	1000;
			
		}
		
		// initialize the ITU wavelength and frequency firstly
		InitializeITUInfo();
		
		// find the min and max value
		MinMaxIL();
		// calculate the center wavelength @0.5db
		CwValue(0);
		// calculate the center wavelength @1db
		CwValue(1);
		// calculate the center wavelength @3db
		CwValue(2);
		// calculate the center wavelength @10db
		CwValue(3);
		// calculate the center wavelength @17.5db
		CwValue(4);
		// calculate the center wavelength @20db
		CwValue(5);	
		// calculate the center wavelength @25db
		CwValue(6);
		//
		CwValue(7);
		if (m_InitPara.dwTotalChannel<2) 
		{
		}
		else
		{
			CwstopValue(0);
		}
		// calculate the ITU value 
		ItuValue();
		
		if (!ExcelValue())
		{
			throw "计算要写入模板的计算参数错误";
		}
		
		//		if(!InitializeExcel())
		//		{
		//			throw "打开Excel模板错误";
		//		}
		if (m_bfourline)
		{
			WriteDataToExcel1X4(pstChannelParaSummerize);
			//	fnSaveSummerize1X4(pstChannelParaSummerize);
		}
		else
		{
			WriteDataToExcel(pstChannelParaSummerize);
			//	fnSaveSummerize(pstChannelParaSummerize);
		}
		
		
		ReleaseAllGlobePoint();
		 pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
	pMainWnd->m_plogDlg->LogInfo("导表数据完成",COLOR_BLUE);
	ShellExecute(this->m_hWnd, "open", m_strSWSReportFile, NULL, NULL, SW_SHOW);
		
	}
	catch(char* strErrorMessage)
	{
       	pMainWnd->m_plogDlg->LogInfo(strErrorMessage,COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox(strErrorMessage,"提示",MB_OK);
	}
	catch(...)
	{
		pMainWnd->m_plogDlg->LogInfo("出现未知错误",COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox("出现未知错误","提示",MB_OK);
	}
	
	if (pstChannelParaSummerize != NULL)
	{
		delete [] pstChannelParaSummerize;
		pstChannelParaSummerize = NULL;
	}
	
	//	ReleaseExcel();
	
	UpdateData(FALSE);
	g_bprocess = FALSE;
   
}

void CDataHandleDlg::Oninifilepath() 
{
	// TODO: Add your control notification handler code here
	//	CFileDialog FDlg(TRUE , NULL , NULL , OFN_HIDEREADONLY , "所有文件(*.*) |*.*||" );
	//获得ini文件夹路径
    CString strinifile;
    strinifile.Format("%s//config//SystemConfig.ini",g_chrcfgpath);
	int error=0;
	error =GetPrivateProfileString("SystemConfig", "iniPath", "", g_chrreportinipath, sizeof(g_chrreportinipath), strinifile);
	if (error < 1)
	{
		MessageBox("读取config 路径文件出错!", "ERROR", MB_ICONERROR);
		return ;
	}
	CFileDialog	dlgFile(TRUE);
	CString		strTemp;
	dlgFile.m_ofn.lpstrFilter = "All File(*.*) |*.*||";
	//"All File (*.*)\x0*.*";
	dlgFile.m_ofn.lpstrTitle = "Plese select ini file";
	
	strTemp.Format("%s", g_chrreportinipath);
	dlgFile.m_ofn.lpstrInitialDir = strTemp;
	if(dlgFile.DoModal() == IDOK)
	{              
		m_strconfigpath = dlgFile.GetPathName();
		UpdateData(false); 
		
	}
}

void CDataHandleDlg::Onopendatefilepath() 
{
	// TODO: Add your control notification handler code here
	CFileDialog FDlg(TRUE , NULL , NULL , OFN_HIDEREADONLY , "所有文件(*.*) |*.*||" );
	if(FDlg.DoModal() == IDOK)
	{              
		m_strdatepath = FDlg.GetPathName();
		UpdateData(false); 
		
	}
}

void CDataHandleDlg::OnTDL() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	PChSummerize pstChannelParaSummerize = NULL;
	m_bsigle=false;
	m_dwISOcheck=0;
	ZeroMemory(m_dbladjISO,sizeof(m_dbladjISO));
	if(!GetReportParameter())
	{
		throw "读取ReportParameter.ini失败!";
	}
	int nPortCount;
	CString strMsg;
	g_bprocess = TRUE;
	m_bmux=TRUE;
	try
	{
		m_ctrlList.ResetContent();
		ZeroMemory(m_dblavgIL, 600*sizeof(double));
		
		for (int it=0;it<3;it++) 
		{
			switch(it)
			{
			case 0:
				m_dbSetTemp=0;
				break;
			case 1:
				m_dbSetTemp=65;
				break;
			case 2:
				m_dbSetTemp=23;
				break;
			default:
				m_dbSetTemp=23;
			}
           	//获得导表后文件名
			if (!GetSWSScanSavePath(m_strSWSReportFile))
			{			
				throw "获得SWS导表文件名错误";
			}
			if (!g_basicobj.IsTheFileExist(m_strSWSReportFile))
			{
				if (it==0)
				{
					m_dbSetTemp=-5;
					if (!GetSWSScanSavePath(m_strSWSReportFile))
					{			
						throw "获得SWS导表文件名错误";
					}
					if (!g_basicobj.IsTheFileExist(m_strSWSReportFile))
					{
						
						throw"低温没找到-5或者0度的导表后文件，请确认";
					}
				}
				if (it==1)
				{
					m_dbSetTemp=70;
					if (!GetSWSScanSavePath(m_strSWSReportFile))
					{			
						throw "获得SWS导表文件名错误";
					}
					if (!g_basicobj.IsTheFileExist(m_strSWSReportFile))
					{
						m_dbSetTemp=60;
						if (!GetSWSScanSavePath(m_strSWSReportFile))
						{			
							throw "获得SWS导表文件名错误";
						}
						if (!g_basicobj.IsTheFileExist(m_strSWSReportFile))
						{
							throw"高温没找到60或者65度或70度的导表后文件，请确认";
						}
					}
				}
				if (it==2)
				{
					m_dbSetTemp=25;
					if (!GetSWSScanSavePath(m_strSWSReportFile))
					{			
						throw "获得SWS导表文件名错误";
					}
					if (!g_basicobj.IsTheFileExist(m_strSWSReportFile))
					{
						
						throw"常温没找到23或者25度的导表后文件，请确认";
					}
				}
				
			}
			//读取导表模板中的数据
			//			if (!InitializeExcel())
			//			{
			//				throw "初始化Excel模板错误";
			//			}
			CString strwantstr,strtemp;
			CStdioFile strrepfile(m_strSWSReportFile,CFile::modeRead|CFile::typeText);
			
			Range range;
			VARIANT varItemName;	
			CString strItemName;
			if (m_pStepShow->b1x4flag)
			{
				double dblccf=0,dblshift=0;
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				//9
				strrepfile.ReadString(strtemp);
				AfxExtractSubString(strwantstr,strtemp,1,',');
				dblccf= atof(strwantstr);
				AfxExtractSubString(strwantstr,strtemp,2,',');
				dblshift= atof(strwantstr);
				
				m_dblfirstITU[it]=dblccf-dblshift;
				for (int iport=0;iport<4;iport++)
				{	
					for (int irow=0;irow<m_nTotalChanel/4;irow++) 
					{
						
						AfxExtractSubString(strwantstr,strtemp,1,',');
						m_dblccf[irow+iport*50]=atof(strwantstr);
						AfxExtractSubString(strwantstr,strtemp,5,',');
						m_dblavgIL[it][irow+iport*50]= atof(strwantstr);						
						
						strrepfile.ReadString(strtemp);
						
					}			
					
				}
			}
			else
			{
				double dblccf=0,dblshift=0;
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);			
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				//9
				strrepfile.ReadString(strtemp);
				AfxExtractSubString(strwantstr,strtemp,0,',');
				dblccf= atof(strwantstr);
				AfxExtractSubString(strwantstr,strtemp,1,',');
				dblshift= atof(strwantstr);
				
				m_dblfirstITU[it]=dblccf-dblshift;
				
				
				for (int irow=0;irow<m_nTotalChanel/2+1;irow++) 
				{
					AfxExtractSubString(strwantstr,strtemp,0,',');
					m_dblccf[irow]=atof(strwantstr);
					AfxExtractSubString(strwantstr,strtemp,4,',');
					m_dblavgIL[it][irow]= atof(strwantstr);
					
					strrepfile.ReadString(strtemp);
				}
				strrepfile.ReadString(strtemp);
				int irow = 0;
				for ( irow=0;irow<m_nTotalChanel/2+1;irow++) 
				{
					AfxExtractSubString(strwantstr,strtemp,0,',');
					m_dblccf[irow+100]=atof(strwantstr);
					AfxExtractSubString(strwantstr,strtemp,4,',');
					m_dblavgIL[it][irow+100]= atof(strwantstr);
					
					strrepfile.ReadString(strtemp);
					
				}
				
			}
			//	ReleaseExcel();
			strrepfile.Close();
			
			if (m_InitPara.bISOON)
			{
				CString strwantstr,strtemp;
				CString strfilename1,strfilename2;
				//demux放在第二位置
				if (-1!=m_strSWSReportFile.Find("Demux"))
				{
					strfilename1=m_strSWSReportFiletwo;
					strfilename2=m_strSWSReportFile;
				}
				else
				{
					strfilename1=m_strSWSReportFile;
					strfilename2=m_strSWSReportFiletwo;
				}
				CStdioFile strrepfile(strfilename2,CFile::modeRead|CFile::typeText);
				
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				strrepfile.ReadString(strtemp);
				
				//AJ ISO
				double dbliso[4];
				double dblminiso=100;
				for (int nr=0;nr<4;nr++)
				{
					strrepfile.ReadString(strtemp);
					AfxExtractSubString(strwantstr,strtemp,8+m_InitPara.dwISOindex*3,',');
					dbliso[nr]= atof(strwantstr);
					if (dbliso[nr]<dblminiso)
					{
						dblminiso=dbliso[nr];
					}
					
				}
				m_dbladjISO[it][1]=dblminiso;				
				strrepfile.Close();
				CStdioFile strrepfile1(strfilename1,CFile::modeRead|CFile::typeText);
				
				strrepfile1.ReadString(strtemp);
				strrepfile1.ReadString(strtemp);
				strrepfile1.ReadString(strtemp);
				dblminiso=100;
				int nr = 0;
				for ( nr=0;nr<4;nr++)
				{
					strrepfile1.ReadString(strtemp);
					AfxExtractSubString(strwantstr,strtemp,8+m_InitPara.dwISOindex,',');
					dbliso[nr]= atof(strwantstr);
					if (dbliso[nr]<dblminiso)
					{
						dblminiso=dbliso[nr];
					}
					
				}
				m_dbladjISO[it][0]=dblminiso;
				strrepfile1.Close();							
				
			}
		}
		
		if (fabs(m_dblfirstITU[0]-m_dblfirstITU[1])>0.01)
		{
			throw "0度和65度的导表结果ITU不对齐，请检查！";
		}
		if (fabs(m_dblfirstITU[0]-m_dblfirstITU[2])>0.01)
		{
			throw "0度和23度的导表结果ITU不对齐，请检查！";
		}
		CString strTDLfile;
		strTDLfile=m_strSWSReportFile.Left(m_strSWSReportFile.GetLength()-4)+"_TDL.csv";
		CStdioFile TDLfile(strTDLfile,CFile::modeCreate|CFile::modeWrite|CFile::typeText);
		TDLfile.WriteString("Port,TDL(dB)\n");
		//		if (!InitializeExcel())
		//		{
		//			throw "初始化Excel模板错误";
		//		}
		Range range;
		VARIANT varItemName;	
		CString strItemName,strtemp;
		CStringArray cstrtdl;
		if (m_pStepShow->b1x4flag)
		{
			double dblmaxtdl=-100,dblmintdl=-100,dblmaxtdl2=-100,dblmintdl2=-100;	
			double dblmaxtdl3=-100,dblmintdl3=-100,dblmaxtdl4=-100,dblmintdl4=-100;
			for (int irow=0;irow<m_nTotalChanel/4;irow++)
			{
				double dbltempilmaxmax=-1000,dbltempilmaxmin=100,dbltempilminmax=-1000,dbltempilminmin=100,dblmaxildiff=0,dblminildiff=0;
				
				double dbltempilmaxmax2=-1000,dbltempilmaxmin2=100,dbltempilminmax2=-1000,dbltempilminmin2=100,dblmaxildiff2=0,dblminildiff2=0;
				double dbltempilmaxmax3=-1000,dbltempilmaxmin3=100,dbltempilminmax3=-1000,dbltempilminmin3=100,dblmaxildiff3=0,dblminildiff3=0;
				
				double dbltempilmaxmax4=-1000,dbltempilmaxmin4=100,dbltempilminmax4=-1000,dbltempilminmin4=100,dblmaxildiff4=0,dblminildiff4=0;
				if (m_InitPara.bTDLtoall)
				{
					for(int i=0;i<3;i++)
					{
						if (m_dblavgIL[i][irow]>dbltempilmaxmax)
						{
							dbltempilmaxmax=m_dblavgIL[i][irow];
						}
						if (m_dblavgIL[i][irow]<dbltempilmaxmin)
						{
							dbltempilmaxmin=m_dblavgIL[i][irow];
						}
						dblmaxildiff=dbltempilmaxmax-dbltempilmaxmin;
						if (dblmaxtdl<dblmaxildiff)
						{
							dblmaxtdl=dblmaxildiff;
						}				
						
						if (m_dblavgIL[i][irow+50]>dbltempilmaxmax2)
						{
							dbltempilmaxmax2=m_dblavgIL[i][irow+50];
						}
						if (m_dblavgIL[i][irow+50]<dbltempilmaxmin2)
						{
							dbltempilmaxmin2=m_dblavgIL[i][irow+50];
						}
						dblmaxildiff2=dbltempilmaxmax2-dbltempilmaxmin2;
						if (dblmaxtdl2<dblmaxildiff2)
						{
							dblmaxtdl2=dblmaxildiff2;
						}				
						
						if (m_dblavgIL[i][irow+100]>dbltempilmaxmax3)
						{
							dbltempilmaxmax3=m_dblavgIL[i][irow+100];
						}
						if (m_dblavgIL[i][irow+100]<dbltempilmaxmin3)
						{
							dbltempilmaxmin3=m_dblavgIL[i][irow+100];
						}
						dblmaxildiff3=dbltempilmaxmax3-dbltempilmaxmin3;
						if (dblmaxtdl3<dblmaxildiff3)
						{
							dblmaxtdl3=dblmaxildiff3;
						}
						if (m_dblavgIL[i][irow+150]>dbltempilmaxmax4)
						{
							dbltempilmaxmax4=m_dblavgIL[i][irow+150];
						}
						if (m_dblavgIL[i][irow+150]<dbltempilmaxmin4)
						{
							dbltempilmaxmin4=m_dblavgIL[i][irow+150];
						}
						dblmaxildiff4=dbltempilmaxmax4-dbltempilmaxmin4;
						if (dblmaxtdl4<dblmaxildiff4)
						{
							dblmaxtdl4=dblmaxildiff4;
						}
						
					}
				}
				else
				{
					if (fabs(m_dblavgIL[0][irow]-m_dblavgIL[2][irow]) >fabs(m_dblavgIL[1][irow]-m_dblavgIL[2][irow]))
					{
						dblmaxildiff=fabs(m_dblavgIL[0][irow]-m_dblavgIL[2][irow]);
					}
					else
					{
						dblmaxildiff=fabs(m_dblavgIL[1][irow]-m_dblavgIL[2][irow]);
						
					}
					if (dblmaxtdl<dblmaxildiff)
					{
						dblmaxtdl=dblmaxildiff;
					}	
					if (fabs(m_dblavgIL[0][irow+50]-m_dblavgIL[2][irow+50]) >fabs(m_dblavgIL[1][irow+50]-m_dblavgIL[2][irow+50]))
					{
						dblmaxildiff2=fabs(m_dblavgIL[0][irow+50]-m_dblavgIL[2][irow+50]);
					}
					else
					{
						dblmaxildiff2=fabs(m_dblavgIL[1][irow+50]-m_dblavgIL[2][irow+50]);
						
					}
					if (dblmaxtdl2<dblmaxildiff2)
					{
						dblmaxtdl2=dblmaxildiff2;
					}	
					if (fabs(m_dblavgIL[0][irow+100]-m_dblavgIL[2][irow+100]) >fabs(m_dblavgIL[1][irow+100]-m_dblavgIL[2][irow+100]))
					{
						dblmaxildiff3=fabs(m_dblavgIL[0][irow+100]-m_dblavgIL[2][irow+100]);
					}
					else
					{
						dblmaxildiff3=fabs(m_dblavgIL[1][irow+100]-m_dblavgIL[2][irow+100]);
						
					}
					if (dblmaxtdl3<dblmaxildiff3)
					{
						dblmaxtdl3=dblmaxildiff3;
					}
					if (fabs(m_dblavgIL[0][irow+150]-m_dblavgIL[2][irow+150]) >fabs(m_dblavgIL[1][irow+150]-m_dblavgIL[2][irow+150]))
					{
						dblmaxildiff4=fabs(m_dblavgIL[0][irow+150]-m_dblavgIL[2][irow+150]);
					}
					else
					{
						dblmaxildiff4=fabs(m_dblavgIL[1][irow+150]-m_dblavgIL[2][irow+150]);
						
					}
					if (dblmaxtdl4<dblmaxildiff4)
					{
						dblmaxtdl4=dblmaxildiff4;
					}
				}
				
				strtemp.Format("%.3f,%.3f\n",m_dblccf[irow],dblmaxildiff);
				cstrtdl.Add(strtemp);
				strtemp.Format("%.3f,%.3f\n",m_dblccf[irow+50],dblmaxildiff2);
				cstrtdl.Add(strtemp);
				strtemp.Format("%.3f,%.3f\n",m_dblccf[irow+100],dblmaxildiff3);
				cstrtdl.Add(strtemp);
				strtemp.Format("%.3f,%.3f\n",m_dblccf[irow+150],dblmaxildiff4);
				cstrtdl.Add(strtemp);
				
				
				
			}
			
			strItemName.Format("%.3f",dblmaxtdl);
			m_dblTDL[0]=dblmaxtdl;
			
			strtemp.Format("1,%s\n",strItemName);
			TDLfile.WriteString(strtemp);
			//rgMyRge.SetItem(_variant_t((long) (23)),_variant_t((long)(23)),_variant_t(strItemName));		
			
			
			strItemName.Format("%.3f",dblmaxtdl2);
			m_dblTDL[1]=dblmaxtdl2;
			
			strtemp.Format("2,%s\n",strItemName);
			TDLfile.WriteString(strtemp);
			//	rgMyRge.SetItem(_variant_t((long) (24)),_variant_t((long)(23)),_variant_t(strItemName));
			
			
			strItemName.Format("%.3f",dblmaxtdl3);
			m_dblTDL[2]=dblmaxtdl3;
			
			strtemp.Format("3,%s\n",strItemName);
			TDLfile.WriteString(strtemp);
			//rgMyRge.SetItem(_variant_t((long) (25)),_variant_t((long)(23)),_variant_t(strItemName));		
			
			
			strItemName.Format("%.3f",dblmaxtdl4);
			m_dblTDL[3]=dblmaxtdl4;
			
			strtemp.Format("4,%s\n",strItemName);
			TDLfile.WriteString(strtemp);
			TDLfile.WriteString("CCF,TDL_MAX\n");
			TDLfile.WriteString("port1\n");
			int irow = 0;
			for (irow=0;irow<m_nTotalChanel;irow++)
			{
				if (irow%4==0)
				{
					TDLfile.WriteString(cstrtdl.GetAt(irow));
				}
			}
			TDLfile.WriteString("port2\n");
			for ( irow=0;irow<m_nTotalChanel;irow++)
			{
				if (irow%4==1)
				{
					TDLfile.WriteString(cstrtdl.GetAt(irow));
				}
			}
			TDLfile.WriteString("port3\n");
			for ( irow=0;irow<m_nTotalChanel;irow++)
			{
				if (irow%4==2)
				{
					TDLfile.WriteString(cstrtdl.GetAt(irow));
				}
			}
			TDLfile.WriteString("port4\n");
			for ( irow=0;irow<m_nTotalChanel;irow++)
			{
				if (irow%4==3)
				{
					TDLfile.WriteString(cstrtdl.GetAt(irow));
				}
			}
			
		}
		else
		{
			
			double dblmaxtdl=-100,dblmintdl=-100,dblmaxtdl2=-100,dblmintdl2=-100;	
			
			for (int irow=0;irow<m_nTotalChanel/2+1;irow++)
			{
				double dbltempilmaxmax=-1000,dbltempilmaxmin=100,dbltempilminmax=-1000,dbltempilminmin=100,dblmaxildiff=0,dblminildiff=0;
				
				double dbltempilmaxmax2=-1000,dbltempilmaxmin2=100,dbltempilminmax2=-1000,dbltempilminmin2=100,dblmaxildiff2=0,dblminildiff2=0;
				if (m_InitPara.bTDLtoall) 
				{
					for(int i=0;i<3;i++)
					{
						if (m_dblavgIL[i][irow]>dbltempilmaxmax)
						{
							dbltempilmaxmax=m_dblavgIL[i][irow];
						}
						if (m_dblavgIL[i][irow]<dbltempilmaxmin)
						{
							dbltempilmaxmin=m_dblavgIL[i][irow];
						}
						dblmaxildiff=dbltempilmaxmax-dbltempilmaxmin;
						if (dblmaxtdl<dblmaxildiff)
						{
							dblmaxtdl=dblmaxildiff;
						}				
						
						if (m_dblavgIL[i][irow+100]>dbltempilmaxmax2)
						{
							dbltempilmaxmax2=m_dblavgIL[i][irow+100];
						}
						if (m_dblavgIL[i][irow+100]<dbltempilmaxmin2)
						{
							dbltempilmaxmin2=m_dblavgIL[i][irow+100];
						}
						dblmaxildiff2=dbltempilmaxmax2-dbltempilmaxmin2;
						if (dblmaxtdl2<dblmaxildiff2)
						{
							dblmaxtdl2=dblmaxildiff2;
						}
						
					}
				}
				else
				{
					if (fabs(m_dblavgIL[0][irow]-m_dblavgIL[2][irow]) >fabs(m_dblavgIL[1][irow]-m_dblavgIL[2][irow]))
					{
						dblmaxildiff=fabs(m_dblavgIL[0][irow]-m_dblavgIL[2][irow]);
					}
					else
					{
						dblmaxildiff=fabs(m_dblavgIL[1][irow]-m_dblavgIL[2][irow]);
						
					}
					if (dblmaxtdl<dblmaxildiff)
					{
						dblmaxtdl=dblmaxildiff;
					}	
					if (fabs(m_dblavgIL[0][irow+100]-m_dblavgIL[2][irow+100]) >fabs(m_dblavgIL[1][irow+100]-m_dblavgIL[2][irow+100]))
					{
						dblmaxildiff2=fabs(m_dblavgIL[0][irow+100]-m_dblavgIL[2][irow+100]);
					}
					else
					{
						dblmaxildiff2=fabs(m_dblavgIL[1][irow+100]-m_dblavgIL[2][irow+100]);
						
					}
					if (dblmaxtdl2<dblmaxildiff2)
					{
						dblmaxtdl2=dblmaxildiff2;
					}	
					
				}
				
				strtemp.Format("%.3f,%.3f\n",m_dblccf[irow],dblmaxildiff);
				cstrtdl.Add(strtemp);
				strtemp.Format("%.3f,%.3f\n",m_dblccf[irow+100],dblmaxildiff2);
				cstrtdl.Add(strtemp);
				
			}
			strItemName.Format("%.3f",dblmaxtdl);
			m_dblTDL[0]=dblmaxtdl;
			
			strtemp.Format("1,%s\n",strItemName);
			TDLfile.WriteString(strtemp);		
			
			
			strItemName.Format("%.3f",dblmaxtdl2);
			m_dblTDL[1]=dblmaxtdl2;
			
			strtemp.Format("2,%s\n",strItemName);
			TDLfile.WriteString(strtemp);
			TDLfile.WriteString("CCF,TDL_MAX\n");
			TDLfile.WriteString("port1\n");
			int irow = 0;
			for (irow=0;irow<m_nTotalChanel;irow++)
			{
				if (irow%2==0)
				{
					TDLfile.WriteString(cstrtdl.GetAt(irow));
				}
			}
			TDLfile.WriteString("port2\n");
			for ( irow=0;irow<m_nTotalChanel;irow++)
			{
				if (irow%2==1)
				{
					TDLfile.WriteString(cstrtdl.GetAt(irow));
				}
			}
			//rgMyRge.SetItem(_variant_t((long) (22)),_variant_t((long)(39)),_variant_t(strItemName));		
		}
		//	ShowInfoToListBox("获得导表数据成功");
		TDLfile.Close();
		//	ReleaseExcel();
		
		if (m_InitPara.bISOON)
		{
			m_dbladjISO[3][0]=100;
			m_dbladjISO[3][1]=100;
			for (int nit=0;nit<3;nit++)
			{
                if (m_dbladjISO[nit][0]<m_dbladjISO[3][0]) 
				{
					m_dbladjISO[3][0]=m_dbladjISO[nit][0];
                }
				if (m_dbladjISO[nit][1]<m_dbladjISO[3][1]) 
				{
					m_dbladjISO[3][1]=m_dbladjISO[nit][1];
                }
			}
			
			if ((m_dbladjISO[3][0]>m_InitPara.dblmuxiso)&&(m_dbladjISO[3][1]>m_InitPara.dbldemuxiso)) 
			{
				m_dwISOcheck=1;
			}
			else
			{
				if (m_dbladjISO[3][0]>m_dbladjISO[3][1]) 
				{
					m_dbladjISO[4][0]=m_dbladjISO[3][1];
					m_dbladjISO[4][1]=m_dbladjISO[3][0];
					if ((m_dbladjISO[4][0]>m_InitPara.dblmuxiso)&&(m_dbladjISO[4][1]>m_InitPara.dbldemuxiso)) 
					{
						strMsg.Format("测试（demux:%.2f,mux:%.2f）需要换线才满足ISO配置的条件（demux:%.2f,mux:%.2f），请检查ISO数据和换线测试",m_dbladjISO[3][1],m_dbladjISO[3][0],m_InitPara.dbldemuxiso,m_InitPara.dblmuxiso);
						AfxMessageBox(strMsg);
					}
					else
					{
						strMsg.Format("ISO测试（demux:%.2f,mux:%.2f）不满足配置的条件（demux:%.2f,mux:%.2f），请检查ISO数据",m_dbladjISO[3][1],m_dbladjISO[3][0],m_InitPara.dbldemuxiso,m_InitPara.dblmuxiso);
						AfxMessageBox(strMsg);
						
					}
				}
				else
				{
					strMsg.Format("ISO测试（demux:%.2f,mux:%.2f）不满足配置的条件（demux:%.2f,mux:%.2f），请检查ISO数据",m_dbladjISO[3][1],m_dbladjISO[3][0],m_InitPara.dbldemuxiso,m_InitPara.dblmuxiso);
					AfxMessageBox(strMsg);
					
				}
			}
			
			m_pStepShow->nstart=8;
			m_pStepShow->nstop=9;
			
			int nstart=m_pStepShow->nstart;
			//获得Excel导表数据后复制给定义的数据结构体
			//for (int i=0;i<m_pStepShow->nPortCount;i++)
			for (int i=nstart;i<m_pStepShow->nstop;i++)
			{
				// m_pStepShow->stData.nParamCount.
				
				for(int j=0;j<m_pStepShow->stData[i].nParamCount;j++)
				{
					
					
					if (m_dwISOcheck>0)
					{
						if (m_pStepShow->stData[i].stParamDef[j].strName == "ISO")
						{
							
							m_pStepShow->stData[i].stParamDef[j].dbValue = m_dwISOcheck;
							//根据不同测试步骤，保存不同数据到XML文件中
							if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"room",m_pStepShow)) 
							{
								throw"保存测试数据到无纸化模板中错误";	
							}
						}	
					}
				}
				
			}
			
		}
		
		//-----------------
		if (m_pStepShow->nPortCount>2)
		{
			if (m_pStepShow->nPortCount>4) 
			{
				if (!m_bmux)
				{
					m_pStepShow->nstart=0;
					m_pStepShow->nstop=4;
				}
				else
				{
					m_pStepShow->nstart=4;
					m_pStepShow->nstop=8;
				}
				
			}
			else
			{
				if (m_pStepShow->b1x4flag)
				{
					m_pStepShow->nstart=0;
					m_pStepShow->nstop=m_pStepShow->nPortCount;
				}
				else
				{
					if (!m_bmux)
					{
						m_pStepShow->nstart=0;
						m_pStepShow->nstop=2;
					}
					else
					{
						m_pStepShow->nstart=2;
						m_pStepShow->nstop=4;
					}
					if (pMainWnd->m_bAllCH)
					{						
						m_pStepShow->nstart=98;
						m_pStepShow->nstop=100;						
					}
				}
				
			}
			
		}
		else
		{
			m_pStepShow->nstart=0;
			m_pStepShow->nstop=m_pStepShow->nPortCount;
			if (pMainWnd->m_bAllCH) 
			{
				m_pStepShow->nstop=m_pStepShow->nPortCount+96;
			}
		}
		int nstart=m_pStepShow->nstart;
		
		
		//获得Excel导表数据后复制给定义的数据结构体
		//for (int i=0;i<m_pStepShow->nPortCount;i++)
		for (int i=nstart;i<m_pStepShow->nstop;i++)
		{
			// m_pStepShow->stData.nParamCount.
			
			for(int j=0;j<m_pStepShow->stData[i].nParamCount;j++)
			{
				
				if (m_pStepShow->stData[i].stParamDef[j].strName == "TDL")
				{
					if (m_dblTDL[i-nstart] > m_pStepShow->stData[i].stParamDef[j].dbMax
						|| m_dblTDL[i-nstart]  < m_pStepShow->stData[i].stParamDef[j].dbMin)
					{
						ShowInfoToListBox("测试通道TDL不在合格范围内");
					}
					m_pStepShow->stData[i].stParamDef[j].dbValue = m_dblTDL[i-nstart];
				}
				
			}
			
		}
		//根据不同测试步骤，保存不同数据到XML文件中
		if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"room",m_pStepShow,TRUE)) 
		{
			throw"保存测试数据到无纸化模板中错误";	
		}
		
		ShowInfoToListBox("填写无纸化数据成功");
		//上传无纸化数据
		if (!pMainWnd->SetFileByMSMQ(pMainWnd->m_strXMLFile))
		{
			throw"上传无纸化数据未成功";
		}
		
		strMsg.Format("%s-%s测试数据上传无纸化成功!",m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
		pMainWnd->m_plogDlg->LogInfo(strMsg,COLOR_BLUE);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		
		strMsg.Format("%s-%s步骤测试完成\n 请点击信息加载进入下一个步骤测试",m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
		AfxMessageBox(strMsg);
		
	}
	catch (char* strMsg)
	{
		pMainWnd->m_plogDlg->LogInfo(strMsg,COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox(strMsg,"提示",MB_OK);
		ReleaseExcel();
	}
	catch(...)
	{
		pMainWnd->m_plogDlg->LogInfo("出现未知错误",COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox("出现未知错误","提示",MB_OK);
		ReleaseExcel();
	}
	if (pstChannelParaSummerize!=NULL)
	{
		delete [] pstChannelParaSummerize;
		pstChannelParaSummerize =NULL;
	}
	g_bprocess = FALSE;
}

BOOL CDataHandleDlg::GetspecGroupinfo()
{
	CString strTemp,strTempfolder;
	for (int i=0;i<20;i++)
	{
        m_strspecname[i].Empty();
		m_strspecpath[i].Empty();		
	}
	ZeroMemory(m_specgroup,20*sizeof(STspecSummerize));
	
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
    strTemp = pMainWnd->m_basicoper.ExtractFilePath();
	strTempfolder.Format("%s\\config\\spec",g_chrcfgpath);
	RecursiveFindFile(strTempfolder,m_strspecname,m_strspecpath,&m_nspecsum,".ini");
	int error = -1;
	CString strkey;
	for (int nfile=0;nfile<m_nspecsum;nfile++)
	{		
		
		sprintf(m_specgroup[nfile].chrFilename,"%s",m_strspecname[nfile]);
		error = GetPrivateProfileString("spec", "Input_FSR", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].inputFSR = atof(strTemp);
		
		error = GetPrivateProfileString("spec", "start_freq", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].start_freq = atof(strTemp);
		error = GetPrivateProfileString("spec", "num_fiber", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].num_fiber = atoi(strTemp);
		error = GetPrivateProfileString("spec", "fiber_common_special", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].fiber_common_special = atoi(strTemp);
		error = GetPrivateProfileString("spec", "type_new_old", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].type_new_old = atoi(strTemp);
		error = GetPrivateProfileString("spec", "new_old_exchange", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].new_old_exchange = atoi(strTemp);
		
		
		error = GetPrivateProfileString("spec", "IL", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].dblIL = atof(strTemp);
		error = GetPrivateProfileString("spec", "Uniformity", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].dblUniforminty = atof(strTemp);
		error = GetPrivateProfileString("spec", "PDL", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].dblPDL = atof(strTemp);
		error = GetPrivateProfileString("spec", "Ripple", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].dblRipple = atof(strTemp);
		error = GetPrivateProfileString("spec", "min_shift", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].dblMinShift = atof(strTemp);
		error = GetPrivateProfileString("spec", "max_shift", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].dblMaxShift = atof(strTemp);
		error = GetPrivateProfileString("spec", "FSR", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
		if (error < 1)
		{
			MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
			return FALSE;
		}
		m_specgroup[nfile].dblFSR = atof(strTemp);
		
		for (int n=0;n<6;n++)
		{
			strkey.Format("Adj_ISO_%d",n+1);
			
			error = GetPrivateProfileString("spec", strkey, "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
			if (error < 1)
			{
				MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
				return FALSE;
			}
			m_specgroup[nfile].dblAdjISO[n] = atof(strTemp);
		}
		int n = 0;
		for (n=0;n<6;n++)
		{
			strkey.Format("cosstalk_%d",n+1);
			
			error = GetPrivateProfileString("spec", strkey, "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
			if (error < 1)
			{
				MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
				return FALSE;
			}
			m_specgroup[nfile].dblCrossTalkMin[n] = atof(strTemp);
		}
		for (n=0;n<7;n++)
		{
			strkey.Format("half_clean_pass_bandwidth_%d",n+1);
			
			error = GetPrivateProfileString("spec", strkey, "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
			if (error < 1)
			{
				MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
				return FALSE;
			}
			m_specgroup[nfile].dblPassBWMin_half[n] = atof(strTemp);
		}
		for (n=0;n<7;n++)
		{
			strkey.Format("pass_bandwidth_%d",n+1);
			
			error = GetPrivateProfileString("spec", strkey, "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, m_strspecpath[nfile]);
			if (error < 1)
			{
				MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
				return FALSE;
			}
			m_specgroup[nfile].dblPassBWMin[n] = atof(strTemp);
		}
	}
	m_bReadspecgroup=TRUE;
	return TRUE;
}

BOOL CDataHandleDlg::Getmodulespecinfo()
{
	CString	strTemp, strCurrentPath;
	int error = -1;
	
	
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
    strTemp = pMainWnd->m_basicoper.ExtractFilePath();
	strCurrentPath.Format("%s\\config\\spec\\%s",g_chrcfgpath,m_pStepInfoPtr->strTemplateFile);
	sprintf(m_specPara.chrFilename,"%s",m_pStepInfoPtr->strTemplateFile);
	error = GetPrivateProfileString("spec", "Input_FSR", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_specPara.inputFSR = atof(strTemp);
	
	error = GetPrivateProfileString("spec", "start_freq", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_specPara.start_freq = atof(strTemp);
	error = GetPrivateProfileString("spec", "num_fiber", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_specPara.num_fiber = atoi(strTemp);
	error = GetPrivateProfileString("spec", "fiber_common_special", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_specPara.fiber_common_special = atoi(strTemp);
	error = GetPrivateProfileString("spec", "type_new_old", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_specPara.type_new_old = atoi(strTemp);
	error = GetPrivateProfileString("spec", "new_old_exchange", "ERROR", strTemp.GetBuffer(MAX_PATH), MAX_PATH, strCurrentPath);
	if (error < 1)
	{
		MessageBox("读取INI文件出错!", "ERROR", MB_ICONERROR);
		return FALSE;
	}
	m_specPara.new_old_exchange = atoi(strTemp);
	
}

void CDataHandleDlg::Ondoublecheck() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	PChSummerize pstChannelParaSummerize = NULL;
	m_bsigle=false;
	m_dwISOcheck=0;
	ZeroMemory(m_dbladjISO,sizeof(m_dbladjISO));
	if(!GetReportParameter())
	{
		throw "读取ReportParameter.ini失败!";
	}
	int nPortCount;
	CString strMsg;
	g_bprocess = TRUE;
	m_bmux=TRUE;
	try
	{
		m_ctrlList.ResetContent();
		ZeroMemory(m_dblavgIL, 600*sizeof(double));
		
		for (int it=0;it<3;it++) 
		{
			CString strfilename1,strfilename2,strfilenametxt1,strfilenametxt2;
			switch(it)
			{
			case 0:
				m_dbSetTemp=0;
				break;
			case 1:
				m_dbSetTemp=65;
				break;
			case 2:
				m_dbSetTemp=23;
				break;
			default:
				m_dbSetTemp=23;
			}
           	//获得导表后文件名
			if (!GetSWSScanSavePath(m_strSWSReportFile))
			{			
				throw "获得SWS导表文件名错误";
			}
			if (!g_basicobj.IsTheFileExist(m_strSWSReportFile))
			{
				if (it==0)
				{
					m_dbSetTemp=-5;
					if (!GetSWSScanSavePath(m_strSWSReportFile))
					{			
						throw "获得SWS导表文件名错误";
					}
					if (!g_basicobj.IsTheFileExist(m_strSWSReportFile))
					{
						
						throw"低温没找到-5或者0度的导表后文件，请确认";
					}
				}
				if (it==1)
				{
					m_dbSetTemp=70;
					if (!GetSWSScanSavePath(m_strSWSReportFile))
					{			
						throw "获得SWS导表文件名错误";
					}
					if (!g_basicobj.IsTheFileExist(m_strSWSReportFile))
					{
						m_dbSetTemp=60;
						if (!GetSWSScanSavePath(m_strSWSReportFile))
						{			
							throw "获得SWS导表文件名错误";
						}
						if (!g_basicobj.IsTheFileExist(m_strSWSReportFile))
						{
							throw"高温没找到60或者65度或70度的导表后文件，请确认";
						}
					}
				}
				if (it==2)
				{
					m_dbSetTemp=25;
					if (!GetSWSScanSavePath(m_strSWSReportFile))
					{			
						throw "获得SWS导表文件名错误";
					}
					if (!g_basicobj.IsTheFileExist(m_strSWSReportFile))
					{
						
						throw"常温没找到23或者25度的导表后文件，请确认";
					}
				}          
				
				
			}
			if (-1!=m_strSWSReportFile.Find("Demux"))
			{
				strfilename1=m_strSWSReportFiletwo;
				strfilename2=m_strSWSReportFile;
			}
			else
			{
				strfilename1=m_strSWSReportFile;
				strfilename2=m_strSWSReportFiletwo;
			}
			if (it<2) 
			{
				strfilenametxt1=strfilename1;
				strfilenametxt1.Replace(".csv",".txt");
				strfilenametxt2=strfilename2;
				strfilenametxt2.Replace(".csv",".txt");
				
				if (!MoveFile(strfilename1,m_strSWSReportFiletemp)) 
				{
					throw "重命名错误";
				}
				if (!MoveFile(strfilename2,strfilename1)) 
				{
					throw "重命名错误";
				}
				if (!MoveFile(m_strSWSReportFiletemp,strfilename2)) 
				{
					throw "重命名错误";
				}
				if (!MoveFile(strfilenametxt1,m_strSWSReportFiletemp)) 
				{
					throw "重命名错误";
				}
				if (!MoveFile(strfilenametxt2,strfilenametxt1)) 
				{
					throw "重命名错误";
				}
				if (!MoveFile(m_strSWSReportFiletemp,strfilenametxt2)) 
				{
					throw "重命名错误";
				}
				
				
			}
			
			UPpaperless(strfilename1,TRUE);
			UPpaperless(strfilename2,false);
			CString strtemp,strwantstr;
			CStdioFile strrepfile(strfilename2,CFile::modeRead|CFile::typeText);
			
			strrepfile.ReadString(strtemp);
			strrepfile.ReadString(strtemp);
			strrepfile.ReadString(strtemp);
			
			//AJ ISO
			double dbliso[4];
			double dblminiso=100;
			for (int nr=0;nr<4;nr++)
			{
				strrepfile.ReadString(strtemp);
				AfxExtractSubString(strwantstr,strtemp,8+m_InitPara.dwISOindex*3,',');
				dbliso[nr]= atof(strwantstr);
				if (dbliso[nr]<dblminiso)
				{
					dblminiso=dbliso[nr];
				}
				
			}
			m_dbladjISO[it][1]=dblminiso;				
			strrepfile.Close();
			CStdioFile strrepfile1(strfilename1,CFile::modeRead|CFile::typeText);
			
			strrepfile1.ReadString(strtemp);
			strrepfile1.ReadString(strtemp);
			strrepfile1.ReadString(strtemp);
			dblminiso=100;
			int nr = 0;
			for ( nr=0;nr<4;nr++)
			{
				strrepfile1.ReadString(strtemp);
				AfxExtractSubString(strwantstr,strtemp,8+m_InitPara.dwISOindex*3,',');
				dbliso[nr]= atof(strwantstr);
				if (dbliso[nr]<dblminiso)
				{
					dblminiso=dbliso[nr];
				}
				
			}
			m_dbladjISO[it][0]=dblminiso;
			strrepfile1.Close();							
			
			
			
		}
		m_dbladjISO[3][0]=100;
		m_dbladjISO[3][1]=100;
		for (int nit=0;nit<3;nit++)
		{
			if (m_dbladjISO[nit][0]<m_dbladjISO[3][0]) 
			{
				m_dbladjISO[3][0]=m_dbladjISO[nit][0];
			}
			if (m_dbladjISO[nit][1]<m_dbladjISO[3][1]) 
			{
				m_dbladjISO[3][1]=m_dbladjISO[nit][1];
			}
		}
		
		if ((m_dbladjISO[3][0]>m_InitPara.dblmuxiso)&&(m_dbladjISO[3][1]>m_InitPara.dbldemuxiso)) 
		{
			m_dwISOcheck=1;
		}
		else
		{
			strMsg.Format("Demux和Mux换线后（demux:%.2f,mux:%.2f）不满足ISO配置的条件（demux:%.2f,mux:%.2f），请检查ISO数据和换线测试",m_dbladjISO[3][1],m_dbladjISO[3][0],m_InitPara.dbldemuxiso,m_InitPara.dblmuxiso);
			AfxMessageBox(strMsg);
			
		}
		
		m_pStepShow->nstart=8;
		m_pStepShow->nstop=9;
		
		int nstart=m_pStepShow->nstart;
		//获得Excel导表数据后复制给定义的数据结构体
		//for (int i=0;i<m_pStepShow->nPortCount;i++)
		for (int i=nstart;i<m_pStepShow->nstop;i++)
		{
			// m_pStepShow->stData.nParamCount.
			
			for(int j=0;j<m_pStepShow->stData[i].nParamCount;j++)
			{
				
				
				if (m_dwISOcheck>0)
				{
					if (m_pStepShow->stData[i].stParamDef[j].strName == "ISO")
					{
						
						m_pStepShow->stData[i].stParamDef[j].dbValue = m_dwISOcheck;
					}	
				}
			}
			
		}
		
		//根据不同测试步骤，保存不同数据到XML文件中
		if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"room",m_pStepShow)) 
		{
			throw"保存测试数据到无纸化模板中错误";	
		}
		
		if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"low",m_pStepShow)) 
		{
			throw"保存测试数据到无纸化模板中错误";	
		}
		if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"high",m_pStepShow)) 
		{
			throw"保存测试数据到无纸化模板中错误";	
		}
		ShowInfoToListBox("填写无纸化数据成功");
		//上传无纸化数据
		if (!pMainWnd->SetFileByMSMQ(pMainWnd->m_strXMLFile))
		{
			throw"上传无纸化数据未成功";
		}
		
		strMsg.Format("%s-%s测试数据上传无纸化成功!",m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
		pMainWnd->m_plogDlg->LogInfo(strMsg,COLOR_BLUE);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		
		strMsg.Format("%s-%s步骤测试完成\n 请点击信息加载进入下一个步骤测试",m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
		AfxMessageBox(strMsg);
		
	}
	catch (char* strMsg)
	{
		pMainWnd->m_plogDlg->LogInfo(strMsg,COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox(strMsg,"提示",MB_OK);
		ReleaseExcel();
	}
	catch(...)
	{
		pMainWnd->m_plogDlg->LogInfo("出现未知错误",COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox("出现未知错误","提示",MB_OK);
		ReleaseExcel();
	}
	if (pstChannelParaSummerize!=NULL)
	{
		delete [] pstChannelParaSummerize;
		pstChannelParaSummerize =NULL;
	}
	g_bprocess = FALSE;
}



void CDataHandleDlg::OnRadio2() 
{
	// TODO: Add your control notification handler code here
	m_nTypeAB=2;
}

void CDataHandleDlg::OnRadioA() 
{
	// TODO: Add your control notification handler code here
	m_nTypeAB=1;
}
