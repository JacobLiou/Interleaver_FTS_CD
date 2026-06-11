// SWSOperDlg.cpp : implementation file
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "SWSOperDlg.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CBasicClass g_basicobj;
extern BOOL g_bprocess;
/////////////////////////////////////////////////////////////////////////////
// CSWSOperDlg property page

IMPLEMENT_DYNCREATE(CSWSOperDlg, CPropertyPage)

CSWSOperDlg::CSWSOperDlg() : CPropertyPage(CSWSOperDlg::IDD)
{
	//{{AFX_DATA_INIT(CSWSOperDlg)
	m_nScanMode=PDLMODE; //扫描IL获得PDL模式 0 -IL, 1-PDL
	m_nXMode=1; //X轴坐标 0 -nm, 1-GHz
	m_nYMode=0; //Y轴坐标 0 -dB, 1-Linear
	m_pStepInfoPtr = NULL;
	m_pStepShow = NULL;
	m_nProductType =2;
	m_pSWSDriver = NULL;
	m_dbSetTemp = 23.0;
	m_pNTGraph = NULL;
	//}}AFX_DATA_INIT
}

CSWSOperDlg::~CSWSOperDlg()
{
	
}

void CSWSOperDlg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSWSOperDlg)
	DDX_Control(pDX, IDC_RADIO_DEMUX, m_ctrlDemux);
	DDX_Control(pDX, IDC_RADIO_MUX, m_ctrlMux);
	DDX_Control(pDX, IDC_RADIO_Y_LINEAR, m_ctrlYLinear);
	DDX_Control(pDX, IDC_RADIO_Y_DB, m_ctrlYdB);
	DDX_Control(pDX, IDC_RADIO_X_GHZ, m_ctrlXGHz);
	DDX_Control(pDX, IDC_RADIO_X_NM, m_ctrlXNM);
	DDX_Control(pDX, IDC_RADIO_PDLMODULE, m_ctrlPDLMode);
	DDX_Control(pDX, IDC_RADIO_IL_MODULE, m_ctrlILMode);
	DDX_Text(pDX, IDC_EDIT_TEMP, m_dbSetTemp);
	DDV_MinMaxDouble(pDX, m_dbSetTemp, -100., 100.);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSWSOperDlg, CPropertyPage)
//{{AFX_MSG_MAP(CSWSOperDlg)
ON_BN_CLICKED(IDC_RADIO_IL_MODULE, OnRadioIlModule)
ON_BN_CLICKED(IDC_RADIO_PDLMODULE, OnRadioPdlmodule)
ON_BN_CLICKED(IDC_RADIO_X_NM, OnRadioXNm)
ON_BN_CLICKED(IDC_RADIO_X_GHZ, OnRadioXGhz)
ON_BN_CLICKED(IDC_RADIO_Y_DB, OnRadioYDb)
ON_BN_CLICKED(IDC_RADIO_Y_LINEAR, OnRadioYLinear)
ON_BN_CLICKED(IDC_BTN_REFERENCE, OnBtnReference)
ON_BN_CLICKED(IDC_BTN_SCAN, OnBtnScan)
ON_BN_CLICKED(IDC_BTN_EMPTY_SCAN, OnBtnEmptyScan)
ON_WM_SIZE()
	ON_BN_CLICKED(IDC_RADIO_MUX, OnRadioMux)
	ON_BN_CLICKED(IDC_RADIO_DEMUX, OnRadioDemux)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSWSOperDlg message handlers

BOOL CSWSOperDlg::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// TODO: Add extra initialization here
	CString strPath;
	m_ctrlPDLMode.SetCheck(1);
	m_ctrlXGHz.SetCheck(1);
	m_ctrlYdB.SetCheck(1);
	GetDlgItem(IDC_RADIO_MUX)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_RADIO_DEMUX)->ShowWindow(SW_HIDE);
    m_ctrlMux.SetCheck(1);
	GetSWSScanSavePath(strPath);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CSWSOperDlg::SetSWSDrivePtr(CSWSDriver* pDriverPtr)
{
	ASSERT(pDriverPtr);
	m_pSWSDriver = pDriverPtr;
}

void CSWSOperDlg::SetNTGraphPtr(CNTGraph* NTGraphPtr )
{
	m_pNTGraph = NTGraphPtr;
}

