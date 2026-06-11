#if !defined(AFX_TREEINFOVIEW_H__97F751AE_BC5B_44E5_933B_18D8910247D9__INCLUDED_)
#define AFX_TREEINFOVIEW_H__97F751AE_BC5B_44E5_933B_18D8910247D9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TreeInfoView.h : header file
//
#include "AFXCVIEW.H"
#include "..\\include\\userdefined.h"

/////////////////////////////////////////////////////////////////////////////
// CTreeInfoView view

class CTreeInfoView : public CTreeView
{
protected:
	CTreeInfoView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CTreeInfoView)

// Attributes
public:
	void DeletAllInfo();
	BOOL AddTestStepInfoToView(pInterleaverProcessInfo pData,int nStatus);
	CString GetErrorMsg();
private:
	CString m_strErrorMsg;
	CImageList *ImageList4Tree;

// Operations
public:
    HTREEITEM m_root;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTreeInfoView)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void CalcWindowRect(LPRECT lpClientRect, UINT nAdjustType = adjustBorder);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CTreeInfoView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(CTreeInfoView)
	afx_msg void OnItemexpanding(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TREEINFOVIEW_H__97F751AE_BC5B_44E5_933B_18D8910247D9__INCLUDED_)
