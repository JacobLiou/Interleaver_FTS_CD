// Login.cpp : implementation file
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "Login.h"
#include "DataManage.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CDataManage dataManage;
/////////////////////////////////////////////////////////////////////////////
// CLogin dialog
extern stLogInfo g_LogInfo;

#define AW_HOR_NEGATIVE 0x00000002
/*extern int AW_HOR_POSITIVE = 0x00000001;
extern int AW_VER_POSITIVE = 0x00000004;
extern int AW_VER_NEGATIVE = 0x00000008;
extern int	AW_CENTER = 0x00000010;
extern int   AW_HIDE = 0x00010000;
extern int   AW_ACTIVATE = 0x00020000;
extern int  AW_SLIDE = 0x00040000;
extern int  AW_BLEND = 0x00080000;*/

CLogin::CLogin(CWnd* pParent /*=NULL*/)
	: CDialog(CLogin::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLogin)
	m_username ="";
	m_icon = AfxGetApp()->LoadIcon(IDI_ICON1);
	//}}AFX_DATA_INIT
}


void CLogin::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLogin)
	DDX_Control(pDX, IDC_LIST1, m_list);
	DDX_Control(pDX, IDC_CANCEL, m_cancel);
	DDX_Control(pDX, IDC_CONFIRM, m_m_confirm);
	DDX_Control(pDX, IDC_EDIT_PASSWORD, m_password);
	DDX_Control(pDX, IDC_EDIT_USER, m_user);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLogin, CDialog)
	//{{AFX_MSG_MAP(CLogin)
	ON_BN_CLICKED(IDC_CONFIRM, OnConfirm)
	ON_WM_CANCELMODE()
	ON_NOTIFY(NM_DBLCLK, IDC_LIST1, OnDblclkList1)
	ON_BN_CLICKED(IDC_CANCEL, OnCancel)
	ON_WM_CREATE()
	ON_WM_CAPTURECHANGED()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLogin message handlers

void CLogin::OnOK() 
{
	// TODO: Add extra validation here
	
//	CDialog::OnOK();
}

void CLogin::OnCancel() 
{
	// TODO: Add your control notification handler code here
	AnimateWindow(m_hWnd,1500,AW_SLIDE|AW_HIDE|AW_BLEND);
	::FreeLibrary(h_prohandle);		
	EndDialog(1);	
	
}

void CLogin::OnConfirm() 
{
	// TODO: Add your control notification handler code here
	CString c_password;
	CString strMsg;
UpdateWindow();
	m_password.GetWindowText(c_password);
	m_user.GetWindowText(m_username);
	if (m_username.IsEmpty()||c_password.IsEmpty())
	{
		MessageBox("用户名或密码不能为空","提示",MB_OK|MB_ICONERROR);
		return;
	}
 // 

/*	_variant_t vFieldValue;//记录集字段变量
	CString sql;
	
	try
	{	
		
		sql.Format("select * from LoginInfo where Staff_Number =%ld and Password = \"%s\"",atol(m_username),c_password);
		dataManage.p_Com->ActiveConnection = dataManage.p_Con.GetInterfacePtr();
		dataManage.p_Com->CommandType = adCmdText;
		dataManage.p_Com->CommandText =(_bstr_t) sql;
		//执行SQL语句
		dataManage.p_Record = dataManage.p_Com->Execute(0,NULL,adCmdText);
		if (dataManage.p_Record->BOF && dataManage.p_Record->ADOEOF)
		{
			MessageBox("用户名或密码不正确");
			return;
		}
		else
		{
			//员工号
			g_LogInfo.nStaffNumber = atoi(m_username);
			//密码
			g_LogInfo.strPassword = c_password;
			//员工名字
            vFieldValue = dataManage.p_Record->GetCollect("Staff_Name");
            g_LogInfo.strName = (LPSTR)_bstr_t(vFieldValue);
			//员工角色
			vFieldValue = dataManage.p_Record->GetCollect("Role");
            g_LogInfo.strRole = (LPSTR)_bstr_t(vFieldValue);
			if (!ReadAuthorByStaffNumber())
			{
				return;
			}
			if (g_LogInfo.author.nLoginEnable == 1)
			{
				AnimateWindow(m_hWnd,2500,AW_SLIDE|AW_HIDE|AW_BLEND);
				::FreeLibrary(h_prohandle);	
				EndDialog(0);
			}
			else
			{
				MessageBox("用户名无登录权限，请与管理员联系");
				return;
			}
		}
	}
	catch(_com_error &e)
	{
		MessageBox(e.Description());
	}*/
		//员工号

	g_LogInfo.nStaffNumber = atoi(m_username);
	//密码
	g_LogInfo.strPassword = c_password;
	AnimateWindow(m_hWnd,2500,AW_SLIDE|AW_HIDE|AW_BLEND);
	::FreeLibrary(h_prohandle);	
	EndDialog(0);
}

BOOL CLogin::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	//创建用户列表图表
	m_imagelist.Create(32,32,ILC_COLOR24|ILC_MASK,0,0);	
	m_imagelist.Add(AfxGetApp()->LoadIcon(IDI_ICON2));
	m_imagelist.Add(AfxGetApp()->LoadIcon(IDI_ICON3));
	m_imagelist.Add(AfxGetApp()->LoadIcon(IDI_ICON3));
	m_imagelist.Add(AfxGetApp()->LoadIcon(IDI_ICON4));
	m_list.SetImageList(&m_imagelist,LVSIL_NORMAL);

	//Load 所有用户
