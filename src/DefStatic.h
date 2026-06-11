#if !defined(AFX_DEFSTATIC_H__7E3A16B8_9003_4A40_9BD0_592081BE5121__INCLUDED_)
#define AFX_DEFSTATIC_H__7E3A16B8_9003_4A40_9BD0_592081BE5121__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DefStatic.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDefStatic window

class CDefStatic : public CStatic
{
// Construction
public:
	CDefStatic();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDefStatic)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDefStatic();

	// Generated message map functions
protected:
	//{{AFX_MSG(CDefStatic)
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);                //反射函数，处理控件颜色，可以设置背景模式
   // afx_msg BOOL OnEraseBkgnd(CDC* pDC);                        //消除背景，以便显示背景画面

	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DEFSTATIC_H__7E3A16B8_9003_4A40_9BD0_592081BE5121__INCLUDED_)
