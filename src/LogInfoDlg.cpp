// LogInfoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "LogInfoDlg.h"
#include "ColorListBox.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define WM_SHOWTASK (WM_USER+10)

/////////////////////////////////////////////////////////////////////////////
// CLogInfoDlg dialog


CLogInfoDlg::CLogInfoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLogInfoDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLogInfoDlg)
	//}}AFX_DATA_INIT
}


void CLogInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLogInfoDlg)
	DDX_Control(pDX, IDC_LIST, m_ctrlList);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLogInfoDlg, CDialog)
	//{{AFX_MSG_MAP(CLogInfoDlg)
	ON_MESSAGE(WM_SHOWTASK,onShowTask)
	ON_WM_SIZE()
	ON_WM_CANCELMODE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLogInfoDlg message handlers

void CLogInfoDlg::OnOK() 
{
	// TODO: Add extra validation here
	
//	CDialog::OnOK();
}
void CLogInfoDlg::OnCancel() 
{
	// TODO: Add extra validation here
	//DestroyWindow();
	CDialog::OnCancel();
}

void CLogInfoDlg::PostNcDestroy() 
{
	// TODO: Add your specialized code here and/or call the base class
	CDialog::PostNcDestroy();
}
///////////////////////////////////////////////////////////
//函数说明：
//    显示Log日志信息
//Add by wanxin
////////////////////////////////////////////////////////////
void CLogInfoDlg::LogInfo(LPCSTR lpstrInfo,DWORD dwRGB)
{
	int     dx=0;
	CDC*    pDC;
	DWORD	dwLineIndex;
	FILE*	pLogFile = NULL;
	CString strList;
	CSize   sz;
	CColorListBox  *pList;
	CTime time;

	time = CTime::GetCurrentTime();
	pList = (CColorListBox*)GetDlgItem(IDC_LIST);

	pDC			= pList->GetDC();
	dwLineIndex = pList->GetCount();
	
	if (dwLineIndex > 15)
	{
		pList->SetTopIndex(dwLineIndex - 15);
	}
	CString pInfor;
	pInfor.Format("%d-%d-%d %2d:%2d:%2d : ",time.GetYear(),time.GetMonth(),time.GetDay(),time.GetHour(),time.GetMinute(),time.GetSecond());
	pInfor = pInfor + lpstrInfo;
	pList->AddString(pInfor, dwRGB);
	
	for (DWORD i = 0; i < dwLineIndex + 1; i++)
	{
		pList->GetText(i, strList);
		sz = pDC->GetTextExtent(strList);
		
		if (sz.cx > dx)
			dx = sz.cx;
	}
	pList->ReleaseDC(pDC);
	
	pList->SetHorizontalExtent(dx + 10);
}


BOOL CLogInfoDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
LRESULT  CLogInfoDlg::onShowTask(WPARAM   wParam,LPARAM   lParam) 
//wParam接收的是图标的ID，而lParam接收的是鼠标的行为 
{ 
	if(wParam!=IDR_MAINFRAME) 
		return   1; 
	switch(lParam) 
	{ 
	case WM_RBUTTONUP://右键起来时弹出快捷菜单，这里只有一个“关闭” 
		{ 
			LPPOINT   lpoint=new   tagPOINT; 
			::GetCursorPos(lpoint);//得到鼠标位置 
			CMenu   menu; 
			menu.CreatePopupMenu();//声明一个弹出式菜单 
			//增加菜单项“关闭”，点击则发送消息WM_DESTROY给主窗口（已 
			//隐藏），将程序结束。 
			menu.AppendMenu(MF_STRING,WM_DESTROY, "关闭 ");   
			//确定弹出式菜单的位置 
			menu.TrackPopupMenu(TPM_LEFTALIGN,lpoint->x,lpoint->y,this); 
			//资源回收 
			HMENU   hmenu=menu.Detach(); 
			menu.DestroyMenu(); 
			delete   lpoint; 
		} 
		break; 
	case WM_LBUTTONDBLCLK://双击左键的处理 
		{ 
			this->ShowWindow(SW_SHOW);
		} 
		break; 
	} 
	return   0; 
} 

void CLogInfoDlg::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);	
	// TODO: Add your message handler code here
	if(nType == SIZE_MINIMIZED)		
    {			
        OnTray();		
    }
}

void CLogInfoDlg::OnCancelMode() 
{
	CDialog::OnCancelMode();
	
	// TODO: Add your message handler code here
	
}
////////////////////////////////////////////////////
//函数说明：
//    Log日志托盘程序
//Add by wanxin
/////////////////////////////////////////////////////
void CLogInfoDlg::OnTray() 
{
	// TODO: Add extra validation here
	NOTIFYICONDATA   nid; 
	nid.cbSize=(DWORD)sizeof(NOTIFYICONDATA); 
	nid.hWnd=this-> m_hWnd; 
	nid.uID=IDR_MAINFRAME; 
	nid.uFlags=NIF_ICON|NIF_MESSAGE|NIF_TIP   ; 
	nid.uCallbackMessage=WM_SHOWTASK;//自定义的消息名称 
	nid.hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_ICON12)); 
	strcpy(nid.szTip, "日志窗口");
	Shell_NotifyIcon(NIM_ADD,&nid);//在托盘区添加图标 
	ShowWindow(SW_HIDE);//隐藏主窗口 
}