void CSWSOperDlg::OnRadioIlModule() 
{
	// TODO: Add your control notification handler code here
	if (m_ctrlILMode.GetCheck()==1)
	{
		m_nScanMode = ILMODE;
	}
	else
	{
		m_nScanMode = PDLMODE;
	}
}

void CSWSOperDlg::OnRadioPdlmodule() 
{
	// TODO: Add your control notification handler code here
	if (m_ctrlPDLMode.GetCheck()==1)
	{
		m_nScanMode = PDLMODE;
	}
	else
	{
		m_nScanMode = ILMODE;
	}	
}

void CSWSOperDlg::OnRadioXNm() 
{
	// TODO: Add your control notification handler code here
	if (m_ctrlXNM.GetCheck()==1)
	{
		m_nXMode = 0;
	}
}

void CSWSOperDlg::OnRadioXGhz() 
{
	// TODO: Add your control notification handler code here
	if (m_ctrlXGHz.GetCheck()==1)
	{
		m_nXMode = 1;
	}	
}

void CSWSOperDlg::OnRadioYDb() 
{
	// TODO: Add your control notification handler code here
	if (m_ctrlYdB.GetCheck()==1)
	{
		m_nYMode = 0;
	}
}

void CSWSOperDlg::OnRadioYLinear() 
{
	// TODO: Add your control notification handler code here
	if (m_ctrlYLinear.GetCheck()==1)
	{
		m_nYMode = 1;
	}	
}

void CSWSOperDlg::OnBtnReference() 
{
	// TODO: Add your control notification handler code here
	CString strPath,strFileName;
	UpdateData(TRUE);
	stSWSInitialInfo m_stChInfo;
	g_bprocess = TRUE;
	
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	m_pSWSDriver->setSWSUnits(m_nXMode,m_nYMode);
	m_pSWSDriver->SetScanMode(PDLMODE);
	pMainWnd->m_pShowView->m_dlgSWSScan.GetScanChannelInfo(&m_stChInfo);
	
	
	if (m_stChInfo.ChannelCount ==0)
	{
		AfxMessageBox("扫描通道数不能为0，请确认是否连接SWS成功");
		pMainWnd->m_plogDlg->LogInfo("扫描通道数不能为0，请确认是否连接SWS成功",COLOR_RED);
		return;
	}
	
	if (!GetSWSScanSavePath(strPath))
	{
		AfxMessageBox("获得SWS扫描保存路径错误");
		pMainWnd->m_plogDlg->LogInfo("获得SWS扫描保存路径错误",COLOR_RED);
		return;
	}
	
	pMainWnd->m_plogDlg->LogInfo("正在SWS归零扫描,请等待......",COLOR_GREEN);
	
	for (int i=0;i<m_stChInfo.ChannelCount;i++)
	{
		m_pSWSDriver->YieldToPeers();
		if (!m_pSWSDriver->DoScanReference(m_stChInfo.auhChannels[i]))
		{
			AfxMessageBox(m_pSWSDriver->GetLastErrorMsg());
			return;
		}
		
		
	}
	pMainWnd->m_plogDlg->LogInfo("SWS归零扫描完成",COLOR_GREEN);
	AfxMessageBox("SWS归零扫描完成");
	pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
	g_bprocess = FALSE;
}

