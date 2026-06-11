#if !defined(AFX_LOGINFODLG_H__967159ED_D24E_49DF_B9FE_9B7D47BFC142__INCLUDED_)
#define AFX_LOGINFODLG_H__967159ED_D24E_49DF_B9FE_9B7D47BFC142__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LogInfoDlg.h : header file
//
#include "resource.h"
#include "ColorListBox.h"
/////////////////////////////////////////////////////////////////////////////
// CLogInfoDlg dialog

class CLogInfoDlg : public CDialog
{
// Construction
public:
	CLogInfoDlg(CWnd* pParent = NULL);   // standard constructor
	void LogInfo(LPCSTR lpstrInfo,DWORD dwRGB);
	void OnTray();

// Dialog Data
	//{{AFX_DATA(CLogInfoDlg)
	enum { IDD = IDD_DLG_LOGINFO };
	CColorListBox	m_ctrlList;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLogInfoDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLogInfoDlg)
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg   LRESULT   onShowTask(WPARAM   wParam,LPARAM   lParam); 
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnCancelMode();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LOGINFODLG_H__967159ED_D24E_49DF_B9FE_9B7D47BFC142__INCLUDED_)
