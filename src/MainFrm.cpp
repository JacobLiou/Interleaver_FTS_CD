// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "WSSAutoTestSystemDoc.h"
#include "WSSAutoTestSystemView.h"
#include "TestItemView.h"
#include "TreeInfoView.h"
#include "MainFrm.h"
#include "winsock2.h"
#include "DataManage.h"
#include "Login.h"
#include "..\\include\\dllpro.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

extern stLogInfo g_LogInfo;
extern CDataManage dataManage;
extern CBasicClass g_basicobj;
extern char g_chrcfgpath[256];
extern char g_chrreportinipath[256];
extern BOOL g_bprocess;

extern BOOL g_bScanTask;
extern int  g_ScanTaskType;
extern BOOL g_Stop;
extern BOOL g_Skip;
extern BOOL g_GoNext;
UINT RunTestTask(LPVOID pParam);

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
//{{AFX_MSG_MAP(CMainFrame)
ON_WM_CREATE()
ON_WM_MEASUREITEM()
ON_WM_DRAWITEM()
ON_COMMAND(ID_SHOW_LOG, OnShowLog)
ON_COMMAND(ID_SHOW_TABLE, OnShowTable)
ON_COMMAND(ID_START_TESTING, OnStartTesting)
ON_COMMAND(ID_STOP_TESTING, OnStopTesting)
ON_COMMAND(ID_SKIP_TESTING, OnSkipTesting)
ON_COMMAND(ID_ABOUT, OnAbout)
ON_COMMAND(IDC_LOAD_INFO, OnLoadInfo)
ON_EN_SETFOCUS(IDC_EDIT_SN, OnSetfocusSN)
ON_MESSAGE(MYWM_PROGRESS,OnProgress)
ON_WM_TIMER()
//}}AFX_MSG_MAP
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
		ID_INDICATOR_CAPS,
		ID_INDICATOR_NUM,
		ID_INDICATOR_SCRL,
};

/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

UINT RunTestTask(LPVOID pParam)
{
	CMainFrame* pMainWnd = (CMainFrame*)pParam;
	ASSERT(pMainWnd != NULL);
	//= AfxGetMainWnd();
	CWnd* pFrame = pMainWnd->FromHandle(pMainWnd->GetSafeHwnd());
    int i=0;
	while (TRUE)
	{  
		if(g_bprocess)
		{
			if (pFrame->IsWindowEnabled())
			{
				pFrame->SendMessage(MYWM_PROGRESS, i);
				i++;
				if (i >=50)
				{
					i = 0;
					pFrame->SendMessage(MYWM_PROGRESS, i);
				}
				Sleep(50);
			}			
		}	
		else
		{
			i=0;
		}
	}
	
	
	/*	if(pMainWnd == NULL)
	{
	return 0;
	}
	else
	{
	if (!pMainWnd->DoProcessInfo()) 
	{
	pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
	pMainWnd->m_pShowView->m_dlgTestStep.EnableSaveButton(FALSE);
	return 0;
	}
}*/
	
	return 0;
}

CMainFrame::CMainFrame()
{
	// TODO: add member initialization code here
	m_plogDlg = NULL;
	m_bLoadInfo = FALSE;
	m_nTestParamCount = 0;
	m_nTestStepCount = 0;
	m_strProductSN ="CFOI00021460";
}

CMainFrame::~CMainFrame()
{
	g_bprocess = FALSE;
	TerminateProgramThread();
	if (m_plogDlg!=NULL)
	{
		delete m_plogDlg;
		m_plogDlg = NULL;
	}
	//	KillTimer(1);
	
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	if (!m_wndToolBar.CreateEx(this, WS_CHILD| CBRS_TOOLTIPS|CBRS_FLOATING| WS_VISIBLE | CBRS_ALIGN_TOP
		| TBSTYLE_FLAT)||!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}
	
	if (!m_OperToolBar.CreateEx( this, WS_CHILD | CBRS_TOOLTIPS|CBRS_FLOATING|WS_VISIBLE | CBRS_ALIGN_TOP
		| TBSTYLE_FLAT) ||
		!m_OperToolBar.LoadToolBar(IDR_TOOLBAR))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}
	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	//DONGM-PAPER

	/*CString strURL;
//	//http://zh-amtsdb-srv/amts/Sys_CheckLoginInfo.aspx?user=11307&pwd=@Fzj1012
	strURL.Format("http://zh-amtsdb-srv/amts/Sys_CheckLoginInfo.aspx?user=%d&pwd=%s",g_LogInfo.nStaffNumber,g_LogInfo.strPassword);
	if (!m_ctrxml.GetUSERInfoFromPaperless(strURL)) 
	{
		MessageBox("用户名或密码和无纸化上的不一致","提示",MB_OK|MB_ICONERROR);
		return -1;
	}*/

	SetToolBarStyle();
	
	SetMenuStyle();

	ZeroMemory(g_chrcfgpath, sizeof(g_chrcfgpath));
	GetCurrentDirectory(MAX_PATH, g_chrcfgpath);
	//dongm-database
	//创建Log日志窗口
	if (m_plogDlg == NULL)
	{
        m_plogDlg = new  CLogInfoDlg;
	}
	m_plogDlg->Create(IDD_DLG_LOGINFO,this);
	CString strMsg;
	strMsg.Format("Interleaver测试系统V1.0.8.1_20180502");//dongm 
	m_plogDlg->LogInfo(strMsg,COLOR_BLUE);

	this->SetTitle(strMsg);
	this->SetIcon(AfxGetApp()->LoadIcon(IDI_ICON1),TRUE);
	//从数据库中获得通过查询SN获得PN的URL
	if (!m_AccessCtrl.GetSystemConfigInfo(&m_stSystemConfig))
	{
		m_plogDlg->LogInfo(m_AccessCtrl.GetErrorMsg(),COLOR_BLUE);
	}
	UpdateData(FALSE);
	//	SetTimer(1,1000,NULL);
	HANDLE hThread;
	DWORD dwThreadID;
	hThread = CreateThread(NULL,0,(LPTHREAD_START_ROUTINE)RunTestTask,this,0,&dwThreadID);

	memset(m_tszComputerName, 0, 32);
	DWORD dwNameLen = 32;
	GetComputerName(m_tszComputerName, &dwNameLen);
	ZeroMemory(m_OutStationID, 64 * sizeof(char));
	ZeroMemory(m_OutStationName, 64 * sizeof(char));
	char* pcharOutString = NULL;
	if (m_TasFun.LoadDll())
	{
		{
			//rjf test
			//"ITPC180002"
			bool bRunFlag = m_TasFun.getStationName(m_tszComputerName, m_OutStationID, 64, m_OutStationName, 64, &pcharOutString);
			if (!bRunFlag)
			{
				bRunFlag = m_TasFun.getStationName(m_tszComputerName, m_OutStationID, 64, m_OutStationName, 64, &pcharOutString);
				if (!bRunFlag)
				{
					CString strMsg = "";
					strMsg.Format("获取工位信息失败，电脑%s,%s", m_tszComputerName, pcharOutString);
					AfxMessageBox(strMsg);
					return false;
				}
			}
		}
	}

	SWMsgCheckShow();
	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers
void CMainFrame::OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct) 
{
	
	m_menu.MeasureItem(lpMeasureItemStruct);	
	
	//CFrameWnd::OnMeasureItem(nIDCtl, lpMeasureItemStruct);
}

void CMainFrame::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	
	m_menu.DrawItem(lpDrawItemStruct);
}

