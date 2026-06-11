#if !defined(AFX_TESTSTEPDLG_H__5B9ED6AB_CD76_40EC_BA3B_2ADB97FFF285__INCLUDED_)
#define AFX_TESTSTEPDLG_H__5B9ED6AB_CD76_40EC_BA3B_2ADB97FFF285__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TestStepDlg.h : header file
//
//#include "QuickList.h"
#include "ColorText_Static.h"
#include "..\\include\\userdefined.h"
//#include "QuickList.h"
#include "mylist.h"

/////////////////////////////////////////////////////////////////////////////
// CTestStepDlg dialog

class CTestStepDlg : public CPropertyPage
{
	DECLARE_DYNCREATE(CTestStepDlg)

// Construction
public:
	CTestStepDlg();
	~CTestStepDlg();
	void SetProductSN(LPCSTR lpstrSN);
	void SaveTestResultToStruct(pInterleaverTestResult pData,double dbTestResult,LPCSTR lpstrKeyWord);
	void UpdateReportList();

	void SetManualPointTestInfo(pInterleaverProcessInfo pDataInfo,pTestStepShowInfo pData,BOOL bShowType);
	void EnableSaveButton(BOOL bShow);
	void ShowSaveDataButton(BOOL bShow);
	BOOL AnalysisProcessInfo(pInterleaverProcessInfo pDataInfo);
public:
	pInterleaverProcessInfo m_pStepInfoPtr;
	pTestStepShowInfo m_pStepShow;
	

// Dialog Data
	//{{AFX_DATA(CTestStepDlg)
	enum { IDD = IDD_DLG_TESTSTEP };
	CButton	m_ctrSaveData;
	CMyList	m_ctrlList;
	CColorText_Static	m_ctrlTestInfo;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CTestStepDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CTestStepDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnCancelMode();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBtnSaveData();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
protected:
	BOOL m_bInital;
	CBrush m_brush; 
	CString m_strSN;

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TESTSTEPDLG_H__5B9ED6AB_CD76_40EC_BA3B_2ADB97FFF285__INCLUDED_)
