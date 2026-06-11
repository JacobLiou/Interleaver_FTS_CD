// ProgStatusBar.cpp: implementation of the CProgStatusBar class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "ProgStatusBar.h"
#include "AFXPRIV.H"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
IMPLEMENT_DYNAMIC(CProgStatusBar, CStatusBar)
BEGIN_MESSAGE_MAP(CProgStatusBar, CStatusBar)
ON_WM_CREATE()
ON_WM_SIZE()
END_MESSAGE_MAP()


CProgStatusBar::CProgStatusBar()
{
	
}

CProgStatusBar::~CProgStatusBar()
{
	
}
CProgressCtrl& CProgStatusBar::GetProgressCtrl()
{
	return m_wndProgBar;
}
int CProgStatusBar::OnCreate(LPCREATESTRUCT lpcs)
{
	lpcs->style |= WS_CLIPCHILDREN;
	VERIFY(CStatusBar::OnCreate(lpcs)==0);
	VERIFY(m_wndProgBar.Create(WS_CHILD, CRect(), this, 1));
	m_wndProgBar.SetRange(0,100); //设置进程条的范围；
	return 0;
}
void CProgStatusBar::OnSize(UINT nType, int cx, int cy)
{
	
	CStatusBar::OnSize(nType, cx, cy);
	CRect rc;
	GetItemRect(0, &rc);
	m_wndProgBar.MoveWindow(&rc,FALSE);
}

void CProgStatusBar::OnProgress(UINT pct)
{
	CProgressCtrl& pc = m_wndProgBar;
	DWORD dwOldStyle = pc.GetStyle();
	DWORD dwNewStyle = dwOldStyle;
	if (pct>0) //如果pct>0，将显示进度条
		dwNewStyle |= WS_VISIBLE;
	else //否则隐藏进度条；
		dwNewStyle &= ~WS_VISIBLE;
	if (dwNewStyle != dwOldStyle) {
		SetWindowText(NULL); //显示进度条前清空状态条；
		SetWindowLong(pc.m_hWnd, GWL_STYLE, dwNewStyle);
		//设置进度条处于显示状态；
	}
	// 设置进度条的当前位置；
	pc.SetPos(pct);
	if (pct==0)
		// 如果pct等于0，通知主框架窗口显示空闲信息；
		GetParent()->PostMessage(WM_SETMESSAGESTRING, AFX_IDS_IDLEMESSAGE);
}