BOOL CMainFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	//窗口分割
	int width = GetSystemMetrics (SM_CXSCREEN); 
    int height= GetSystemMetrics (SM_CYSCREEN); 
	m_splitter.CreateStatic(this,1,2);	
	m_splitter.CreateView(0,0,RUNTIME_CLASS(CTreeInfoView),CSize(width/4,100),pContext);
	m_splitter.CreateView(0,1,RUNTIME_CLASS(CWSSAutoTestSystemView),CSize(width*3/4,100),pContext);
	
	m_pTreeInfoView = (CTreeInfoView*)m_splitter.GetPane(0,0);
	m_pShowView = (CWSSAutoTestSystemView*)m_splitter.GetPane(0,1);
	
	return TRUE;
	//return CFrameWnd::OnCreateClient(lpcs, pContext);
}

void CMainFrame::SetToolBar1Style()
{
	CRect rect;
	TEXTMETRIC tm; 
	CDC* pDC;
	int nFontHeight,nMargin;
	//位置，ID，风格，宽度
	//设置PN的标签
	m_wndToolBar.SetButtonInfo(0, IDC_STATIC_PN, TBBS_BUTTON,0);
	m_wndToolBar.GetItemRect(0, &rect);
	rect.top +=10; //保证PN内容可见
	rect.left+=30;
	rect.right+=30;
	rect.bottom+=20;
	
	nMargin = rect.right;
	PNStatic.Create(NULL,WS_VISIBLE|WS_TABSTOP|ES_AUTOHSCROLL|SS_CENTERIMAGE , rect, &m_wndToolBar, IDC_STATIC_PN);
	PNStatic.SetWindowText("PN:");	
	m_wndToolBar.SetSizes(CSize(60,50),CSize(32,32));
	RepositionBars(AFX_IDW_CONTROLBAR_FIRST, AFX_IDW_CONTROLBAR_LAST, 0);
	
	//添加Combox*/
	m_wndToolBar.SetButtonInfo(1, IDC_COMBOX_PN,TBBS_BUTTON, 1);//TBBS_SEPARATOR TBBS_BUTTON
	m_wndToolBar.GetItemRect(1, &rect);
	rect.top +=15; //保证PN内容可见
	rect.left = nMargin+15;
	rect.right +=150;
	rect.bottom +=20;
	nMargin = rect.right;
	m_ctrlPN.Create(CBS_DROPDOWNLIST|WS_VISIBLE|WS_TABSTOP|CBS_AUTOHSCROLL|CBS_HASSTRINGS,rect, &m_wndToolBar, IDC_COMBOX_PN);
	//m_wndToolBar.SetSizes(CSize(150,50),CSize(32,32));
	RepositionBars(AFX_IDW_CONTROLBAR_FIRST, AFX_IDW_CONTROLBAR_LAST, 0);
	
	//设置SN标签
	m_wndToolBar.GetItemRect(2, &rect);
	m_wndToolBar.SetButtonInfo(2, IDC_STATIC_SN, TBBS_BUTTON|TBBS_GROUP, 2);
	rect.left = nMargin + 15;
	rect.right= nMargin + 40;
	nMargin = rect.right;
	SNStatic.Create(NULL,WS_VISIBLE|WS_TABSTOP|ES_AUTOHSCROLL|SS_CENTERIMAGE|ES_LEFT , rect, &m_wndToolBar, IDC_STATIC_SN);
	SNStatic.SetWindowText("SN:");
	RepositionBars(AFX_IDW_CONTROLBAR_FIRST, AFX_IDW_CONTROLBAR_LAST, 0);
	
	//添加SN EDIT
	m_wndToolBar.GetItemRect(3, &rect);	
	m_wndToolBar.SetButtonInfo(3, IDC_EDIT_SN, TBBS_BUTTON, 3);		
	rect.top +=13; //保证SN内容可见
	rect.left = nMargin+15;
	rect.right =nMargin+150;
	rect.bottom -=10;
	//m_wndToolBar.SetSizes(CSize(210,50),CSize(32,32));
	m_ctrlSN.Create(WS_CHILD|WS_VISIBLE|SS_CENTERIMAGE|WS_TABSTOP, rect, &m_wndToolBar, IDC_EDIT_SN);//WS_TABSTOP|ES_AUTOHSCROLL|SS_CENTERIMAGE|ES_WANTRETURN
	m_ctrlSN.CanUndo();
	
	rect= CRect(0,0,0,0); 
	m_ctrlSN.GetClientRect(&rect); 
	pDC= m_ctrlSN.GetDC(); 	
	pDC->GetTextMetrics(&tm); 
	nFontHeight= tm.tmHeight + tm.tmExternalLeading; 
	nMargin= (rect.Height() - nFontHeight) / 2;  
	rect.DeflateRect(0,nMargin);
	m_ctrlSN.SetRectNP(&rect); 
	//m_wndToolBar.SetSizes(CSize(200,50),CSize(32,32));
	RepositionBars(AFX_IDW_CONTROLBAR_FIRST, AFX_IDW_CONTROLBAR_LAST, 0);
	
	m_rebar.Create(this);
	m_rebar.AddBar(&m_wndToolBar);
	REBARBANDINFO barinfo;
	barinfo.cbSize = sizeof(barinfo);
	barinfo.fMask = RBBIM_BACKGROUND;	
	m_wndToolBar.ModifyStyle(0,TBSTYLE_TRANSPARENT);	
	barinfo.hbmBack = ::LoadBitmap(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP1));
	m_rebar.GetReBarCtrl().SetBandInfo(0,&barinfo);
	m_wndToolBar.EnableToolTips();
}

//////////////////////////////////////////////////////////////////
//函数说明：
//    设置ToolBar2的类型
//Add by wanxin
//20140410
//////////////////////////////////////////////////////////////////
void CMainFrame::SetToolBarStyle()
{
	int record = 0;
	CString menutext;
	CCHAR* c_temp;
	SetToolBar1Style();
	
	m_OperToolBar.SetButtons(NULL,6);
	for (int m = 0;m<6;m++)
	{		
		//if ((m+1) % 3 ==0)
		//		m_OperToolBar.SetButtonStyle(m,TBBS_SEPARATOR);	
		//	else
		{			
			m_OperToolBar.SetButtonInfo(m,IDC_LOAD_INFO+record,TBBS_BUTTON,record);			
			menutext.LoadString(IDC_LOAD_INFO+record);
			record+=1;			
			c_temp=menutext.GetBuffer(menutext.GetLength()+1);
			c_temp[menutext.GetLength()+1]='\n';
			m_OperToolBar.SetButtonText(m,c_temp);
		}
	}
	//设置Toolbar Button的大小
	m_OperToolBar.GetToolBarCtrl().SetButtonSize(CSize(60,55));	
	m_toolimages.Create(32,32,ILC_COLOR16|ILC_MASK,0,0);
	//加载图像列表
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON6));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON7));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON8));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON9));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON17));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON11));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON12));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON15));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON13));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON14));
	
	m_OperToolBar.GetToolBarCtrl().SetHotImageList(&m_toolimages);
	m_toolimages.Detach();
	//创建工具栏图像列表
	m_toolimages.Create(32,32,ILC_COLOR32|ILC_MASK,1,1);
	
	//加载图像列表
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON6));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON7));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON8));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON9));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON17));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON11));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON12));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON15));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON13));
	m_toolimages.Add(AfxGetApp()->LoadIcon(IDI_ICON14));
	
	m_OperToolBar.GetToolBarCtrl().SetImageList(&m_toolimages);
	m_toolimages.Detach();
	
	m_rebar2.Create(this);
	m_rebar2.AddBar(&m_OperToolBar);
	REBARBANDINFO barinfo2;
	barinfo2.cbSize = sizeof(barinfo2);
	barinfo2.fMask = RBBIM_BACKGROUND;
	
	m_OperToolBar.ModifyStyle( 0,TBSTYLE_TRANSPARENT);	
	barinfo2.hbmBack = ::LoadBitmap(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDB_BITMAP2));
	m_rebar2.GetReBarCtrl().SetBandInfo(0,&barinfo2);
	m_OperToolBar.EnableToolTips();
	
	MSG msg;
	msg.hwnd = m_OperToolBar.m_hWnd;
	msg.message = WM_MOUSEMOVE;
	
	m_OperToolBar.FilterToolTipMessage(&msg);
}
/////////////////////////////////////////////////////////
//函数说明：
//    设置Menu的类型
//Add by wanxin
/////////////////////////////////////////////////////////
void CMainFrame::SetMenuStyle()
{
	m_imagelist.Create(16,16,ILC_COLOR32|ILC_MASK,0,0);	
	m_imagelist.Add(AfxGetApp()->LoadIcon(IDI_ICON1));
	HICON temp;
	CWSSAutoTestSystemApp* tempapp = (CWSSAutoTestSystemApp*)AfxGetApp();
	for (int i = 1 ;i<7;i++)
	{
		CString c_index,c_tempstr;
		c_index.Format("%i",i);
		
		
		c_tempstr = m_basicoper.ExtractFilePath();		
		c_tempstr+="Images\\"+c_index+".ico";		
		temp = (HICON)::LoadImage(NULL,c_tempstr,IMAGE_ICON,16,16,LR_LOADFROMFILE);
		m_imagelist.Add(temp);
	}	
	m_menu.m_imagelist = &m_imagelist;
	m_menu.AttachMenu(GetMenu()->GetSafeHmenu());
}

