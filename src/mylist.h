#pragma once
#include "afxcmn.h"
#include "afxwin.h"
#include "..\\include\\userdefined.h"

#define ID_EDIT 1001


struct ItemData
{
public:
	ItemData() : arrpsz( NULL ), dwData( NULL ),crText ( NULL ),crBak (NULL) {}

	LPTSTR* arrpsz;
	DWORD dwData;
	//color
	COLORREF * crText;
	COLORREF * crBak;
	

private:
	// ban copying.
	ItemData( const ItemData& );
	ItemData& operator=( const ItemData& );
};

class CMyEdit: public CEdit
{
public:
	CMyEdit(void);
	~CMyEdit(void);

public:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnSysColorChange();

public:
	void SetParent(CWnd* pWnd);
	CString m_strText;
	int m_nItem;
	int m_nSubItem;
	CBrush   m_brush; 
	COLORREF m_TextBkColor; 
	COLORREF m_TextColor;

	CWnd* m_pPar;
public:
 afx_msg HBRUSH CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/);
};


class CMyList : public CListCtrl
{
public:
	CMyList(void);
	~CMyList(void);
	CMyEdit m_Edit;
	int m_nItemHeight;
	void SetItemHeight(UINT nHeight);
	void SetItemBkColor(int nItem,int nSubItem,COLORREF crText=COLOR_BLACK,COLORREF crBk=COLOR_WHITE);
public:
	//{{AFX_MSG(CSortListCtrl)
	virtual void PreSubclassWindow();
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnCustomDraw(NMHDR* pNMHDR, LRESULT* pResult);	
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int m_nItemIndex;
	int m_nSubIndex;
	CString m_strItem;
	COLORREF m_crWindowText,m_crBkText;
};


