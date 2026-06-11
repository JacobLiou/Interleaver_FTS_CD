// SWSScanDlg.cpp : implementation file
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "SWSScanDlg.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSWSScanDlg dialog

IMPLEMENT_DYNCREATE(CSWSScanDlg, CPropertyPage)
CSWSScanDlg::CSWSScanDlg() : CPropertyPage(CSWSScanDlg::IDD)
{
	//{{AFX_DATA_INIT(CSWSScanDlg)
		// NOTE: the ClassWizard will add member initialization here
	m_pStepInfoPtr= NULL;
	m_pStepShow = NULL;
	//}}AFX_DATA_INIT
}

CSWSScanDlg::~CSWSScanDlg()
{

}
void CSWSScanDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSWSScanDlg)
	DDX_Control(pDX, IDC_STATIC_SELECT_CH, m_ctrlSelectCh);
	DDX_Control(pDX, IDC_STATIC_AVILABALE_CH, m_ctrlAvilableCh);
	DDX_Control(pDX, IDC_BTN_ALL_REFESH, m_ctrlRefresh);
	DDX_Control(pDX, IDC_BTN_ALL_OUT, m_ctrlAllOut);
	DDX_Control(pDX, IDC_BTN_ALL_IN, m_ctrlAllIn);
	DDX_Control(pDX, IDC_BTN_SIGLE_OUT, m_ctrlSigleOut);
	DDX_Control(pDX, IDC_BTN_SIGLE_IN, m_ctrlSigleIn);
	DDX_Control(pDX, IDC_LIST_SELEC_CHANNEL, m_ctrlSelChBox);
	DDX_Control(pDX, IDC_LIST_LIST_CHANNEL, m_ctrlListChBox);
	DDX_Control(pDX, IDC_STATIC_GROUP, m_ctrlChGroupBox);
	DDX_Control(pDX, IDC_STATIC_STEPINFO, m_ctrlStepInfo);
	DDX_Control(pDX, IDC_NTGRAPHCTRL, m_ctrlNTGraph);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSWSScanDlg, CPropertyPage)
	//{{AFX_MSG_MAP(CSWSScanDlg)
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_ALL_REFESH, OnBtnAllRefesh)
	ON_BN_CLICKED(IDC_BTN_SIGLE_IN, OnBtnSigleIn)
	ON_BN_CLICKED(IDC_BTN_SIGLE_OUT, OnBtnSigleOut)
	ON_BN_CLICKED(IDC_BTN_ALL_IN, OnBtnAllIn)
	ON_BN_CLICKED(IDC_BTN_ALL_OUT, OnBtnAllOut)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSWSScanDlg message handlers