void CMainFrame::OnAbout() 
{
	// TODO: Add your command handler code here
	
}


///////////////////////////////////////////////////
//函数说明：
//    结束进程中的所有线程
//Add by wanxin
///////////////////////////////////////////////////
void CMainFrame::TerminateProgramThread()
{
	//	successfully terminate this program
	DWORD pid = 0;
	HANDLE hProcess;
	
	GetWindowThreadProcessId(m_hWnd, &pid);	
	hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid); 
	TerminateProcess(hProcess, 0);
}


void CMainFrame::OnShowLog() 
{
	// TODO: Add your command handler code here
	if (m_plogDlg->ShowWindow(SW_SHOW))
	{
		m_plogDlg->ShowWindow(SW_HIDE);
	}
	else
	{
		m_plogDlg->ShowWindow(SW_SHOWNORMAL);
	}
}

void CMainFrame::OnShowTable() 
{
	// TODO: Add your command handler code here
	
}



///////////////////////////////////////////////////////
//函数说明：
//    单步骤操作函数
//Add by wanxin
//Time：20140416
///////////////////////////////////////////////////////////
BOOL CMainFrame::DoStepInfo(int nStepIndex)
{
	BOOL bSucceful = FALSE;
	CString strURL,strTemp;
	CString strFileName;
	try
	{	
		//解析测试步骤,动态创建步骤显示界面
		/*	m_pShowView->m_dlgTestStep.SetStepInfo(&m_stProcessInfo[nStepIndex],FALSE);	
		
		  //判断节点标识，如果为最后一个步骤，下载XML模板
		  if (m_stProcessInfo[nStepIndex].nNodeFlag ==1)
		  {
		  //下载XML模板
		  strURL = m_stProcessInfo[nStepIndex].strTemplate;
		  
			strTemp = m_basicoper.ExtractFilePath();
			
			  strFileName.Format("%s\\temp.xml",strTemp);
			  //获得XML模板文件
			  if (!m_ctrxml.GetHtmlSource(strURL,strFileName))
			  {
			  throw"从无纸化系统获得节点模板错误";
			  }	
	}*/
		
		bSucceful = TRUE;
	}
	catch (char* pstrMsg)
	{
		m_strErrorMsg = pstrMsg;
		bSucceful = FALSE;
	}
	catch (...)
	{
		m_strErrorMsg = "测试过程中出现未知错误";
		bSucceful = FALSE;		
	}
	return bSucceful;
}

///////////////////////////////////////////////////////
//函数说明：
//    根据测试步骤进行各测试步骤内容函数
//Add by wanxin
//Time：20140416
///////////////////////////////////////////////////////////
BOOL CMainFrame::DoProcessInfo()
{
	BOOL bSucceful = FALSE;
	try
	{
		m_pShowView->m_dlgTestStep.EnableSaveButton(TRUE);
		//测试步骤内容
		/*	for (int nTestIndex =0;nTestIndex<m_nTestStepCount;nTestIndex++)
		{
		if (m_stStepInfo[nTestIndex].bDoOrNot)
		{			
		g_GoNext = FALSE;
		
		  //获得当前测试步骤状态若测试步骤正常则直接跳过，否则进入步骤测试函数
		  if (!m_AccessCtrl.GetTestStatusByTestStep(m_strProductSN,m_stStepInfo[nTestIndex].strStepCaption,
		  m_stStepInfo[nTestIndex].strProcess,&m_stStatus))
		  {
		  if (!DoStepInfo(nTestIndex))
		  {
		  throw m_strErrorMsg.GetBuffer(0);
		  }
		  
			while (TRUE)
			{
			if (g_GoNext)
			{
			break;
			}
			
			  }
			  }
			  else 				
			  {
			  if (m_stStatus.nStepStatus == 1)
			  {
			  continue;
			  }
			  else
			  {
			  if (!DoStepInfo(nTestIndex))
			  {
			  throw m_strErrorMsg.GetBuffer(0);
			  }
			  
				while (TRUE)
				{
				if (g_GoNext)
				{
				break;
				}
				
				  }
				  }
				  }
				  
					}
					
	}*/
		bSucceful = TRUE;
	}
	catch (char* pstrMsg)
	{
		m_plogDlg->LogInfo(pstrMsg,COLOR_RED);	
		bSucceful = FALSE;
		AfxMessageBox(pstrMsg);		
	}
	catch (...)
	{
		m_plogDlg->LogInfo("测试过程中出现未知错误",COLOR_RED);	
		bSucceful = FALSE;
		AfxMessageBox("测试过程中出现未知错误");		
	}
	return bSucceful;	
}


void CMainFrame::OnStartTesting() 
{
	// TODO: Add your command handler code here
	int nID =-1;
	HANDLE hThread;
	DWORD dwThreadID;
	if (!m_bLoadInfo)
	{
		AfxMessageBox("请先加载信息后再测试");
		return;
	}
	nID = MessageBox("是否开始进行测试,是/否?","提示",MB_YESNO);
	if (nID ==IDYES)
	{		
		hThread = CreateThread(NULL,0,(LPTHREAD_START_ROUTINE)RunTestTask,this,0,&dwThreadID);
	}
	else
	{
		m_plogDlg->LogInfo("开始测试取消",COLOR_RED);
	}
}

void CMainFrame::OnStopTesting() 
{
	// TODO: Add your command handler code here
	
	
}

