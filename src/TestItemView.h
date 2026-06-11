#if !defined(AFX_TESTITEMVIEW_H__6D6731D2_1429_41BF_ACBD_3BA01DF60423__INCLUDED_)
#define AFX_TESTITEMVIEW_H__6D6731D2_1429_41BF_ACBD_3BA01DF60423__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TestItemView.h : header file
//
#include "AFXCVIEW.H"
/////////////////////////////////////////////////////////////////////////////
// CTestItemView view

class CTestItemView : public CListView
{
protected:
	CTestItemView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CTestItemView)

// Attributes
public:
	CListCtrl& GetTestPtr();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTestItemView)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CTestItemView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(CTestItemView)
	afx_msg void OnRclick(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TESTITEMVIEW_H__6D6731D2_1429_41BF_ACBD_3BA01DF60423__INCLUDED_)
