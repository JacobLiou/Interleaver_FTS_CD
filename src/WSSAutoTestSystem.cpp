// WSSAutoTestSystem.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"

#include "MainFrm.h"
#include "WSSAutoTestSystemDoc.h"
#include "WSSAutoTestSystemView.h"
#include "DataManage.h"
#include "Login.h"
#include "winsock2.h"
#include "BasicClass.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemApp

BEGIN_MESSAGE_MAP(CWSSAutoTestSystemApp, CWinApp)
	//{{AFX_MSG_MAP(CWSSAutoTestSystemApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemApp construction

CWSSAutoTestSystemApp::CWSSAutoTestSystemApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CWSSAutoTestSystemApp object

CWSSAutoTestSystemApp theApp;
CDataManage dataManage;
stLogInfo g_LogInfo;
CString  g_LoginName;
char g_chrcfgpath[256];
char g_chrreportinipath[256];
CBasicClass  g_basicobj;
BOOL g_bprocess = FALSE;
BOOL g_bScanTask =FALSE;
int  g_ScanTaskType=-1;
BOOL g_Stop = FALSE;
BOOL g_Skip =FALSE;
BOOL g_GoNext = FALSE;


#pragma  comment(lib,"WSOCK32.lib")
#pragma  comment(lib,"..\\lib\\WtsApi32.lib")
#pragma  comment(lib,"..\\lib\\dllpro.lib")


/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemApp initialization

BOOL CWSSAutoTestSystemApp::InitInstance()
{
	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	//初始化Com
	AfxOleInit();
	AfxInitRichEdit(); //初始化RichEdit
	// Change the registry key under which our settings are stored.
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization.
	SetRegistryKey(_T("Local AppWizard-Generated Applications"));

	LoadStdProfileSettings();  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	CSingleDocTemplate* pDocTemplate;
	pDocTemplate = new CSingleDocTemplate(
		IDR_MAINFRAME,
		RUNTIME_CLASS(CWSSAutoTestSystemDoc),
		RUNTIME_CLASS(CMainFrame),       // main SDI frame window
		RUNTIME_CLASS(CWSSAutoTestSystemView));
	AddDocTemplate(pDocTemplate);

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	if (!ConnectDataBase())
	{
		return FALSE;
	}
	//谈出登录界面
	/*CLogin* m_pLogin = new CLogin();
	int result = m_pLogin->DoModal();
	delete m_pLogin;*/
     g_LoginName=g_LogInfo.strPassword;
	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;

	// The one and only window has been initialized, so show and update it.
//	if (result==1)
//		PostMessage(AfxGetMainWnd()->m_hWnd,WM_CLOSE,0,0);
//	else
	{
		m_pMainWnd->ShowWindow(SW_SHOWMAXIMIZED);
		m_pMainWnd->UpdateWindow();
	}

	return TRUE;
}


/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
		// No message handlers
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// App command to run the dialog
void CWSSAutoTestSystemApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemApp message handlers


int CWSSAutoTestSystemApp::ExitInstance() 
{
	// TODO: Add your specialized code here and/or call the base class

	return CWinApp::ExitInstance();
}

/*int CWSSAutoTestSystemApp::InitalNet()
{
	WORD wVersionRequested;
	WSADATA wsaData;
	int err;
	wVersionRequested = MAKEWORD(2,0);
	err = WSAStartup(wVersionRequested,&wsaData);
	if(err != 0)
	{
		return err;
	}
	if(LOBYTE(wsaData.wVersion != 2) || HIBYTE(wsaData.wVersion) != 0)
	{
		WSACleanup();
		return WSAVERNOTSUPPORTED;
	}
	return 0;
}*/
/////////////////////////////////////////////////////
//函数说明：
//    连接数据库
//Add by wanxin
/////////////////////////////////////////////////////////
BOOL CWSSAutoTestSystemApp::ConnectDataBase()
{
	//载入数据库
	if (dataManage.InitADO()==false)
	{
		AfxMessageBox("数据库初始化失败!");
		return FALSE;
	}
	
	CString c_currentdir;
	CString c_connectionstr;
	CString strtemp;
//dongm-database
	//获得当前中执行文件文件夹路径
	c_currentdir = g_basicobj.ExtractFilePath();

	ZeroMemory(c_database,sizeof(c_database));
	ZeroMemory(c_user,sizeof(c_user));
	ZeroMemory(c_password,sizeof(c_password));
    //从配置文件中读取数据库名、用户名、密码
	GetPrivateProfileString("Database", "Databasename", "", c_database, sizeof(c_database), c_currentdir+"database/Data.ini");

	GetPrivateProfileString("Database","UserName","",c_user,sizeof(c_user),c_currentdir+"database/Data.ini");

	GetPrivateProfileString("Database","Password","",c_password,sizeof(c_password),c_currentdir+"database/Data.ini");
	
	c_connectionstr.Format("Provider=Microsoft.Jet.OLEDB.4.0;Data Source =%sdatabase/%s;Jet OLEDB:Database Password=%s",c_currentdir,c_database,c_password);
	//	c_connectionstr.Format("driver={SQL Server};SERVER=.;UID = %s;PWD=%s;DATABASE=%s",c_user,c_password,c_database);
	//与数据库建立连接
	
	if (dataManage.ConnectionDatabase(c_connectionstr.GetBuffer(c_connectionstr.GetLength()))==false)
	{
		AfxMessageBox("连接数据库失败.",64,MB_OK|MB_ICONERROR);
		return FALSE;
	}
	return TRUE;
}
