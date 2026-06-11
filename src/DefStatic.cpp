// DefStatic.cpp : implementation file
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "DefStatic.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDefStatic

CDefStatic::CDefStatic()
{
}

CDefStatic::~CDefStatic()
{
}


BEGIN_MESSAGE_MAP(CDefStatic, CStatic)
	//{{AFX_MSG_MAP(CDefStatic)
	ON_WM_CTLCOLOR()
	ON_WM_CTLCOLOR_REFLECT()
    ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDefStatic message handlers

HBRUSH CDefStatic::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CStatic::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	if(nCtlColor == CTLCOLOR_STATIC)
	{
		pDC->SetTextColor(RGB(255, 0, 0));
		pDC->SetBkMode(TRANSPARENT);
	}
		// TODO: Return a different brush if the default is not desired
	return hbr;//(HBRUSH)GetStockObject(HOLLOW_BRUSH); 
}
HBRUSH CDefStatic::CtlColor(CDC* pDC, UINT nCtlColor) 
{
    pDC->SetBkMode(TRANSPARENT);                    //设备背景透明模式
    return (HBRUSH)GetStockObject(NULL_BRUSH);
}
