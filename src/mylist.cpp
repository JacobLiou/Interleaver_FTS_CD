#include "StdAfx.h"
#include "MyList.h"

CMyEdit::CMyEdit(void)
{
	m_TextBkColor=RGB(255,255,0);
	m_TextColor = RGB(255,0, 2555);
	m_brush.CreateSolidBrush(m_TextBkColor);
}

CMyEdit::~CMyEdit(void)
{
	
}

BEGIN_MESSAGE_MAP(CMyEdit, CEdit)
ON_WM_KILLFOCUS()
ON_WM_SETFOCUS()
ON_WM_CTLCOLOR()
ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()

void CMyEdit::OnKillFocus(CWnd* pNewWnd)
{
	CEdit::OnKillFocus(pNewWnd);

	GetWindowText(m_strText);
	((CMyList*)m_pPar)->SetItemText(m_nItem, m_nSubItem, m_strText);
	this->ShowWindow(SW_HIDE);
}

void CMyEdit::OnSetFocus(CWnd* pOldWnd)
{
	CEdit::OnSetFocus(pOldWnd);
	SetWindowText(m_strText);
}

void CMyEdit::SetParent(CWnd* pWnd)
{
	m_pPar = pWnd;
}

HBRUSH CMyEdit::CtlColor(CDC* pDC, UINT /*nCtlColor*/)
{
	HBRUSH   hbr; 
	pDC->SetTextColor(m_TextColor);
	pDC->SetBkColor(m_TextBkColor);
	hbr   =   (HBRUSH)m_brush;

	return hbr;
}

CMyList::CMyList(void)
{
	m_nItemIndex =0;
	m_nSubIndex =0;
	m_crWindowText = COLOR_BLACK;
	m_crBkText = COLOR_WHITE;

}

CMyList::~CMyList(void)
{

}

void CMyList::PreSubclassWindow()
{
	ASSERT( GetStyle() & LVS_REPORT );
	m_Edit.Create(WS_CHILD|WS_CLIPSIBLINGS|WS_EX_TOOLWINDOW|WS_BORDER,
					CRect(0,40,10,50), this,ID_EDIT);

	m_Edit.SetParent(this);

	CListCtrl::PreSubclassWindow();
}

BEGIN_MESSAGE_MAP(CMyList, CListCtrl)
//{{AFX_MSG_MAP(CSortListCtrl)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_MEASUREITEM()
	ON_WM_MEASUREITEM_REFLECT()
	ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, OnCustomDraw)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CMyList::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CListCtrl::OnLButtonDblClk(nFlags, point);
//	m_nItemIndex =0;
//	m_nSubIndex =0;
	m_crWindowText = COLOR_BLACK;
	m_crBkText = COLOR_WHITE;

	LVHITTESTINFO lvhti;

	lvhti.pt = point;
	lvhti.flags=LVHT_ONITEMLABEL;
	this->SubItemHitTest(&lvhti);
	int nItem = lvhti.iItem;
	int nSubItem = lvhti.iSubItem;

	if (lvhti.flags & LVHT_ONITEMLABEL)
	{
		CRect rectCell;
		this->GetSubItemRect(nItem, nSubItem, LVIR_LABEL,rectCell);
		m_Edit.m_nItem = nItem;
		m_Edit.m_nSubItem = nSubItem;
		m_Edit.m_strText = this->GetItemText(nItem, nSubItem);
		m_Edit.MoveWindow(&rectCell, TRUE);
		m_Edit.SetFocus();
		m_Edit.SetSel(0, -1); 
		m_Edit.ShowWindow(SW_SHOW);
	}
}

void CMyList::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	if( m_nItemHeight > 0 )
		lpMeasureItemStruct->itemHeight = m_nItemHeight;
}

void CMyList::SetItemHeight(UINT nHeight)
{
	m_nItemHeight = nHeight;
	CRect rcWin;
	GetWindowRect(&rcWin);
	WINDOWPOS wp;
	wp.hwnd = m_hWnd;
	wp.cx = rcWin.Width();
	wp.cy = rcWin.Height();
	wp.flags = SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOOWNERZORDER | SWP_NOZORDER;
	SendMessage(WM_WINDOWPOSCHANGED, 0, (LPARAM)&wp);
}

void CMyList::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	int    nItem = lpDrawItemStruct->itemID;
	CDC*   pDC   = CDC::FromHandle(lpDrawItemStruct->hDC);
	
	CRect   rcBound, rcLabel, rcIcon;
	//获得列表项图标,标签,及项的区域
	GetItemRect ( nItem, rcIcon, LVIR_ICON );
	GetItemRect ( nItem, rcLabel, LVIR_LABEL );
	GetItemRect ( nItem, rcBound, LVIR_BOUNDS );
	
}


void CMyList::OnCustomDraw(NMHDR* pNMHDR, LRESULT* pResult)
{
	NMLVCUSTOMDRAW* pLVCD = reinterpret_cast<NMLVCUSTOMDRAW*>( pNMHDR );
    // Take the default processing unless we set this to something else below.
    *pResult = CDRF_DODEFAULT;
    // First thing - check the draw stage. If it's the control's prepaint
    // stage, then tell Windows we want messages for every item.
	if ( CDDS_PREPAINT == pLVCD->nmcd.dwDrawStage )
	{
        *pResult = CDRF_NOTIFYITEMDRAW;
	}
    else if ( CDDS_ITEMPREPAINT == pLVCD->nmcd.dwDrawStage )
	{
        // This is the notification message for an item.  We'll request
        // notifications before each subitem's prepaint stage.
		
        *pResult = CDRF_NOTIFYSUBITEMDRAW;
	}
    else if ( (CDDS_ITEMPREPAINT | CDDS_SUBITEM) == pLVCD->nmcd.dwDrawStage )
	{		
		COLORREF clrNewTextColor, clrNewBkColor;
		int  nItem   =   static_cast<int>( pLVCD->nmcd.dwItemSpec);   
		//CString strTemp = GetItemText(m_nItemIndex,m_nSubIndex);
		//CString strTemp = GetItemText(m_nItemIndex,pLVCD->iSubItem);

		if(m_nItemIndex == nItem && pLVCD->iSubItem == m_nSubIndex)  //m_strName为从editbox中得到的字符串
		{
			clrNewTextColor = m_crWindowText;  //Set the text to red
			clrNewBkColor = m_crBkText;  //Set the bkgrnd color to blue
		}
		else
		{
			
			clrNewTextColor = COLOR_BLACK;  //Leave the text black
			clrNewBkColor = COLOR_WHITE; //leave the bkgrnd color white
		}
		pLVCD->clrText = clrNewTextColor;
		pLVCD->clrTextBk = clrNewBkColor;
		
        // Tell Windows to paint the control itself.
        *pResult = CDRF_DODEFAULT;	
	}
}

void CMyList::SetItemBkColor(int nItem,int nSubItem,COLORREF crText,COLORREF crBk)
{
    m_nItemIndex = nItem;
    m_nSubIndex = nSubItem;
	m_strItem = GetItemText(m_nItemIndex,m_nSubIndex);
	m_crWindowText = crText;
	m_crBkText = crBk;	
}