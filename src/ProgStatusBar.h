// ProgStatusBar.h: interface for the CProgStatusBar class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PROGSTATUSBAR_H__0E6BB066_CEFF_47E4_B27F_D439D61DC7D5__INCLUDED_)
#define AFX_PROGSTATUSBAR_H__0E6BB066_CEFF_47E4_B27F_D439D61DC7D5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CProgStatusBar : public CStatusBar  
{
public:
	CProgStatusBar();
	virtual ~CProgStatusBar();
	CProgressCtrl& GetProgressCtrl(); 
    void OnProgress(UINT pct);
protected:
	CProgressCtrl m_wndProgBar; // the progress bar
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	DECLARE_MESSAGE_MAP()
	DECLARE_DYNAMIC(CProgStatusBar)

};

#endif // !defined(AFX_PROGSTATUSBAR_H__0E6BB066_CEFF_47E4_B27F_D439D61DC7D5__INCLUDED_)
