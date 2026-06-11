//{{AFX_INCLUDES()
#include "ntgraph.h"
//}}AFX_INCLUDES
#if !defined(AFX_GRAPHDLG_H__1A48A5E2_362E_49E8_9B08_C956DBCA5FC9__INCLUDED_)
#define AFX_GRAPHDLG_H__1A48A5E2_362E_49E8_9B08_C956DBCA5FC9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// GraphDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CGraphDlg dialog

class CGraphDlg : public CPropertyPage
{
	DECLARE_DYNCREATE(CGraphDlg)

// Construction
public:
	CGraphDlg();
	~CGraphDlg();
public:
	void SetNTGraphParam(int nIndex,int nType);
// Dialog Data
	//{{AFX_DATA(CGraphDlg)
	enum { IDD = IDD_DLG_GRAPH };
	CNTGraph	m_Graph1;
	CNTGraph	m_Graph2;
	CNTGraph	m_Graph3;
	CNTGraph	m_Graph4;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CGraphDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CGraphDlg)
	virtual void OnOK();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GRAPHDLG_H__1A48A5E2_362E_49E8_9B08_C956DBCA5FC9__INCLUDED_)