void CMainFrame::OnSkipTesting() 
{
	// TODO: Add your command handler code here
	
}
/////////////////////////////////////////////////////////////////
//函数说明：
//    根据测试步骤下载相应的测试模板
//Add by wanxin
//Time:20140414
////////////////////////////////////////////////////////////////
BOOL CMainFrame::DownLoadTestXML()
{
	CString strURL,strFileName;
	DWORD dwBuf[256];
    int nNodeCount;
	CString strname;
	CString strErrMsg;
	//根据测试步骤获得下载模板地址，并下载模板
	if (!m_AccessCtrl.GetPaperlessURLInfoByTestProcess(m_stTestProcess.strTestProcess,strURL))
	{
		m_strErrorMsg =m_AccessCtrl.GetErrorMsg();
        return FALSE;
	}
	if (m_stTestProcess.strTestProcess.CompareNoCase("预调")==0)
	{
		m_strXMLFile.Format("%s\\config\\预调.xml",m_basicoper.ExtractFilePath());
		strURL.Replace("%s",m_strProductSN);
		if (!m_ctrxml.GetHtmlSource(strURL,m_strXMLFile)) 
		{
			m_strErrorMsg =m_ctrxml.GetErrorMsg();
			return FALSE;
		}
		
		m_ctrxml.LoadXmlFile(m_strXMLFile);
		
		//改写无纸化模板头部，确定是哪种测试模板
        ZeroMemory(dwBuf, 256 * sizeof(DWORD));
		nNodeCount = 0;
		m_ctrxml.FindNodeByTag(strErrMsg, "BaseName", "SOFTWARE", dwBuf, nNodeCount);
		if (nNodeCount == 0)
			m_strErrorMsg =  "XML文件结点不完整，无上传的初测与终测类型!";
		
		m_ctrxml.ModifyNode("NodeValue","1830-F",dwBuf[0]);
		
	
		
	}
	else if(m_stTestProcess.strTestProcess.CompareNoCase("调节")==0)
	{
		m_strXMLFile.Format("%s\\config\\调节.xml",m_basicoper.ExtractFilePath());
		strURL.Replace("%s",m_strProductSN);
		if (!m_ctrxml.GetHtmlSource(strURL,m_strXMLFile)) 
		{
			m_strErrorMsg =m_ctrxml.GetErrorMsg();
			return FALSE;
		}
		m_ctrxml.LoadXmlFile(m_strXMLFile);
		//改写无纸化模板头部，确定是哪种测试模板
        ZeroMemory(dwBuf, 256 * sizeof(DWORD));
		nNodeCount = 0;
		m_ctrxml.FindNodeByTag(strErrMsg, "BaseName", "SOFTWARE", dwBuf, nNodeCount);
		if (nNodeCount == 0)
			m_strErrorMsg =  "XML文件结点不完整，无上传的初测与终测类型!";
		
		m_ctrxml.ModifyNode("NodeValue","1830-A",dwBuf[0]);
	
	}
	else if(m_stTestProcess.strTestProcess.CompareNoCase("初测")==0)
	{
		m_strXMLFile.Format("%s\\config\\初测.xml",m_basicoper.ExtractFilePath());
		strURL.Replace("%s",m_strProductSN);
		if (!m_ctrxml.GetHtmlSource(strURL,m_strXMLFile)) 
		{
			m_strErrorMsg =m_ctrxml.GetErrorMsg();
			return FALSE;
		}
		m_ctrxml.LoadXmlFile(m_strXMLFile);
		//改写无纸化模板头部，确定是哪种测试模板
        ZeroMemory(dwBuf, 256 * sizeof(DWORD));
		nNodeCount = 0;
		m_ctrxml.FindNodeByTag(strErrMsg, "BaseName", "SOFTWARE", dwBuf, nNodeCount);
		if (nNodeCount == 0)
			m_strErrorMsg =  "XML文件结点不完整，无上传的初测与终测类型!";
		
		m_ctrxml.ModifyNode("NodeValue","1830-P",dwBuf[0]);
	
	}
	else if(m_stTestProcess.strTestProcess.CompareNoCase("终测")==0)
	{
		m_strXMLFile.Format("%s\\config\\终测.xml",m_basicoper.ExtractFilePath());
		strURL.Replace("%s",m_strProductSN);
		if (!m_ctrxml.GetHtmlSource(strURL,m_strXMLFile)) 
		{
			m_strErrorMsg =m_ctrxml.GetErrorMsg();
			return FALSE;
		}
		m_ctrxml.LoadXmlFile(m_strXMLFile);
		//改写无纸化模板头部，确定是哪种测试模板
        ZeroMemory(dwBuf, 256 * sizeof(DWORD));
		nNodeCount = 0;
		m_ctrxml.FindNodeByTag(strErrMsg, "BaseName", "SOFTWARE", dwBuf, nNodeCount);
		if (nNodeCount == 0)
			m_strErrorMsg =  "XML文件结点不完整，无上传的初测与终测类型!";
		
		m_ctrxml.ModifyNode("NodeValue","1830",dwBuf[0]);
		
	}
		m_ctrxml.FindNodeByTag(strErrMsg, "BaseName", "USER", dwBuf, nNodeCount);
		if (nNodeCount == 0)
			m_strErrorMsg =  "XML文件结点不完整，无上传的初测与终测类型!";
		strname.Format("%d",g_LogInfo.nStaffNumber);
		m_ctrxml.ModifyNode("NodeValue",strname,dwBuf[0]);
		m_ctrxml.CloseXMLFile();
	m_plogDlg->LogInfo("下载无纸化模板成功",COLOR_BLUE);
	
	return TRUE;
}

BOOL CMainFrame::GetProductInfoFromFusion(pAtdSNInfo snInfo)
{
	CString strSWName = "SW2227_ITL_CDFTS_V1.0.2.0       2024-05-07";
	UpdateData(TRUE);
	//从无纸化上根据SN查询PN 
	m_ctrlSN.GetWindowText(m_strProductSN);
	if (m_strProductSN.IsEmpty())
	{
		throw"请先填写SN号";
	}
	m_stSNInfo.strSN = m_strProductSN;
	if (m_TasFun.getProductKeyInfo) //获取模板信息
	{
		char pchrPNBuffer[64];
		ZeroMemory(pchrPNBuffer, 64 * sizeof(char));
		char pchrSpecBuffer[64];
		ZeroMemory(pchrSpecBuffer, 64 * sizeof(char));
		char pchrWOBuffer[64];
		ZeroMemory(pchrWOBuffer, 64 * sizeof(char));
		char pchrProcessBuffer[64];
		ZeroMemory(pchrProcessBuffer, 64 * sizeof(char));
		char pchrStatusBuffer[64];
		ZeroMemory(pchrStatusBuffer, 64 * sizeof(char));
		char pchrInterProBuffer[64];
		ZeroMemory(pchrInterProBuffer, 64 * sizeof(char));
		char pchrTemplate[1024];
		ZeroMemory(pchrTemplate, 1024 * sizeof(char));
		char* pcharOutString = NULL;
		bool bRunFlag = m_TasFun.getProductKeyInfo(m_stSNInfo.strSN, pchrPNBuffer, 64,
			pchrSpecBuffer, 64, pchrWOBuffer, 64, pchrProcessBuffer, 64,
			pchrStatusBuffer, 64, &pcharOutString);
		CString strMsg;
		if (bRunFlag)
		{
			strMsg.Format("		%s@%s@%s@%s.xml",
				pchrPNBuffer, pchrProcessBuffer, pchrWOBuffer, pchrSpecBuffer, pchrWOBuffer);
			strSWName = strSWName + strMsg;

			snInfo->strPN.Format("%s", pchrPNBuffer);
			snInfo->strSpec.Format("%s", pchrSpecBuffer);
			snInfo->strSpecNo.Format("%s", pchrSpecBuffer);
			snInfo->strProcessType.Format("%s", pchrProcessBuffer);
			snInfo->strSO.Format("%s", pchrWOBuffer);
			//if 转换成内部工序
			m_TasFun.getTestProcessCode(pchrPNBuffer, pchrProcessBuffer, pchrInterProBuffer, 64, &pcharOutString);
			
			CString strinifile;
			strinifile.Format("%s//config//SystemConfig.ini", g_chrcfgpath);
			int error = 0;
			char chRootPath[256] = { 0 };
			GetPrivateProfileString("SystemConfig", "DataRootPath", "", chRootPath, sizeof(chRootPath), strinifile);
			if (strlen(chRootPath) < 1)
			{
				MessageBox("读取数据存储根目录 配置出错!", "ERROR", MB_ICONERROR);
				return FALSE;
			}
			char chSNPath[MAX_PATH] = { 0 };
			char *pErrMsg = NULL;

			if (!m_TasFun.createSNDataRootDir(m_stSNInfo.strSN.GetBuffer(0), chRootPath, chSNPath, MAX_PATH, &pErrMsg))
			{
				CString strErr = "";
				strErr.Format("创建SN路径出错：%s", pErrMsg);
				MessageBox(strErr, "ERROR", MB_ICONERROR);
				return FALSE;
			}
			CString m_DataPathPN = chSNPath;
			m_DataPathPN.Replace(m_stSNInfo.strSN, "");
			m_SaveDataPath = m_DataPathPN;
			//rjf test
			//m_SaveDataPath = "C:\\Users\\jruan01\\OneDrive - kochind.com\\Documents\\source code fusion\\SW2227_ITL_FTS_CD\\bin\\data";
		}
		else
		{
			strMsg.Format("获取产品信息%s", pcharOutString);
			AfxMessageBox(strMsg);
			return FALSE;
		}

	}
	else
	{
		AfxMessageBox("1获取模板信息数据错误");
		return FALSE;
	}
	if (m_LoginMode.Find("RD") != -1)
	{
		strSWName += "工程路径：TP/TT/NA/TD/CF";
	}
	else if (m_LoginMode.Find("DEBUG") != -1)
	{
		strSWName += "工程路径：TP/TT/NA/TD/CF";
	}
	else
	{
		strSWName += "工程路径：NA";
	}
	SetWindowText(strSWName);
	//SetWindowText(strSWName);
	return TRUE;
}