BOOL CSWSScanDlg::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// TODO: Add extra initialization here
	CString strMsg;
	DWORD dwStyle = m_ctrlStepInfo.GetStyle();
	m_brush.CreateSolidBrush(RGB(0, 153, 227)); 
	dwStyle =dwStyle|SS_CENTER|SS_LEFT;
	SetWindowLong(m_ctrlStepInfo.GetSafeHwnd(),GWL_STYLE,dwStyle);

	RECT rect;
	CFont fontObj;
	int nWidth,nHeight;
	GetClientRect(&rect);
	nWidth = rect.right - rect.left;
	nHeight = rect.bottom - rect.top;
	m_ctrlNTGraph.SetXGridNumber(10);
	m_ctrlNTGraph.SetYGridNumber(10);

   

	m_Sheet.AddPage(&m_dlgOper);
	m_Sheet.AddPage(&m_dlgDataHandle);

	m_Sheet.SetActivePage(0);

	if(!m_Sheet.Create(this, WS_CHILD | WS_VISIBLE, WS_EX_CONTROLPARENT))
	{
		MessageBox("创建tab页面错误");
	}
	m_Sheet.ShowWindow(SW_SHOW);

	m_dlgDataHandle.SetSWSOperDlg(&m_dlgOper);
	m_ctrlNTGraph.SetTrackMode(2);
	m_dlgOper.SetNTGraphPtr(&m_ctrlNTGraph);
    

	
	
	//m_dlgDataHandle.

	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	//初始化SWS连接
	//dongm --connet SWS

	if (!InitialSWS())
	{
		return FALSE;
	}

	//将获得扫描通道索引，显示界面
	for (int i=0;i<m_stSWSInitial.ChannelCount;i++)
	{
        strMsg.Format("%d",m_stSWSInitial.auhChannels[i]);
		m_ctrlListChBox.AddString(strMsg);
	}
	UpdateData(FALSE); 
	m_dlgOper.SetSWSDrivePtr(&m_ctrlSWSDriver);

	pMainWnd->m_plogDlg->LogInfo("连接SWS系统成功",COLOR_BLUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSWSScanDlg::OnSize(UINT nType, int cx, int cy) 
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
		m_ctrlStepInfo.SetWindowPos(this,0,0,rect.right,rect.top+30,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_ctrlNTGraph.SetWindowPos(this,0,rect.top+35,rect.right,nHeight/2,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_ctrlChGroupBox.SetWindowPos(this,1,rect.top+35+nHeight/2+5,250,nHeight/2-1,SWP_NOZORDER|SWP_SHOWWINDOW);

		m_ctrlChGroupBox.GetClientRect(&rect);
		
		m_ctrlAvilableCh.SetWindowPos(this,rect.left+15,rect.top+35+nHeight/2+25,80,20,SWP_NOZORDER|SWP_SHOWWINDOW);

		m_ctrlSelectCh.SetWindowPos(this,rect.right-80,rect.top+35+nHeight/2+25,80,20,SWP_NOZORDER|SWP_SHOWWINDOW);

		m_ctrlListChBox.SetWindowPos(this,rect.left+5,rect.top+35+nHeight/2+50,80,rect.bottom,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_ctrlSelChBox.SetWindowPos(this,rect.right-84,rect.top+35+nHeight/2+50,80,rect.bottom,SWP_NOZORDER|SWP_SHOWWINDOW);

		m_ctrlSigleIn.SetWindowPos(this,rect.left+98,rect.top+35+nHeight/2+55,50,20,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_ctrlAllIn.SetWindowPos(this,rect.left+98,rect.top+35+nHeight/2+90,50,20,SWP_NOZORDER|SWP_SHOWWINDOW);

		m_ctrlRefresh.SetWindowPos(this,rect.left+98,rect.top+35+nHeight/2+130,50,20,SWP_NOZORDER|SWP_SHOWWINDOW);

		m_ctrlSigleOut.SetWindowPos(this,rect.left+98,rect.top+35+nHeight/2+170,50,20,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_ctrlAllOut.SetWindowPos(this,rect.left+98,rect.top+35+nHeight/2+200,50,20,SWP_NOZORDER|SWP_SHOWWINDOW);

		m_Sheet.SetWindowPos(this,rect.right+10,rect.top+35+nHeight/2+5,nWidth,nHeight,SWP_NOZORDER|SWP_SHOWWINDOW);
		
		//获得当前窗口的句柄  
		HWND hWnd = m_Sheet.GetSafeHwnd();  
		//通过HWND获得CWnd指针  
		
		CWnd* pWnd = CWnd::FromHandle(hWnd);  
		m_Sheet.GetClientRect(&rect);
		nWidth = rect.right - rect.left;
		nHeight = rect.bottom-rect.top;
		m_Sheet.GetTabControl()->SetWindowPos(pWnd,0,0,nWidth,nHeight,SWP_NOZORDER|SWP_NOACTIVATE);
	}
}

HBRUSH CSWSScanDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CPropertyPage::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	
	// TODO: Return a different brush if the default is not desired
	return m_brush;
}
BOOL CSWSScanDlg::InitialSWS()
{

	//连接SWS,并显示扫描通道
	if (!m_ctrlSWSDriver.ConnectSWS())
	{
		MessageBox("连接SWS错误");
		return FALSE;
	}
	m_stSWSInitial.iBandSelection=1;
	m_stSWSInitial.iTPS =0;
	m_ctrlSWSDriver.SetInitialInfo(&m_stSWSInitial);
	
	if (!m_ctrlSWSDriver.InitialSWS())
	{
		MessageBox("初始化SWS错误");
		return FALSE;
	}

	return TRUE;
}

void CSWSScanDlg::OnBtnAllRefesh() 
{
	// TODO: Add your control notification handler code here
	CString strMsg;
	m_ctrlListChBox.ResetContent();
	if (!m_ctrlSWSDriver.InitialSWS())
	{
		MessageBox("初始化SWS错误");
		return;
	}
	for (int i=0;i<m_stSWSInitial.ChannelCount;i++)
	{
        strMsg.Format("%d",m_stSWSInitial.auhChannels[i]);
		m_ctrlListChBox.AddString(strMsg);
	}
	UpdateData(FALSE);
}

void CSWSScanDlg::OnBtnSigleIn() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	int nGetSel;
	CString strTemp;
	CString strTemp2;
	BOOL bHas = FALSE;
	nGetSel = m_ctrlListChBox.GetCurSel();
	if (nGetSel == -1)
	{
		MessageBox("请选择通道序号","提示",MB_OK);
		return;
	}
	m_ctrlListChBox.GetText(nGetSel,strTemp);
	m_ctrlListChBox.DeleteString(nGetSel);

	for (int i=0;i<m_ctrlSelChBox.GetCount();i++)
	{
		m_ctrlSelChBox.GetText(i,strTemp2);
		if (strTemp == strTemp2)
		{
			bHas = TRUE;
		}
	}
	if (!bHas)
	{
		m_ctrlSelChBox.AddString(strTemp);
	}
}

void CSWSScanDlg::OnBtnSigleOut() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	int nGetSel;
	CString strTemp;
	nGetSel = m_ctrlSelChBox.GetCurSel();
	if (nGetSel == -1)
	{
		MessageBox("请选择通道序号","提示",MB_OK);
		return;
	}
	m_ctrlSelChBox.GetText(nGetSel,strTemp);
	m_ctrlSelChBox.DeleteString(nGetSel);
	m_ctrlListChBox.AddString(strTemp);
}

void CSWSScanDlg::OnBtnAllIn() 
{
	// TODO: Add your control notification handler code here
	int nSelCount;
	CString strTemp;
	UpdateData(TRUE);
	nSelCount = m_ctrlListChBox.GetCount();
	for (int i=0;i<nSelCount;i++)
	{
		m_ctrlListChBox.GetText(i,strTemp);
		m_ctrlSelChBox.AddString(strTemp);
		m_ctrlListChBox.DeleteString(i);		
	}
}

void CSWSScanDlg::OnBtnAllOut() 
{
	// TODO: Add your control notification handler code here
	int nSelCount;
	CString strTemp;
	UpdateData(TRUE);
	nSelCount = m_ctrlSelChBox.GetCount();
	for (int i=0;i<nSelCount;i++)
	{
		m_ctrlSelChBox.GetText(i,strTemp);
		m_ctrlListChBox.AddString(strTemp);
		m_ctrlSelChBox.DeleteString(i);		
	}	
}

void CSWSScanDlg::SetManualPointTestInfo(pInterleaverProcessInfo pDataInfo,pTestStepShowInfo pData)
{
	//ASSERT(pDataInfo);
	//ASSERT(pData);
    CString strMsg;
	//ASSERT(pDataInfo);
	//ASSERT(pData);
	//m_bInital = bShowType;
    m_pStepInfoPtr = pDataInfo;
	m_pStepShow = pData;
	
	m_dlgOper.SetManualPointTestInfo(m_pStepInfoPtr,m_pStepShow);
	m_dlgDataHandle.SetTestInfo(m_pStepInfoPtr,m_pStepShow);
	

	if (m_pStepInfoPtr !=NULL )
	{
		m_ctrlStepInfo.Set_BackColor(RGB(162,255,255)); //控件背景色  
		m_ctrlStepInfo.Set_TextColor(RGB(0,0,0)); //字体颜色  
		m_ctrlStepInfo.SetFont(200, _T("宋体")); //设置显示字体和大小 
		strMsg.Format("当前测试:(%s)%s-%s",m_pStepInfoPtr->strNode,m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
		m_ctrlStepInfo.SetWindowText(_T(strMsg)); //设置显示内容
	}	
}
////////////////////////////////////////////////////////////////
//函数说明：
//    从控件中获得当前扫描通道
//Add by wanxin
//Time：20140514
/////////////////////////////////////////////////////////////////
void CSWSScanDlg::GetScanChannelInfo(pSWSInitialInfo pChannelInfo)
{
	UpdateData(TRUE);
    CString strTemp;
	pChannelInfo->ChannelCount = m_ctrlSelChBox.GetCount();
	for (int i=0;i<pChannelInfo->ChannelCount ;i++)
	{
		m_ctrlSelChBox.GetText(i,strTemp);
		pChannelInfo->auhChannels[i] = atoi(strTemp);	
	}
}