//	LoadOperators();

	//窗口居中显示
    CenterWindow();
	//窗口谈出效果
	h_prohandle =  ::LoadLibrary("user32"); 
	SetIcon(m_icon,TRUE);
	AnimateWindow = (CFun*)::GetProcAddress(h_prohandle,"AnimateWindow");
 	AnimateWindow(m_hWnd,1500,AW_CENTER);
    
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLogin::OnCancelMode() 
{
	CDialog::OnCancelMode();
	
	// TODO: Add your message handler code here
	
}

void CLogin::OnDblclkList1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	CString strTemp;
	int i= m_list.GetSelectionMark();
	if (i != -1)
	{
		strTemp =  m_list.GetItemText(i,0);
	}
	else
		strTemp = "";
	int nPos = strTemp.Find("-");
    strTemp.Delete(nPos,strTemp.GetLength() - nPos );
    m_username = strTemp;
	m_user.SetWindowText(m_username);
	m_password.SetFocus();
	*pResult = 0;
}

BOOL CLogin::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if (pMsg->message==	WM_KEYDOWN)
		if (pMsg->wParam == 13)
			if (pMsg->hwnd == m_password.m_hWnd)
				pMsg->wParam = 9;
	return CDialog::PreTranslateMessage(pMsg);
}

int CLogin::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// TODO: Add your specialized creation code here
	
	return 0;
}

void CLogin::OnCaptureChanged(CWnd *pWnd) 
{
	// TODO: Add your message handler code here

	CDialog::OnCaptureChanged(pWnd);
}

BOOL CLogin::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	//对话框居中显示
	CRect dlgRect; 
	GetWindowRect(dlgRect); 
	CRect desktopRect; 
    GetDesktopWindow()->GetWindowRect(desktopRect); 
    MoveWindow(
		(desktopRect.Width() - dlgRect.Width()) / 2, 
		(desktopRect.Height() - dlgRect.Height()) / 2,
		0,
		0);
	return CDialog::PreCreateWindow(cs);
}

void CLogin::CalcWindowRect(LPRECT lpClientRect, UINT nAdjustType) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	CDialog::CalcWindowRect(lpClientRect, nAdjustType);
}
//////////////////////////////////////////////
//函数说明：
//    从数据库中读取当前的操作用户
//Add by wanxin
///////////////////////////////////////////////
void CLogin::LoadOperators()
{
	_RecordsetPtr m_pRecord;
	CString sql = "select * from LoginInfo";
	CString strStaffNumber,strRole;
	CString strMsg;
	int imageindex = 0;
	int imagecount = m_imagelist.GetImageCount();
	m_pRecord = dataManage.p_Con->Execute((_bstr_t)sql,NULL,adCmdText);
	while (! m_pRecord->ADOEOF)
	{
		strStaffNumber = (TCHAR*)(_bstr_t)m_pRecord->GetCollect("Staff_Number");
		strRole =(TCHAR*)(_bstr_t)m_pRecord->GetCollect("Role");
        strMsg.Format("%s-%s",strStaffNumber,strRole);

		m_list.InsertItem(100,strMsg,imageindex);
		if (imageindex<imagecount-1)
			imageindex+=1;
		m_pRecord->MoveNext();
	}
}
//////////////////////////////////////////////////
//函数说明：
//    通过员工号码从数据库中读取相应的权限
//Add by wanxin
//////////////////////////////////////////////////
BOOL CLogin::ReadAuthorByStaffNumber()
{
	CString strTemp;
	_variant_t vFieldValue;//记录集字段变量
	CString sql;	
	try
	{		
		sql.Format("select * from AuthorInfo where Staff_Number =%ld",(long)g_LogInfo.nStaffNumber);
		dataManage.p_Com->ActiveConnection = dataManage.p_Con.GetInterfacePtr();
		dataManage.p_Com->CommandType = adCmdText;
		dataManage.p_Com->CommandText =(_bstr_t) sql;
		
		//执行SQL语句
		dataManage.p_Record = dataManage.p_Com->Execute(0,NULL,adCmdText);
		if (dataManage.p_Record->BOF && dataManage.p_Record->ADOEOF)
		{
			MessageBox("读取用户权限错误");
			return FALSE;
		}
		else
		{			
			//登录权限
            vFieldValue = dataManage.p_Record->GetCollect("Login_Enable");
			strTemp = (LPSTR)_bstr_t(vFieldValue);
            g_LogInfo.author.nLoginEnable = atoi(strTemp);
			//测试权限
			vFieldValue = dataManage.p_Record->GetCollect("Test_Enable");
			strTemp = (LPSTR)_bstr_t(vFieldValue);
			g_LogInfo.author.nTestEnable = atoi(strTemp);
			//可配置权限
			vFieldValue = dataManage.p_Record->GetCollect("Config_Enalbe");
			strTemp = (LPSTR)_bstr_t(vFieldValue);
			g_LogInfo.author.nConfigEnable = atoi(strTemp);
			//用户管理权限
			vFieldValue = dataManage.p_Record->GetCollect("User_Enalbe");
			strTemp = (LPSTR)_bstr_t(vFieldValue);
			g_LogInfo.author.nUserEnable = atoi(strTemp);
			//数据库打开权限
			vFieldValue = dataManage.p_Record->GetCollect("Databse_Enalbe");
			strTemp = (LPSTR)_bstr_t(vFieldValue);
			g_LogInfo.author.nDatabseEnable = atoi(strTemp);    
		}
		
	}
	catch(_com_error &e)
	{
		MessageBox(e.Description());
		return FALSE;
	}
	return TRUE;
}