/////////////////////////////////////////////////////////////////
//函数说明：
//    根据PN查询测试步骤、配置等信息函数
//Add by wanxin
//Time:20140414
////////////////////////////////////////////////////////////////
BOOL CMainFrame::initalConfigInfo()
{
	BOOL bSucessful = FALSE;
	CString strURL;
	CString strMsg,strFileName;
	CString strPath;
	try
	{
		
		UpdateData(TRUE);		
		//从无纸化上根据SN查询PN 
		m_ctrlSN.GetWindowText(m_strProductSN); 
		if (m_strProductSN.IsEmpty())
		{
			throw"请先填写SN号";
		}
		m_stSNInfo.strSN = m_strProductSN;
		strURL.Format("%s%s",m_stSystemConfig.strPaperlessSNURL,m_strProductSN);
		
		//从无纸化系统中获得当前SN产品的基本信息
		if (!GetProductInfoFromFusion(&m_stSNInfo))
		{
			strMsg.Format("%s\n无纸化上获得PN错误",m_ctrxml.GetErrorMsg());
			m_plogDlg->LogInfo("无纸化上获得PN错误",COLOR_RED);
			throw strMsg.GetBuffer(0);
		}
		
		m_ctrlPN.AddString(m_stSNInfo.strPN);
		m_ctrlPN.SetCurSel(0);
		UpdateData(FALSE);	
		
		if (m_stSNInfo.strPN.IsEmpty() ||m_strProductSN.IsEmpty() )
		{
			throw"产品SN或PN不能为空,请确认";
		}
		
		strMsg.Format("产品当前PN:%s",m_stSNInfo.strPN);
		m_plogDlg->LogInfo(strMsg,COLOR_BLUE);
		strMsg.Format("产品当前SN:%s",m_strProductSN);
		m_plogDlg->LogInfo(strMsg,COLOR_BLUE);
		m_strPN=m_stSNInfo.strPN;
		m_stTestProcess.strPN = m_stSNInfo.strPN;//CFOI2CORE_TJ CFOI_SXGPTJ  CFOI_CORE_SE
		m_stTestProcess.strProcessCode = m_stSNInfo.strProcessType;//m_stSNInfo.strProcessType;CFOI_SXGPTJ//
		
		//根据无纸化返回的代码，从数据库配置中获得测试步骤
		if (!m_AccessCtrl.GetTestProcessInfoByCode(&m_stTestProcess)) 
		{
            strMsg.Format("当前产品工艺步骤代码为:%s",m_stSNInfo.strProcessType);
            m_plogDlg->LogInfo(strMsg,COLOR_RED);
			throw "当前工艺步骤不在测试步骤范围，请确认后再测试";
		}
		strMsg.Format("产品当前测试步骤:%s --- %s",m_stTestProcess.strProcessName,m_stTestProcess.strTestProcess);
		m_plogDlg->LogInfo(strMsg,COLOR_BLUE);
		if (0==strcmp("CORE 测试",m_stTestProcess.strProcessName)) 
		{
			m_bspeccheck=TRUE;
		}
		else
		{
            m_bspeccheck=FALSE;
		}
		//从数据库配置中读取对应PN的测试步骤
		if (!m_AccessCtrl.GetProcessInfoByPN(m_stTestProcess,m_stStepInfo,m_nTestStepCount))
		{
			strMsg = m_AccessCtrl.GetErrorMsg();
			throw strMsg.GetBuffer(0);
		}
		m_bAllCH=m_stStepInfo->bAllCH;
		//本地保存
		//		if (m_stSystemConfig.bLocalOn)
		//		{
		//			strPath.Format("%s\\%s",m_stSystemConfig.strLocalPath);
		//			g_basicobj.CreateFullPath(strPath);
		//		}
		//服务器保存
		/*if (m_stSystemConfig.bServerOn)
		{
			strPath.Format("%s\\%s\\%s",m_stSystemConfig.strServerPath,m_stSNInfo.strPN,m_strProductSN);
			g_basicobj.CreateFullPath(strPath);
		}*/
		
		//下载相应测试步骤模板
		if (!LoadFusionTemplt())
		{
			throw m_strErrorMsg.GetBuffer(0);
		}

		//从数据库中读取相应SN的测试步骤状态，如果存在则获得状态，如果不存在则插入该SN的测试步骤状态内容
		for (int i=0;i<m_nTestStepCount;i++)
		{

			//判断该SN的该步骤是否在数据库中存在，如果存在则读取数据，如果不存在则插入一条新的
			m_stTestStatus.strPN = m_stStepInfo[i].strPN;
			m_stTestStatus.strSN = m_strProductSN;
			m_stTestStatus.strStep = m_stStepInfo[i].strStepCaption;
			m_stTestStatus.strProcess = m_stStepInfo[i].strProcess;
			m_stTestStatus.strNode = m_stStepInfo[i].strNode;
			m_stStepInfo[i].strTemplateFile = m_stTestProcess.strTemplateFile;

			if (!m_AccessCtrl.JudeTestStepExsit(&m_stTestStatus)) 
			{
				m_stTestStatus.nStepStatus = 0;
				if (!m_AccessCtrl.InsertInterleaverTestStatus(&m_stTestStatus)) 
				{
					strMsg = m_AccessCtrl.GetErrorMsg();
					throw strMsg.GetBuffer(0);
				}
			}
			else
			{
				//查询当前步骤状态
				if (!m_AccessCtrl.GetTestStatusByTestStep(&m_stTestStatus)) 
				{
					strMsg = m_AccessCtrl.GetErrorMsg();
					throw strMsg.GetBuffer(0);
				}
			}
			if (m_stTestStatus.nStepStatus == 0)
			{
				//显示在树形
				if (!m_pTreeInfoView->AddTestStepInfoToView(&m_stStepInfo[i],m_stTestStatus.nStepStatus))
				{
					strMsg = m_pTreeInfoView->GetErrorMsg();
					throw strMsg.GetBuffer(0);
				}
				//显示测试界面
				if (m_stStepInfo[i].strTestType.CompareNoCase("手动点测")==0)
				{
					ParaseXMLToGetStepParam(&m_stStepInfo[i]);
					m_pShowView->m_dlgTestStep.SetManualPointTestInfo(&m_stStepInfo[i],&m_stStepShow,FALSE);
					//解析XML获得相应Port及测试参数名称
					
				}
				else if (m_stStepInfo[i].strTestType.CompareNoCase("SWS扫描")==0) 
				{
					ParaseXMLToGetStepParam(&m_stStepInfo[i]);
					m_pShowView->m_Sheet.SetCurrentPage(1);
					m_pShowView->m_dlgSWSScan.SetManualPointTestInfo(&m_stStepInfo[i],&m_stStepShow);	
					CString strTemp;
					m_pShowView->m_dlgSWSScan.m_dlgOper.GetSWSScanSavePath(strTemp);
					//m_pShowView->m_dlg
				}
                else if (m_stStepInfo[i].strTestType.CompareNoCase("CD扫描")==0) 
				{
					CString strTemp;
					ParaseXMLToGetStepParam(&m_stStepInfo[i]);
					m_pShowView->m_Sheet.SetCurrentPage(2);
					m_pShowView->m_dlgCDTest.SetManualPointTestInfo(&m_stStepInfo[i],&m_stStepShow,FALSE);
					
					m_pShowView->m_dlgCDTest.GetCDScanSavePath(strTemp);
					
					
				}
				else if (m_stStepInfo[i].strTestType.CompareNoCase("预匹配SN输入")==0) 
				{
					CString strTemp;
					ParaseXMLToGetStepParam(&m_stStepInfo[i]);
					m_pShowView->m_Sheet.SetCurrentPage(3);
//					m_pShowView->m_dlgCDTest.SetManualPointTestInfo(&m_stStepInfo[i],&m_stStepShow,FALSE);
//					
//					m_pShowView->m_dlgCDTest.GetCDScanSavePath(strTemp);
					
					
				}
				else if (m_stStepInfo[i].strTestType.CompareNoCase("Spec区分")==0) 
				{
					CString strTemp;
					ParaseXMLToGetStepParam(&m_stStepInfo[i]);
					m_pShowView->m_Sheet.SetCurrentPage(4);
//					m_pShowView->m_dlgCDTest.SetManualPointTestInfo(&m_stStepInfo[i],&m_stStepShow,FALSE);
//					
//					m_pShowView->m_dlgCDTest.GetCDScanSavePath(strTemp);
					
					
				}
				break;
			}
		}
		bSucessful = TRUE;	
	}
	catch (char* pstrMsg)
	{
		m_plogDlg->LogInfo(pstrMsg,COLOR_RED);
		MessageBox(pstrMsg,"提示",MB_OK|MB_ICONERROR);
		bSucessful = FALSE;
	}
	m_plogDlg->ShowWindow(SW_SHOW);
	
    return bSucessful;
	
}


