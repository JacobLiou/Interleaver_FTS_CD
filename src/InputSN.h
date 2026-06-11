#if !defined(AFX_INPUTSN_H__2257D44C_90F7_4E56_BE4A_3691B74872AE__INCLUDED_)
#define AFX_INPUTSN_H__2257D44C_90F7_4E56_BE4A_3691B74872AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// InputSN.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// InputSN dialog

class InputSN : public CPropertyPage
{
	DECLARE_DYNCREATE(InputSN)

// Construction
public:
	InputSN();
	~InputSN();

// Dialog Data
	//{{AFX_DATA(InputSN)
	enum { IDD = IDD_DLG_SN };

	CString	m_strdcmuse;
	CString	m_strcorepn;

	CString m_strcoersn[10];
	CString m_strdcmsn[10];
	//}}AFX_DATA

	CString	m_strcoerallpath;
	DWORD	m_dwcoersnnumber;
	CString	m_strdcmallpath;
	DWORD	m_dwdcmsnnumber;
// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(InputSN)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(InputSN)
	afx_msg void OnSavedata();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INPUTSN_H__2257D44C_90F7_4E56_BE4A_3691B74872AE__INCLUDED_)
