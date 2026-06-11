#if !defined(AFX_LOGIN_H__0453FEE1_6E16_4DD8_8CB5_21DBC68B19E6__INCLUDED_)
#define AFX_LOGIN_H__0453FEE1_6E16_4DD8_8CB5_21DBC68B19E6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Login.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLogin dialog
typedef BOOL (WINAPI CFun(HWND ,DWORD,DWORD));



class CLogin : public CDialog
{
// Construction
public:
	BOOL ReadAuthorByStaffNumber();
	void LoadOperators();
	CLogin(CWnd* pParent = NULL);   // standard constructor
	CImageList m_imagelist;
	CString m_username;
	HICON m_icon;
	HMODULE h_prohandle;
	CFun* AnimateWindow;

// Dialog Data
	//{{AFX_DATA(CLogin)
	enum { IDD = IDD_DLG_LOGIN };
	CListCtrl	m_list;
	CButton	m_cancel;
	CButton	m_m_confirm;
	CEdit	m_password;
	CEdit	m_user;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLogin)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void CalcWindowRect(LPRECT lpClientRect, UINT nAdjustType = adjustBorder);
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLogin)
	virtual void OnOK();
	afx_msg void OnCancel();
	afx_msg void OnConfirm();
	virtual BOOL OnInitDialog();
	afx_msg void OnCancelMode();
	afx_msg void OnDblclkList1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnCaptureChanged(CWnd *pWnd);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LOGIN_H__0453FEE1_6E16_4DD8_8CB5_21DBC68B19E6__INCLUDED_)