/////////////////////////////////////////////////////////////////
//函数说明：
//    产品信息加载函数,其中包括根据PN查询测试步骤、配置，
//根据SN查询当前测试状态等
//Add by wanxin
//Time:20140414
////////////////////////////////////////////////////////////////
void CMainFrame::OnLoadInfo() 
{
	//dongm--loadinfo
	// TODO: Add your command handler code here
	UpdateData(TRUE);
	m_bLoadInfo = FALSE;
	
	if (!initalConfigInfo())
	{
		return ;
	}
	
	m_bLoadInfo = TRUE;
	
}
void CMainFrame::OnSetfocusSN() 
{
	// TODO: Add your command handler code here
	m_ctrlSN.SetWindowText("");
	m_strProductSN.Empty();
	m_bLoadInfo =FALSE;
	m_pTreeInfoView->DeletAllInfo();
	m_ctrlPN.ResetContent();
}

BOOL CMainFrame::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	UINT  nKeyCode = pMsg->wParam; // virtual key code of the key pressed   
	
	if (pMsg->message == WM_KEYDOWN)  
	{     
		if ( (nKeyCode == _T('C') || nKeyCode == _T('X')   
			|| nKeyCode == _T('V')) &&   
			(::GetKeyState(VK_CONTROL) & 0x8000) )  
		{  
			::TranslateMessage(pMsg);  
			::DispatchMessage(pMsg);  
			return(TRUE);  
			
		}  
	} 
	return CFrameWnd::PreTranslateMessage(pMsg);
}

void CMainFrame::SplitPortName(LPCSTR lpPortNameArry)
{
	char szBuf[MAX_PATH];
	char *token =NULL;
	char spec[] =",";
	CString strTemp;
	int nCount;
    ZeroMemory(szBuf,sizeof(char)*MAX_PATH);
	strcpy(szBuf,lpPortNameArry);
    nCount =0;
	token = strtok(szBuf,spec);
	ASSERT(token);
	strTemp = token;
	strTemp.MakeLower();
    m_stStepShow.stData[nCount].strPortName = strTemp;
	
	nCount ++;
	while(TRUE)
	{
		token = strtok(NULL,spec);
		if (token ==NULL)
		{
			break;
		}
		strTemp = token;
		strTemp.MakeLower();
		m_stStepShow.stData[nCount].strPortName = strTemp;
		nCount ++;
	}
	if (NULL==StrStrI(m_stStepShow.stData[nCount-1].strPortName,"To")) 
	{
		m_stStepShow.b1x4flag=TRUE;
	}
	else
	{
       m_stStepShow.b1x4flag=FALSE;
	}
	m_stStepShow.nPortCount = nCount;
}

/////////////////////////////////////////////////////////////////
//函数说明：
//    解析无纸化模板，根据step和PortName获得参数信息
//
//Add by wanxin
//Time:20140414
////////////////////////////////////////////////////////////////
BOOL CMainFrame::ParaseXMLToGetStepParam(pInterleaverProcessInfo pDataInfo,LPCSTR lpstrTemp)
{
	CString strTemp;
	strTemp = pDataInfo->strPortName;
    //解析Port名称
	SplitPortName(strTemp);
	
	//根据Port名称、Step寻找XML并获得相应的节点内容
    if(!GetStepParamInfoFromFusion(m_bAllCH,pDataInfo->strTemplateFlag,lpstrTemp,&m_stStepShow))
	{
		m_strErrorMsg =m_ctrxml.GetErrorMsg();
		return FALSE;
	}
	
	return TRUE;
}

