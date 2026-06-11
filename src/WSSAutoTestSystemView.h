// WSSAutoTestSystemView.h : interface of the CWSSAutoTestSystemView class
//
/////////////////////////////////////////////////////////////////////////////
//{{AFX_INCLUDES()
#include "ntgraph.h"
#include "MyPropertySheet.h"
#include "op8169.h"
//}}AFX_INCLUDES

#if !defined(AFX_WSSAUTOTESTSYSTEMVIEW_H__88125648_7814_40BC_B13A_91A722F6CFF1__INCLUDED_)
#define AFX_WSSAUTOTESTSYSTEMVIEW_H__88125648_7814_40BC_B13A_91A722F6CFF1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "WSSAutoTestSystemDoc.h"
#include "TestStepDlg.h"
#include "LogInfoDlg.h"
#include "SWSScanDlg.h"
#include "CD_Test.h"
#include "InputSN.h"
#include "Specshoose.h"

class CWSSAutoTestSystemView : public CFormView
{
protected: // create from serialization only
	CWSSAutoTestSystemView();
	DECLARE_DYNCREATE(CWSSAutoTestSystemView)
public:
	CMyPropertySheet  m_Sheet;	
	CTestStepDlg m_dlgTestStep;
	CSWSScanDlg  m_dlgSWSScan;
	CCD_Test    m_dlgCDTest;
    InputSN m_dlgInputSN;
	Specshoose m_dlgSpecchoose;

public:
	//{{AFX_DATA(CWSSAutoTestSystemView)
	enum { IDD = IDD_WSSAUTOTESTSYSTEM_FORM };
	//COp8169	m_HP8169;
	//}}AFX_DATA

// Attributes
public:
	CWSSAutoTestSystemDoc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWSSAutoTestSystemView)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnInitialUpdate(); // called first time after construct
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CWSSAutoTestSystemView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CWSSAutoTestSystemView)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnCancelMode();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in WSSAutoTestSystemView.cpp
inline CWSSAutoTestSystemDoc* CWSSAutoTestSystemView::GetDocument()
   { return (CWSSAutoTestSystemDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WSSAUTOTESTSYSTEMVIEW_H__88125648_7814_40BC_B13A_91A722F6CFF1__INCLUDED_)
