//{{AFX_INCLUDES()
#include "ntgraph.h"
//}}AFX_INCLUDES
#if !defined(AFX_SWSSCANDLG_H__A0DC342B_2605_49D5_AFD8_0CA015A1971F__INCLUDED_)
#define AFX_SWSSCANDLG_H__A0DC342B_2605_49D5_AFD8_0CA015A1971F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SWSScanDlg.h : header file
#include "ColorText_Static.h"
#include "MyPropertySheet.h"
#include "SWSOperDlg.h"
#include "SWSDriver.h"
#include "DataHandleDlg.h"
//

/////////////////////////////////////////////////////////////////////////////
// CSWSScanDlg dialog

class CSWSScanDlg : public CPropertyPage
{
	DECLARE_DYNCREATE(CSWSScanDlg)
// Construction
public:
	CSWSScanDlg();   // standard constructor
	~CSWSScanDlg();

	BOOL InitialSWS();
	void SetManualPointTestInfo(pInterleaverProcessInfo pDataInfo,pTestStepShowInfo pData);
	void GetScanChannelInfo(pSWSInitialInfo pChannelInfo);
	

	CMyPropertySheet  m_Sheet;
	CSWSOperDlg  m_dlgOper;
	CSWSDriver   m_ctrlSWSDriver;
	CDataHandleDlg m_dlgDataHandle;

    //specchoose m_dlgspecchoose;
	

	stSWSInitialInfo m_stSWSInitial;
	pInterleaverProcessInfo m_pStepInfoPtr;
	pTestStepShowInfo m_pStepShow;

// Dialog Data
	//{{AFX_DATA(CSWSScanDlg)
	enum { IDD = IDD_DLG_SWS_SCANMANAGER };
	CStatic	m_ctrlSelectCh;
	CStatic	m_ctrlAvilableCh;
	CButton	m_ctrlRefresh;
	CButton	m_ctrlAllOut;
	CButton	m_ctrlAllIn;
	CButton	m_ctrlSigleOut;
	CButton	m_ctrlSigleIn;
	CListBox	m_ctrlSelChBox;
	CListBox	m_ctrlListChBox;
	CButton	m_ctrlChGroupBox;
	CColorText_Static	m_ctrlStepInfo;
	CNTGraph	m_ctrlNTGraph;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSWSScanDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
    
	// Generated message map functions
	//{{AFX_MSG(CSWSScanDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBtnAllRefesh();
	afx_msg void OnBtnSigleIn();
	afx_msg void OnBtnSigleOut();
	afx_msg void OnBtnAllIn();
	afx_msg void OnBtnAllOut();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

CBrush m_brush; 
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SWSSCANDLG_H__A0DC342B_2605_49D5_AFD8_0CA015A1971F__INCLUDED_)