BOOL CMainFrame::GetStepParamInfoFromFusion(bool bAllCH, LPCSTR lpstrStepCaption, LPCSTR lpTemp, pTestStepShowInfo pData)
{

	BOOL bSuccessful = FALSE;
	CString strFileName;
	CString strURL, strTemp;
	int nCount = 0;
	int nPortCount;
	try
	{
		if (bAllCH)
		{
			if (pData->nPortCount>4)
			{
				nPortCount = pData->nPortCount + 1;
				pData->stData[pData->nPortCount].strPortName = "Mux-Port5";
			}
			else if (pData->nPortCount<4)
			{
				nPortCount = pData->nPortCount + 96;
				for (int nfreq = 0;nfreq<48;nfreq++)
				{
					if (NULL == StrStrI(pData->stData[0].strPortName, "odd"))
					{
						strTemp.Format("%s-%d", pData->stData[0].strPortName, 191300 + nfreq * 100);
						pData->stData[nfreq + 50].strPortName = strTemp;
						strTemp.Format("%s-%d", pData->stData[1].strPortName, 191350 + nfreq * 100);
						pData->stData[nfreq + 2].strPortName = strTemp;
					}
					else
					{
						strTemp.Format("%s-%d", pData->stData[0].strPortName, 191350 + nfreq * 100);
						pData->stData[nfreq + 2].strPortName = strTemp;

						strTemp.Format("%s-%d", pData->stData[1].strPortName, 191300 + nfreq * 100);
						pData->stData[nfreq + 50].strPortName = strTemp;

					}
				}
			}
			else
			{
				nPortCount = pData->nPortCount + 96 * 2;
				pData->stData[98].strPortName = pData->stData[2].strPortName;
				pData->stData[99].strPortName = pData->stData[3].strPortName;
				for (int nfreq = 0;nfreq<48;nfreq++)
				{
					if (NULL == StrStrI(pData->stData[0].strPortName, "odd"))
					{
						strTemp.Format("%s-%d", pData->stData[0].strPortName, 191300 + nfreq * 100);
						pData->stData[nfreq + 50].strPortName = strTemp;
						strTemp.Format("%s-%d", pData->stData[1].strPortName, 191350 + nfreq * 100);
						pData->stData[nfreq + 2].strPortName = strTemp;
					}
					else
					{
						strTemp.Format("%s-%d", pData->stData[0].strPortName, 191350 + nfreq * 100);
						pData->stData[nfreq + 2].strPortName = strTemp;

						strTemp.Format("%s-%d", pData->stData[1].strPortName, 191300 + nfreq * 100);
						pData->stData[nfreq + 50].strPortName = strTemp;

					}
				}
				int nfreq = 0;
				for (nfreq = 0;nfreq<48;nfreq++)
				{
					if (NULL == StrStrI(pData->stData[98].strPortName, "odd"))
					{
						strTemp.Format("%s-%d", pData->stData[98].strPortName, 191300 + nfreq * 100);
						pData->stData[nfreq + 148].strPortName = strTemp;
						strTemp.Format("%s-%d", pData->stData[99].strPortName, 191350 + nfreq * 100);
						pData->stData[nfreq + 100].strPortName = strTemp;
					}
					else
					{
						strTemp.Format("%s-%d", pData->stData[98].strPortName, 191350 + nfreq * 100);
						pData->stData[nfreq + 100].strPortName = strTemp;

						strTemp.Format("%s-%d", pData->stData[99].strPortName, 191300 + nfreq * 100);
						pData->stData[nfreq + 148].strPortName = strTemp;

					}
				}
			}
		}
		else
		{
			nPortCount = pData->nPortCount;
		}
		
		for (int nIndex = 0;nIndex < nPortCount;nIndex++)
		{
			nCount = 0;
			int nPortCount = m_FusionTemplt.GetAllPortsCount();
			if (nPortCount == 0)
			{
				CString strMsg = "";
				strMsg.Format("模板获取端口数量为空！");
				AfxMessageBox(strMsg);
				return FALSE;
			}
			CPortAttr *pPorts = new CPortAttr[nPortCount];
			m_FusionTemplt.GetAllPorts(pPorts, nPortCount);
			//pData->stData[nIndex].strPortName.GetBuffer(0)
			char chPortName[256] = { 0 };
			for (int nPort = 0;nPort < nPortCount;nPort++)
			{
				if (StrStrI(pData->stData[nIndex].strPortName.GetBuffer(0), pPorts[nPort].m_Name) !=NULL)
				{
					strcpy_s(chPortName, pPorts[nPort].m_Name);
					break;
				}
				pData->stData[nIndex].strPortName.ReleaseBuffer();
			}


			int nParamCount = m_FusionTemplt.GetAllParamsCountByPortName((char *)lpTemp, "Interleaver", chPortName);
			if (nParamCount == 0)
			{
				return FALSE;
			}
			CParamAttr *pParam = new CParamAttr[nParamCount];
			int nRes = m_FusionTemplt.GetParamsByPortName((char *)lpTemp, "Interleaver", chPortName, pParam, nParamCount);
			if (nRes != 0)
			{
				return FALSE;
			}


			pData->stData[nIndex].nParamCount = nParamCount; //参数个数

			for (long i = 0; i != nParamCount; ++i) //遍历子节点
			{

				pData->stData[nIndex].stParamDef[i].strName = pParam[i].m_Name; //参数名称

				int nConCount = m_FusionTemplt.GetCondSettingCounts(pParam[i].m_CondKey);
				if (nConCount == 0)
					continue;
				CSettingAttr *pConSet = new CSettingAttr[nConCount];
				nRes = m_FusionTemplt.GetCondSettingByKey(pParam[i].m_CondKey, pConSet, nConCount);
				if (nRes != 0)
					continue;
				for (int nCon = 0;nCon < nConCount;nCon++)
				{
					if (strcmp(pConSet[nCon].m_Name, "PASSBAND") == 0)
					{
						pData->stData[nIndex].stParamDef[nCount].dbBandWidth = atof(pConSet[nCon].m_Value);
						pData->stData[nIndex].stParamDef[nCount].strBandWidth = pConSet[nCon].m_Value;
					}
				}
				pData->stData[nIndex].stParamDef[nCount].dbMin = atof(pParam[i].m_Min);
				pData->stData[nIndex].stParamDef[nCount].dbMax = atof(pParam[i].m_Max);
				nCount++;
			}
			
		}
		
		bSuccessful = TRUE;
	}
	catch (char *pstrMsg)
	{
		
		bSuccessful = FALSE;

	}
	catch (...)
	{
		
		bSuccessful = FALSE;
	}

	return bSuccessful;
}

BOOL CMainFrame::LoadFusionTemplt()
{
	bool m_bshow = 0;
	CString strFileName;
	TCHAR tszCurrentFolder[MAX_PATH];
	GetCurrentDirectory(MAX_PATH, tszCurrentFolder);
	char *pcharOutString = NULL;
	char pchrTemplate[1024] = { 0 };
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	strFileName.Format("%s\\Temple\\%s.xml", tszCurrentFolder, pMainWnd->m_strProductSN);
	char chTempPath[MAX_PATH] = { 0 };
	sprintf_s(chTempPath, "%s\\Temple", tszCurrentFolder);
	g_basicobj.CreateFullPath(chTempPath);

	bool bTempFlag = pMainWnd->m_TasFun.getProdTestTemplate(pMainWnd->m_strProductSN, m_FusionProcess, strFileName,
		m_bshow, pchrTemplate, 1024, &pcharOutString);
	if (!bTempFlag)
	{
		CString strMsg = "";
		strMsg.Format("LoadFusionTemplt error:%s", pcharOutString);
		AfxMessageBox(strMsg);
		return FALSE;
	}
	m_FusionTemplt.LoadTemplate(strFileName.GetBuffer(0));
	return TRUE;
}

void CMainFrame::ConvertGBKToUtf8(CString &strGBK)
{
	int len = MultiByteToWideChar(CP_ACP, 0, (LPCTSTR)strGBK, -1, NULL, 0);
	wchar_t * wszUtf8 = new wchar_t[len];
	memset(wszUtf8, 0, len);
	MultiByteToWideChar(CP_ACP, 0, (LPCTSTR)strGBK, -1, wszUtf8, len);
	len = WideCharToMultiByte(CP_UTF8, 0, wszUtf8, -1, NULL, 0, NULL, NULL);
	char *szUtf8 = new char[len + 1];
	memset(szUtf8, 0, len + 1);
	WideCharToMultiByte(CP_UTF8, 0, wszUtf8, -1, szUtf8, len, NULL, NULL);
	strGBK = szUtf8;
	delete[] szUtf8;
	delete[] wszUtf8;
}

void CMainFrame::ConvertUtf8ToGBK(CString &strGBK)
{
	int len = MultiByteToWideChar(CP_UTF8, 0, (LPCTSTR)strGBK, -1, NULL, 0);
	wchar_t * wszUtf8 = new wchar_t[len];
	memset(wszUtf8, 0, len);
	MultiByteToWideChar(CP_UTF8, 0, (LPCTSTR)strGBK, -1, wszUtf8, len);
	len = WideCharToMultiByte(CP_ACP, 0, wszUtf8, -1, NULL, 0, NULL, NULL);
	char *szUtf8 = new char[len + 1];
	memset(szUtf8, 0, len + 1);
	WideCharToMultiByte(CP_ACP, 0, wszUtf8, -1, szUtf8, len, NULL, NULL);
	strGBK = szUtf8;
	delete[] szUtf8;
	delete[] wszUtf8;
}


