// TestStepDlg.cpp : implementation file
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "TestStepDlg.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern BOOL g_GoNext;
/////////////////////////////////////////////////////////////////////////////
// CTestStepDlg property page

IMPLEMENT_DYNCREATE(CTestStepDlg, CPropertyPage)

CTestStepDlg::CTestStepDlg() : CPropertyPage(CTestStepDlg::IDD)
{
	//{{AFX_DATA_INIT(CTestStepDlg)
	m_bInital = TRUE;
	m_pStepInfoPtr = NULL;
	m_strSN="";
	//}}AFX_DATA_INIT
}

CTestStepDlg::~CTestStepDlg()
{

}

void CTestStepDlg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTestStepDlg)
	DDX_Control(pDX, IDC_BTN_SAVE_DATA, m_ctrSaveData);
	DDX_Control(pDX, IDC_LIST, m_ctrlList);
	DDX_Control(pDX, IDC_STATIC_TESTINFO, m_ctrlTestInfo);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTestStepDlg, CPropertyPage)
	//{{AFX_MSG_MAP(CTestStepDlg)
	ON_WM_CANCELMODE()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_SAVE_DATA, OnBtnSaveData)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTestStepDlg message handlers

BOOL CTestStepDlg::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	// TODO: Add extra initialization here
	m_brush.CreateSolidBrush(RGB(0, 153, 227)); 
	CString strMsg;
	int nWidth,nHeight;
	DWORD dwStyle = m_ctrlTestInfo.GetStyle();
	dwStyle =dwStyle|SS_CENTER|SS_LEFT;
	SetWindowLong(m_ctrlTestInfo.GetSafeHwnd(),GWL_STYLE,dwStyle);
	
	RECT rect;
	CFont fontObj;
	GetClientRect(&rect);
	nWidth = rect.right - rect.left;
	nHeight = rect.bottom - rect.top;
		
	if (m_bInital)
	{
		m_ctrlTestInfo.Set_BackColor(RGB(162,255,255)); //控件背景色  
		m_ctrlTestInfo.Set_TextColor(RGB(0,0,0)); //字体颜色  
		m_ctrlTestInfo.SetFont(200, _T("宋体")); //设置显示字体和大小  
		m_ctrlTestInfo.SetWindowText(_T("欢迎使用Interleaver测试系统")); //设置显示内容  	
		
		DWORD dwExStyle = m_ctrlList.GetExtendedStyle();
		dwExStyle |= LVS_EX_GRIDLINES | LVS_OWNERDRAWFIXED ;
		m_ctrlList.SetExtendedStyle(dwExStyle);

		fontObj.CreateFont(
			20, // nHeight
			0, // nWidth
			0, // nEscapement
			0, // nOrientation
			FW_NORMAL, // nWeightFW_BOLD
			FALSE, // bItalic
			FALSE, // bUnderline
			0, // cStrikeOut
			ANSI_CHARSET, // nCharSet
			OUT_DEFAULT_PRECIS, // nOutPrecision
			CLIP_DEFAULT_PRECIS, // nClipPrecision
			DEFAULT_QUALITY, // nQuality
			DEFAULT_PITCH | FF_SWISS, // nPitchAndFamily
			"宋体");
		m_ctrlList.SetFont(&fontObj);
	
		m_ctrlList.InsertColumn(0, "测试端口", LVCF_TEXT|LVCFMT_CENTER, 150);
		m_ctrlList.InsertColumn(1, "测试参数名称", LVCF_TEXT|LVCFMT_CENTER, 150);
		//m_ctrlList.InsertItem(0,"aaaa");	
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTestStepDlg::OnCancelMode() 
{
	CPropertyPage::OnCancelMode();
	
	// TODO: Add your message handler code here
	
}

void CTestStepDlg::OnSize(UINT nType, int cx, int cy) 
{
	CPropertyPage::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	if (IsWindowVisible())
	{
		RECT rect;
		int nWidth,nHeight;
		GetClientRect(&rect);
		nWidth = rect.right - rect.left;
		nHeight = rect.bottom-rect.top;
		m_ctrlTestInfo.SetWindowPos(this,0,0,rect.right,rect.top+30,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_ctrlList.SetWindowPos(this,0,rect.top+30,rect.right,rect.bottom-150,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_ctrSaveData.SetWindowPos(this,50,rect.bottom-100,80,40,SWP_NOZORDER|SWP_SHOWWINDOW);
		
	}
}

HBRUSH CTestStepDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CPropertyPage::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	
	// TODO: Return a different brush if the default is not desired
	return m_brush;
}

void CTestStepDlg::SetManualPointTestInfo(pInterleaverProcessInfo pDataInfo,pTestStepShowInfo pData,BOOL bShowType)
{
	CString strMsg;
	ASSERT(pDataInfo);
	ASSERT(pData);
	m_bInital = bShowType;
    m_pStepInfoPtr = pDataInfo;
	m_pStepShow = pData;
	if (!m_bInital) 
	{
		m_ctrlTestInfo.Set_BackColor(RGB(162,255,255)); //控件背景色  
		m_ctrlTestInfo.Set_TextColor(COLOR_GREEN); //字体颜色  
		m_ctrlTestInfo.SetFont(200, _T("宋体")); //设置显示字体和大小  
        strMsg.Format("当前测试:(%s)%s-%s",m_pStepInfoPtr->strNode,m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
		m_ctrlTestInfo.SetWindowText(strMsg); //设置显示内容  
		//解析测试步骤动态创建需要填写的项
		AnalysisProcessInfo(m_pStepInfoPtr);
	}
}
////////////////////////////////////////////////////
//函数说明：
//    启用Save Button或者屏蔽Save Button
//Add by wanxin
//Time：20140421
///////////////////////////////////////////////////////
void CTestStepDlg::EnableSaveButton(BOOL bShow)
{
	if (bShow)
	{
		GetDlgItem(IDC_BTN_SAVE_DATA)->EnableWindow(TRUE);
	}
	else
	{
		GetDlgItem(IDC_BTN_SAVE_DATA)->EnableWindow(FALSE);
	}
}

void CTestStepDlg::ShowSaveDataButton(BOOL bShow)
{
	if (bShow)
	{
		GetDlgItem(IDC_BTN_SAVE_DATA)->ShowWindow(SW_SHOW);
	}
	else
	{
		GetDlgItem(IDC_BTN_SAVE_DATA)->ShowWindow(SW_HIDE);
	}
}


////////////////////////////////////////////////////////////////////
//函数说明：
//    根据分解的PortName和Port Param更新到List
//Add by wanxin
//Time:20140421
/////////////////////////////////////////////////////////////////////
void CTestStepDlg::UpdateReportList()
{
//	RECT rect;
//	GetClientRect(&rect);
//	nWidth = rect.right - rect.left;
//	nHeight = rect.bottom - rect.top;

}


////////////////////////////////////////////////////////////////////
//函数说明：
//    解析测试步骤内容，并动态创建控件
//Add by wanxin
//Time:20140421
/////////////////////////////////////////////////////////////////////
BOOL CTestStepDlg::AnalysisProcessInfo(pInterleaverProcessInfo pDataInfo)
{

	CString strTemp;
    while(m_ctrlList.DeleteColumn(1)); 
	m_ctrlList.DeleteAllItems();

	for (int nIndex =0;nIndex < m_pStepShow->nPortCount;nIndex++)
	{
		strTemp =  m_pStepShow->stData[nIndex].strPortName;
		m_ctrlList.InsertItem(0,strTemp);
	}
	for (int i=0;i< m_pStepShow->stData[0].nParamCount;i++)
	{
		strTemp =  m_pStepShow->stData[0].stParamDef[i].strName;
		m_ctrlList.InsertColumn(i+1, strTemp, LVCF_TEXT|LVCFMT_CENTER, 150);
	}

	return TRUE;
}

void CTestStepDlg::SaveTestResultToStruct(pInterleaverTestResult pData,double dbTestResult,LPCSTR lpstrKeyWord)
{
	CString strTemp;

	strTemp = lpstrKeyWord; //暂时只支持点测中的三个参数

	if (strTemp.Find("IL")!=-1)
	{
		pData->dbIL = dbTestResult;
	}
	else if (strTemp.Find("RL")!=-1)
	{
		pData->dbRL = dbTestResult;
	}
	else if (strTemp.Find("DIR")!=-1)
	{
		pData->dbDIR = dbTestResult;
	}
}

void CTestStepDlg::OnBtnSaveData() 
{
	// TODO: Add your control notification handler code here
	CString strTemp,strMsg;
	double dbTemp;
	stInterleaverTestResult  stData;
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	stData.strPN = m_pStepInfoPtr->strPN;
	stData.strSN = m_strSN;
	stData.strStep = m_pStepInfoPtr->strStepCaption;
	stData.strProcess = m_pStepInfoPtr->strProcess;
	stData.strNode = m_pStepInfoPtr->strNode;

//		int nParamCount;     //参数项总数
//	CString strPortName; //Port名称
//    stInterleaverParamDef stParamDef[MAX_PARAM_COUNT]; //Port包含参数项，目前最大支持32个
//
//		double dbValue;  //参数值
//	double dbMin; //最小阈值
//	double dbMax; //最大阈值
//	CString strName; //参数名称

	for(int nIndex=0;nIndex < m_ctrlList.GetItemCount();nIndex++)
	{
		strTemp = m_ctrlList.GetItemText(nIndex,0);
		for (int m=0;m<m_pStepShow->nPortCount;m++)
		{
			if (strTemp == m_pStepShow->stData[m].strPortName)
			{				
				for (int j=0;j<m_pStepShow->stData[m].nParamCount;j++)
				{
					strTemp = m_ctrlList.GetItemText(nIndex,j+1);
					if (strTemp.IsEmpty())
					{
						AfxMessageBox("参数不能为空,请填写参数");
						return;	
					}
					dbTemp = atof(strTemp);
					
					m_pStepShow->stData[m].stParamDef[j].dbValue = dbTemp;
					
					if ((dbTemp <= m_pStepShow->stData[m].stParamDef[j].dbMin) || (dbTemp >= m_pStepShow->stData[m].stParamDef[j].dbMax))
					{
						m_ctrlList.SetItemBkColor(nIndex,j+1,COLOR_RED);
						m_ctrlList.RedrawWindow();
						AfxMessageBox("填写参数不合格,请确认后重新填写");
						pMainWnd->m_plogDlg->LogInfo("填写参数不合格,请确认后重新填写",COLOR_RED);
						return;	
					}					
				}	
			}
		}
	}
	//改变状态
	pMainWnd->m_pTreeInfoView->AddTestStepInfoToView(m_pStepInfoPtr,1);
	//保存当前测试步骤数据到数据库中

	//根据测试步骤上传数据到无纸化系统
	if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForPreAdjust(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strStepCaption,"Room",m_pStepShow))
	{
		AfxMessageBox("保存测试数据到无纸化模板中错误");
		pMainWnd->m_plogDlg->LogInfo("保存测试数据到无纸化模板中错误",COLOR_RED);
		return;	
	}
	strMsg.Format("%s-%s测试数据保存XML成功!",m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
	pMainWnd->m_plogDlg->LogInfo(strMsg,COLOR_BLUE);
	if (!pMainWnd->SetFileByMSMQ(pMainWnd->m_strXMLFile))
	{
		AfxMessageBox(pMainWnd->m_strErrorMsg);
		pMainWnd->m_plogDlg->LogInfo(pMainWnd->m_strErrorMsg,COLOR_RED);
		return;	
	}
	strMsg.Format("%s-%s测试数据上传无纸化成功!",m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
	pMainWnd->m_plogDlg->LogInfo(strMsg,COLOR_BLUE);
	pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);

	strMsg.Format("%s-%s步骤测试完成\n 请点击信息加载进入下一个步骤测试",m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
	AfxMessageBox(strMsg);
}
////////////////////////////////////////////////////////////////////
//函数说明：
//    设置产品SN
//Add by wanxin
//Time:20140421
/////////////////////////////////////////////////////////////////////
void CTestStepDlg::SetProductSN(LPCSTR lpstrSN)
{
	m_strSN = lpstrSN;
}
