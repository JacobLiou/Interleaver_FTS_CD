#if !defined(AFX_SWSOPERDLG_H__836CE4CF_5DA1_4F82_965A_B356C066708A__INCLUDED_)
#define AFX_SWSOPERDLG_H__836CE4CF_5DA1_4F82_965A_B356C066708A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SWSOperDlg.h : header file
//
#include "..\\include\\userdefined.h"
#include "SWSDriver.h"
#include "ntgraph.h"

/////////////////////////////////////////////////////////////////////////////
// CSWSOperDlg dialog

class CSWSOperDlg : public CPropertyPage
{
	DECLARE_DYNCREATE(CSWSOperDlg)

// Construction
public:
	CSWSOperDlg();
	~CSWSOperDlg();
	void SetManualPointTestInfo(pInterleaverProcessInfo pDataInfo,pTestStepShowInfo pData);
	BOOL GetSWSScanSavePath(CString &strPath);
	void SetSWSDrivePtr(CSWSDriver* pDriverPtr);
	void SetNTGraphPtr(CNTGraph* NTGraphPtr );
	pInterleaverProcessInfo m_pStepInfoPtr;
	pTestStepShowInfo m_pStepShow;
	CString m_strScanFileName;
	CNTGraph * m_pNTGraph;

//	CDataHandleDlg *m_dataDlgPtr;


public:
	int m_nScanMode;
	int m_nXMode;
	int m_nYMode;

	CSWSDriver* m_pSWSDriver;
	int m_nProductType;
	int m_nCheckMux;

// Dialog Data
	//{{AFX_DATA(CSWSOperDlg)
	enum { IDD = IDD_DLG_SWS_OPER };
	CButton	m_ctrlDemux;
	CButton	m_ctrlMux;
	CButton	m_ctrlYLinear;
	CButton	m_ctrlYdB;
	CButton	m_ctrlXGHz;
	CButton	m_ctrlXNM;
	CButton	m_ctrlPDLMode;
	CButton	m_ctrlILMode;
	double	m_dbSetTemp;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CSWSOperDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CSWSOperDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnRadioIlModule();
	afx_msg void OnRadioPdlmodule();
	afx_msg void OnRadioXNm();
	afx_msg void OnRadioXGhz();
	afx_msg void OnRadioYDb();
	afx_msg void OnRadioYLinear();
	afx_msg void OnBtnReference();
	afx_msg void OnBtnScan();
	afx_msg void OnBtnEmptyScan();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnRadioMux();
	afx_msg void OnRadioDemux();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:


};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SWSOPERDLG_H__836CE4CF_5DA1_4F82_965A_B356C066708A__INCLUDED_)