BOOL CMainFrame::SWMsgCheckShow()
{
	CString strTemp;
	CString strTitle;
	CString strProgInfo;
	BOOL    m_bDebug = TRUE;
	CString strErrMsg;
	DWORD   dwBuf[256];
	int     nNodeCount;
	CString strSWName = "SW2227_ITL_CDFTS_V1.0.2.0       2024-05-07";
	CString strPath = "        工程路径:NA/NA/NA/NA/NA";
	//第一步获取MIMS传过来信息
	TCHAR tszCurrentFolder[MAX_PATH];
	GetCurrentDirectory(MAX_PATH, tszCurrentFolder);
	strProgInfo.Format("%s\\Temple\\ProgInfo.xml", tszCurrentFolder);
	char chTempPath[MAX_PATH] = { 0 };
	sprintf_s(chTempPath, MAX_PATH, "%s\\Temple", tszCurrentFolder);

	g_basicobj.CreateFullPath(chTempPath);
	CString m_MIMSMsg = AfxGetApp()->m_lpCmdLine;
	m_MIMSMsg.MakeUpper();
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	//rjf test
	//m_MIMSMsg = "<MIMS>\r\n<AppInfo Type = \"ProgInfo\">\r\n<User>24351</User>\r\n<PN>1831760177</PN>\r\n<SN>PLT00000040</SN>\r\n<Process>Interleaver-ITL-终测CD</Process>\r\n<LoginMode>RDModule</LoginMode>\r\n<SoftwareID>SW2227</SoftwareID>\r\n<MesMode>MESOnline</MesMode>\r\n<CheckUser></CheckUser>\r\n<CheckPwd></CheckPwd>\r\n</AppInfo>\r\n</MIMS>\r\n";
	//m_MIMSMsg.MakeUpper();

	ConvertGBKToUtf8(m_MIMSMsg);
	if (m_MIMSMsg.GetLength() <= 0)
	{
		::MessageBox(NULL, "程序缺失启动必须参数，请确认是否正常UUI启动", "提示", MB_OK);
		//return FALSE;
	}
	CFile TemFile;
	while (!TemFile.Open(strProgInfo, CFile::modeWrite | CFile::modeCreate))
	{
		return false;
	}
	TemFile.Write(m_MIMSMsg, m_MIMSMsg.GetLength());
	TemFile.Close();
	//解析对应的MIMS信息
	CoInitialize(NULL);
	MSXML2::IXMLDOMDocumentPtr m_pDoc;
	HRESULT hr = m_pDoc.CreateInstance(__uuidof(MSXML2::DOMDocument));
	if (!SUCCEEDED(hr))
	{
		return FALSE;
	}
	_variant_t var = (LPCTSTR)strProgInfo;  //强制类型转换

	if (VARIANT_FALSE == m_pDoc->load(strProgInfo.AllocSysString()))
	{
		return FALSE;
	}
	MSXML2::IXMLDOMNodePtr PtrNode = NULL;

	PtrNode = m_pDoc->selectSingleNode("//USER");
	if (PtrNode != NULL)
	{
		m_UserMsg = (const char*)PtrNode->text;
	}
	PtrNode = m_pDoc->selectSingleNode("//PN");
	if (PtrNode != NULL)
	{
		m_PNInfo = (const char*)PtrNode->text;
	}
	PtrNode = m_pDoc->selectSingleNode("//SN");
	if (PtrNode != NULL)
	{
		m_SNInfo = (const char*)PtrNode->text;
	}
	PtrNode = m_pDoc->selectSingleNode("//PROCESS");
	if (PtrNode != NULL)
	{
		m_FusionProcess = (const char*)PtrNode->text;
	}
	PtrNode = m_pDoc->selectSingleNode("//SOFTWAREID");
	if (PtrNode != NULL)
	{
		m_SoftID = (const char*)PtrNode->text;

	}
	if (m_SoftID.Find("2227") == -1)
	{
		::MessageBox(NULL, "软件调用不正确，请联系对应工程师", "提示", MB_OK);
		m_bDebug = FALSE;

	}
	PtrNode = m_pDoc->selectSingleNode("//LOGINMODE");
	if (PtrNode != NULL)
	{
		m_LoginMode = (const char*)PtrNode->text;
	}

	PtrNode = m_pDoc->selectSingleNode("//CHECKUSER");
	if (PtrNode != NULL)
	{
		m_SecondCalMsg = (const char*)PtrNode->text;
	}

	PtrNode = m_pDoc->selectSingleNode("//CHECKPWD");
	if (PtrNode != NULL)
	{
		m_SecondCalPSW = (const char*)PtrNode->text;
	}

	if (m_LoginMode == "RDMODE")
	{
		//::MessageBox(NULL, "研发模式,请注意", "提示", MB_OK);
	}

	PtrNode = m_pDoc->selectSingleNode("//MESMODE");
	if (PtrNode != NULL)
	{
		m_MESMode = (const char*)PtrNode->text;
	}
	if (m_SecondCalPSW != "")
	{
		
		try
		{
			char *pErrMsg = NULL;
			if (m_TasFun.setSystemToSpecialMode == NULL)
			{
				MessageBox("setSystemToSpecialMode 为空 ");
			}
			char chUser[256] = { 0 };
			char chPsw[256] = { 0 };
			sprintf_s(chUser, 256, "%s", m_SecondCalMsg);
			sprintf_s(chPsw, 256, "%s", m_SecondCalPSW);			
			
			if (!m_TasFun.setSystemToSpecialMode(chUser, chPsw, "MESLESS", &pErrMsg))
			{
				MessageBox("setSystemToSpecialMode 失败", "ERROR", MB_ICONERROR);
				return FALSE;
			}
		}
		catch (...)
		{
			MessageBox("setSystemToSpecialMode 奔溃");
		}
		
	}

	/*if (m_MESMode != "MESOnline")
	{
	::MessageBox(NULL, "切换到离线模式,请注意", "提示", MB_OK);
	//OnBnClickedButtonIn();
	m_bDebug = FALSE;
	}*/
	m_strProductSN = m_SNInfo;
	//CheckProductInfo();
}
/////////////////////////////////////////////////////////////////
//函数说明：
//    发送XML模板数据到无纸化系统
//Add by wanxin
//Time:20140414
////////////////////////////////////////////////////////////////
BOOL CMainFrame::SetFileByMSMQ(CString strFile)
{
    CStdioFile file(strFile, CFile::modeRead|CFile::typeText);
	CString strRead, strSend;
	strSend.Empty();
	do
	{
		file.ReadString(strRead);
		DWORD	dwCodeLen = WideCharToMultiByte(CP_UTF8, NULL, strRead.AllocSysString(), -1, NULL, NULL, 0, FALSE);
		TCHAR	*ptStr = new TCHAR[dwCodeLen];
		WideCharToMultiByte(CP_UTF8, NULL, strRead.AllocSysString(), -1, ptStr, dwCodeLen, NULL, FALSE);
		strSend += ptStr;
		delete [] ptStr;
	} while(!strRead.IsEmpty());
	
	if (!UploadXMLMessage((LPSTR)(LPCTSTR)strSend, (LPSTR)(LPCTSTR)strRead))
	{
		m_strErrorMsg = "发送数据失败，请确认网络和服务器工作是否正常";
		return FALSE;
	}
	else
		return TRUE;
}
LRESULT CMainFrame::OnProgress(WPARAM wp, LPARAM lp)
{
	m_wndStatusBar.OnProgress(wp); // pass to prog/status bar
	return 0;
}


void CMainFrame::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	if (nIDEvent ==1)
	{
		
	}
	
	CFrameWnd::OnTimer(nIDEvent);
}