void CSWSOperDlg::OnBtnScan() 
{
	// TODO: Add your control notification handler code here
	CString strFileName,strPath;
	CString strTemp;
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	stSWSInitialInfo m_stChInfo;
	pSWSScanRawData  m_pScanRawData[128];
	int nDataLength;
	UpdateData(TRUE);
	g_bprocess = TRUE;
	for (int i=0;i<128;i++)
	{
		m_pScanRawData[i] = NULL;
	}
	if (!GetSWSScanSavePath(strPath))
	{
		AfxMessageBox("获得SWS扫描保存路径错误");
		pMainWnd->m_plogDlg->LogInfo("获得SWS扫描保存路径错误",COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		return;
	}

	//创建该步骤保存数据路径
	strTemp.Format("%s\\%s",strPath,pMainWnd->m_strProductSN);
	g_basicobj.CreateFullPath(strTemp);
	pMainWnd->m_pShowView->m_dlgSWSScan.GetScanChannelInfo(&m_stChInfo);
	
	if (m_stChInfo.ChannelCount ==0)
	{
		AfxMessageBox("扫描通道数不能为0，请确认是否连接SWS成功");
		pMainWnd->m_plogDlg->LogInfo("扫描通道数不能为0，请确认是否连接SWS成功",COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		return;
	}
	UINT nID;
	nID = MessageBox("是否开始进行SWS扫描,是/否?","提示",MB_YESNO);
	if (nID ==IDYES)
	{		
	  pMainWnd->m_plogDlg->LogInfo("SWS扫描开始,请等待......",COLOR_GREEN);
	}
	else
	{
		 pMainWnd->m_plogDlg->LogInfo("开始测试取消",COLOR_RED);
		return;
	}
   
	m_pSWSDriver->setSWSUnits(m_nXMode,m_nYMode);
	m_pSWSDriver->SetScanMode(PDLMODE);
	if (!m_pSWSDriver->ExecuScan(m_stChInfo.auhChannels,m_stChInfo.ChannelCount))
	{
		AfxMessageBox(m_pSWSDriver->GetLastErrorMsg());
		pMainWnd->m_plogDlg->LogInfo(m_pSWSDriver->GetLastErrorMsg(),COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		return;
	}
	g_bprocess = FALSE; 
	
	nDataLength = m_pSWSDriver->GetScanDataSize();

	//DONGM-D1
	
	//获得数据
	m_pNTGraph->ClearGraph();
	m_pNTGraph->SetElementLineColor(RGB(255,0,0));
	m_pNTGraph->AddElement();
	m_pNTGraph->SetElementLineColor(RGB(255,255,0));
	m_pNTGraph->AddElement();
	m_pNTGraph->SetElementLineColor(RGB(255,255,255));
	m_pNTGraph->AddElement();
	m_pNTGraph->SetElementLineColor(RGB(255,0,255));
	
	int i = 0;
    for (i=0;i<m_stChInfo.ChannelCount;i++)
	{
        //m_pNTGraph->AddElement();
		if (m_pScanRawData[i] == NULL)
		{
			m_pScanRawData[i] = new stSWSScanRawData;
			
			m_pScanRawData[i]->chID = m_stChInfo.auhChannels[i];
            m_pScanRawData[i]->dpLam = (double*)VirtualAlloc(NULL,nDataLength * sizeof(double),MEM_RESERVE | MEM_COMMIT,PAGE_READWRITE);
			m_pScanRawData[i]->dpMin = (double*)VirtualAlloc(NULL,nDataLength * sizeof(double),MEM_RESERVE | MEM_COMMIT,PAGE_READWRITE);
			m_pScanRawData[i]->dbMax = (double*)VirtualAlloc(NULL,nDataLength * sizeof(double),MEM_RESERVE | MEM_COMMIT,PAGE_READWRITE);
			m_pScanRawData[i]->dpAve = (double*)VirtualAlloc(NULL,nDataLength * sizeof(double),MEM_RESERVE | MEM_COMMIT,PAGE_READWRITE);
			m_pScanRawData[i]->dpPdl = (double*)VirtualAlloc(NULL,nDataLength * sizeof(double),MEM_RESERVE | MEM_COMMIT,PAGE_READWRITE);
        }
		
		if (!m_pSWSDriver->GetSWSScanData(m_pScanRawData[i])) 
		{
			AfxMessageBox(m_pSWSDriver->GetLastErrorMsg());
			pMainWnd->m_plogDlg->LogInfo(m_pSWSDriver->GetLastErrorMsg(),COLOR_RED);
			pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
			return;	
		}
	
		for (int nIndex=0;nIndex <nDataLength;nIndex++)
		{	
			//m_pNTGraph->PlotXY(m_pScanRawData[i]->dpLam[nIndex],m_pScanRawData[i]->dpAve[nIndex],m_pNTGraph->GetElement());
			m_pNTGraph->PlotXY(m_pScanRawData[i]->dpLam[nIndex],m_pScanRawData[i]->dpAve[nIndex],i);
			m_pNTGraph->AutoRange();
		}
		
    }
		
		strTemp.Format("%s\\%s",strPath,pMainWnd->m_strProductSN);
		g_basicobj.CreateFullPath(strTemp);
		CString strtempfilename;
         strtempfilename.Format("%s-%s",pMainWnd->m_strProductSN,m_pStepInfoPtr->strTemplateFile.Left(m_pStepInfoPtr->strTemplateFile.GetLength()-4));
		if (m_nProductType ==2)
		{
			m_strScanFileName.Format("%s\\%s\\%s=%s=%.1f.txt",strPath,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);	
		}
		else if (m_nProductType ==4)
		{
			if (m_pStepShow->b1x4flag) 
			{
				m_strScanFileName.Format("%s\\%s\\%s=%s=%.1f.txt",strPath,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);	
			}
			else
			{
				if (m_nCheckMux ==1)
				{
					m_strScanFileName.Format("%s\\%s\\%s=Mux=%s=%.1f.txt",strPath,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
				}
				else if(m_nCheckMux==2)
				{
					m_strScanFileName.Format("%s\\%s\\%s=DeMux=%s=%.1f.txt",strPath,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
				}
			}
		}
		else
		{
			
			if (m_nCheckMux ==1)
				{
					m_strScanFileName.Format("%s\\%s\\%s=Mux=%s=%.1f.txt",strPath,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
				}
				else if(m_nCheckMux==2)
				{
					m_strScanFileName.Format("%s\\%s\\%s=DeMux=%s=%.1f.txt",strPath,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
				}
			
			
		}
	//}
	CFileFind   find; 
	int   resultindex=find.FindFile( m_strScanFileName); 
	if (resultindex!=0) 
	{
//		UINT nRet = MessageBox("文件存在，是否覆盖？", "提示", MB_OK|MB_OKCANCEL);
//		if ( nRet == IDOK)
//		{ 
//			// 保存对话框
//		}
//		else
//		{
			// 取消
			CString strnewfile,strnewfile1;
			int nfile=1;
			while (resultindex!=0)
			{
				strnewfile.Format("%s_%d.txt",m_strScanFileName.Left(m_strScanFileName.GetLength()-4),nfile);
              //strnewfile=m_strScanFileName.Left(m_strScanFileName.GetLength()-4)+"_1.txt";
               resultindex=find.FindFile(strnewfile);
			   nfile++;
			}			
		 	if (!CopyFile(m_strScanFileName,strnewfile,FALSE))
			{
				pMainWnd->m_plogDlg->LogInfo("重命名测试文件失败！",COLOR_RED);
			
			}
//		}      
	}
	if (!m_pSWSDriver->SaveScanData(m_strScanFileName,m_pScanRawData,m_stChInfo.ChannelCount)) 
	{
		AfxMessageBox(m_pSWSDriver->GetLastErrorMsg());
		return;	
	}
	
	pMainWnd->m_plogDlg->LogInfo("SWS扫描完成",COLOR_GREEN);
    pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
	AfxMessageBox("SWS扫描完成");
	
}
void CSWSOperDlg::SetManualPointTestInfo(pInterleaverProcessInfo pDataInfo,pTestStepShowInfo pData)
{
	//ASSERT(pDataInfo);
	//ASSERT(pData);
    m_pStepInfoPtr = pDataInfo;
	m_pStepShow = pData;
}

BOOL CSWSOperDlg::GetSWSScanSavePath(CString &strPath)
{
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	if (m_pStepInfoPtr !=NULL && m_pStepShow!=NULL)
	{
        if (m_pStepInfoPtr->strProcess =="光谱调节")
		{
			GetDlgItem(IDC_BTN_EMPTY_SCAN)->ShowWindow(SW_SHOW);
        }
		else
		{
			GetDlgItem(IDC_BTN_EMPTY_SCAN)->ShowWindow(SW_HIDE);
		}
		
		//确认双线或者四线
		if (m_pStepShow->nPortCount >2)
		{

			if (m_pStepShow->nPortCount>4)
			{
				GetDlgItem(IDC_RADIO_MUX)->ShowWindow(SW_SHOW);
				GetDlgItem(IDC_RADIO_DEMUX)->ShowWindow(SW_SHOW);
				m_nProductType =8;
			}
			else
			{
				if (m_pStepShow->b1x4flag)
				{
					GetDlgItem(IDC_RADIO_MUX)->ShowWindow(SW_HIDE);
					GetDlgItem(IDC_RADIO_DEMUX)->ShowWindow(SW_HIDE);
					
				}
				else
				{
					GetDlgItem(IDC_RADIO_MUX)->ShowWindow(SW_SHOW);
					GetDlgItem(IDC_RADIO_DEMUX)->ShowWindow(SW_SHOW);
					
				}
				m_nProductType =4;
			}
			
        }
		else
		{
			GetDlgItem(IDC_RADIO_MUX)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_RADIO_DEMUX)->ShowWindow(SW_HIDE);
			m_nProductType =2;
		}
		strPath = pMainWnd->m_SaveDataPath;
		//根据测试步骤获得保存数据路径
		/*if (!pMainWnd->m_AccessCtrl.GetSWSScanDataPathByProcess(m_pStepInfoPtr,m_nProductType,strPath))
		{
            AfxMessageBox(pMainWnd->m_AccessCtrl.GetErrorMsg());
			return FALSE;
		}*/
		
	}
	else
	{
		return FALSE;
	}
	return TRUE;
}

void CSWSOperDlg::OnBtnEmptyScan() 
{
	// TODO: Add your control notification handler code here
	CString strFileName,strPath;
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	stSWSInitialInfo m_stChInfo;
	pSWSScanRawData  m_pScanRawData[128];
	int nDataLength;
	for (int i=0;i<128;i++)
	{
		m_pScanRawData[i] = NULL;
	}
	if (!GetSWSScanSavePath(strPath))
	{
		return;
	}

	pMainWnd->m_pShowView->m_dlgSWSScan.GetScanChannelInfo(&m_stChInfo);
	if (m_stChInfo.ChannelCount ==0)
	{
		AfxMessageBox("扫描通道数不能为0，请确认是否连接SWS成功");
		return;
	}
    //空扫一遍	
	if (!m_pSWSDriver->ExecuScan(m_stChInfo.auhChannels,m_stChInfo.ChannelCount))
	{
		AfxMessageBox(m_pSWSDriver->GetLastErrorMsg());
		return;
	}
	
	nDataLength = m_pSWSDriver->GetScanDataSize();
	
	//获得数据
	int i = 0;
    for (i=0;i<m_stChInfo.ChannelCount;i++)
	{
        if (m_pScanRawData[i] == NULL)
		{
			m_pScanRawData[i] = new stSWSScanRawData;
			
			m_pScanRawData[i]->chID = m_stChInfo.auhChannels[i];
            m_pScanRawData[i]->dpLam = (double*)VirtualAlloc(NULL,nDataLength * sizeof(double),MEM_RESERVE | MEM_COMMIT,PAGE_READWRITE);
			m_pScanRawData[i]->dpMin = (double*)VirtualAlloc(NULL,nDataLength * sizeof(double),MEM_RESERVE | MEM_COMMIT,PAGE_READWRITE);
			m_pScanRawData[i]->dbMax = (double*)VirtualAlloc(NULL,nDataLength * sizeof(double),MEM_RESERVE | MEM_COMMIT,PAGE_READWRITE);
			m_pScanRawData[i]->dpAve = (double*)VirtualAlloc(NULL,nDataLength * sizeof(double),MEM_RESERVE | MEM_COMMIT,PAGE_READWRITE);
			m_pScanRawData[i]->dpPdl = (double*)VirtualAlloc(NULL,nDataLength * sizeof(double),MEM_RESERVE | MEM_COMMIT,PAGE_READWRITE);
        }
		
		if (!m_pSWSDriver->GetSWSScanData(m_pScanRawData[i])) 
		{
			AfxMessageBox(m_pSWSDriver->GetLastErrorMsg());
			return;	
		}
    }
	
	strFileName.Format("%s\\%s\\%s=空扫=R.txt",strPath,pMainWnd->m_strProductSN,pMainWnd->m_strProductSN);
	if (!m_pSWSDriver->SaveScanData(strFileName,m_pScanRawData,m_stChInfo.ChannelCount)) 
	{
		AfxMessageBox(m_pSWSDriver->GetLastErrorMsg());
		return;	
	}
	
}

void CSWSOperDlg::OnSize(UINT nType, int cx, int cy) 
{
	CPropertyPage::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	
}

void CSWSOperDlg::OnRadioMux() 
{
	// TODO: Add your control notification handler code here
	m_nCheckMux=1;
}

void CSWSOperDlg::OnRadioDemux() 
{
	// TODO: Add your control notification handler code here
	m_nCheckMux=2;
}
