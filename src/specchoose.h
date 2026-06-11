#if !defined(AFX_SPECCHOOSE_H__5B188E63_4EC8_4372_9237_001B022730BB__INCLUDED_)
#define AFX_SPECCHOOSE_H__5B188E63_4EC8_4372_9237_001B022730BB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// specchoose.h : header file
//
#include "DataHandleDlg.h"
class CDataHandleDlg;
/////////////////////////////////////////////////////////////////////////////
// specchoose dialog
	 
class specchoose : public CDialog
{
// Construction
public:
	void SetOperDlg(CDataHandleDlg * pDlg);
	specchoose(CWnd* pParent = NULL);   // standard constructor
     DWORD m_dwshoose;
     CDataHandleDlg *m_dlgDataHandleDlg;
// Dialog Data
	//{{AFX_DATA(specchoose)
	enum { IDD = IDD_DIALOG_spec };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(specchoose)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(specchoose)
	afx_msg void OnRadio1();
	afx_msg void OnRadio2();
	afx_msg void OnRadio3();
	afx_msg void OnRadio4();
	afx_msg void OnRadio5();
	afx_msg void OnRadio6();
	afx_msg void OnRadio7();
	afx_msg void OnRadio8();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SPECCHOOSE_H__5B188E63_4EC8_4372_9237_001B022730BB__INCLUDED_)
