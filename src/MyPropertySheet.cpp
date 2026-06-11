// MyPropertySheet.cpp : implementation file
//

#include "stdafx.h"
#include "MyPropertySheet.h"
#include "resource.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMyPropertySheet

IMPLEMENT_DYNAMIC(CMyPropertySheet, CPropertySheet)

CMyPropertySheet::CMyPropertySheet(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
}

CMyPropertySheet::CMyPropertySheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
}

CMyPropertySheet::~CMyPropertySheet()
{
	
}
CMyPropertySheet::CMyPropertySheet()
{

}

BEGIN_MESSAGE_MAP(CMyPropertySheet, CPropertySheet)
	//{{AFX_MSG_MAP(CMyPropertySheet)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMyPropertySheet message handlers

BOOL CMyPropertySheet::OnInitDialog() 
{
	CPropertySheet::OnInitDialog();
	
	// TODO: Add extra initialization here
	CRect rectWnd;

	GetWindowRect(rectWnd);
	ScreenToClient(rectWnd);
	SetWindowPos(NULL, 0, 0,rectWnd.Width(),rectWnd.Height(),
		SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);

	GetTabControl()->GetWindowRect(rectWnd);
	GetTabControl()->SetWindowPos(NULL, 0, 0,rectWnd.Width(),rectWnd.Height(),
		SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CMyPropertySheet::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if (WM_KEYDOWN == pMsg->message)
    {
        if (VK_RETURN == pMsg->wParam)
            return TRUE;
    }	
	return CPropertySheet::PreTranslateMessage(pMsg);
}

void CMyPropertySheet::OnSize(UINT nType, int cx, int cy) 
{	
	// TODO: Add your message handler code here
	CPropertySheet::OnSize(nType,cx,cy);
	if (IsWindowVisible())
	{
		SetWindowPos(this, 0, 0,cx,cy,SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
		GetActivePage()->SetWindowPos(this,0,0,cx,cy,SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	}	
}

BOOL CMyPropertySheet::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	NMHDR* pnmh = (LPNMHDR) lParam;
	
	// the sheet resizes the page whenever it is activated
	// so we need to resize it to what we want
	if (TCN_SELCHANGE == pnmh->code)
	{	
	    int n = GetActiveIndex();
		SetActivePage(n);
		CPropertyPage* pPage = GetActivePage();
		ASSERT (pPage);
		pPage->PostMessage(WM_SIZE);
	}
	
	return CPropertySheet::OnNotify(wParam, lParam, pResult);
}
BOOL CMyPropertySheet::SetCurrentPage(int n)
{
	SetActivePage(n);
	CPropertyPage* pPage = GetActivePage();
	ASSERT (pPage);
	pPage->PostMessage(WM_SIZE);
	return TRUE;
}
