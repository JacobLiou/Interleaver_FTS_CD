#if !defined(AFX_SPECSHOOSE_H__14C288B4_D774_47E2_BA36_FB50FF0BFF37__INCLUDED_)
#define AFX_SPECSHOOSE_H__14C288B4_D774_47E2_BA36_FB50FF0BFF37__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Specshoose.h : header file
//
#include "..\\include\\userdefined.h"
/////////////////////////////////////////////////////////////////////////////
// Specshoose dialog

class Specshoose : public CPropertyPage
{
	DECLARE_DYNCREATE(Specshoose)

// Construction
public:
	bool CheckPara(int nsn);
	bool Getinifiledata(CString strfilename);
	void loginfospec(CString strmsg);
	Specshoose();
	~Specshoose();
    void AddPN();
	void RecursiveFindFile(CString strfolder, CString *strfilename,DWORD *dwfielsum,CString strfiletype);
  
// Dialog Data
	//{{AFX_DATA(Specshoose)
	enum { IDD = IDD_DLG_Spec };
	CListBox	m_ctrlShowMSG;
	CComboBox	m_ctrlSelPN[5];
	CString m_strspecnumb[5];
	CString m_strcoersn[20];
	afx_msg void OnButtonPN();
	//}}AFX_DATA
	CString m_strspecname[5];
  double m_dblspecinipara[40];
  double m_dblFSR;
  double m_dblShift;
 CString m_strspecnameini[20];
 int m_nISOIndex;
 double m_dblmarkeISO[40];
stTestInfoSPEC  m_stTestInfoSPEC[INTERLEAVERPROCESSCOUNT];
// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(Specshoose)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(Specshoose)
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SPECSHOOSE_H__14C288B4_D774_47E2_BA36_FB50FF0BFF37__INCLUDED_)
