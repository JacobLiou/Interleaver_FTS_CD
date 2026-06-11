#if !defined(AFX_SPECHCHOOSE_H__90E684B2_1C6D_401E_91F6_694CE46F9D18__INCLUDED_)
#define AFX_SPECHCHOOSE_H__90E684B2_1C6D_401E_91F6_694CE46F9D18__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SPECHCHOOSE.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// SPECHCHOOSE dialog

class SPECHCHOOSE : public CDialog
{
// Construction
public:
	SPECHCHOOSE(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(SPECHCHOOSE)
	enum { IDD = IDD_DLG_Spec };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SPECHCHOOSE)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(SPECHCHOOSE)
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SPECHCHOOSE_H__90E684B2_1C6D_401E_91F6_694CE46F9D18__INCLUDED_)
