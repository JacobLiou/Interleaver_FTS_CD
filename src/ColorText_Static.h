#if !defined(AFX_COLORTEXT_STATIC_H__8E3ED5F7_9D99_4D1A_BFED_0B2A84437620__INCLUDED_)
#define AFX_COLORTEXT_STATIC_H__8E3ED5F7_9D99_4D1A_BFED_0B2A84437620__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ColorText_Static.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CColorText_Static window

class CColorText_Static : public CStatic
{
// Construction
public:
	CColorText_Static();
	
private:
	BOOL b_FillBackColor;  
    COLORREF m_DisBackColro;  
	COLORREF m_BackColor;  
	COLORREF m_TextColor;  
	CFont *m_Font;  
	CBrush m_BackBrush;  
	CBrush m_DisBackBrush; 
public:
	
	CFont *GetFont() { return m_Font; }   
	virtual void SetFont(LOGFONT *LogFont, BOOL bRedraw = TRUE);  
    virtual void SetFont(CFont* pFont, BOOL bRedraw = TRUE);  
	virtual void SetFont(int nHeight, LPCTSTR fontName, BOOL bRedraw = true);  
	
	void Set_BackColor(COLORREF cr);   
	COLORREF Get_BackColor() 
	{ 
		return(m_BackColor); 
	};  
	
	void Set_TextColor(COLORREF cr)   
	{   
		m_TextColor = cr;  
		if(GetSafeHwnd())  
			Invalidate();  
	}  
	
	COLORREF Get_TextColor()   
	{  
		return(m_TextColor);   
	}  

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColorText_Static)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CColorText_Static();

	// Generated message map functions
protected:
	//{{AFX_MSG(CColorText_Static)
	// NOTE - the ClassWizard will add and remove member functions here.
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);  
    afx_msg BOOL OnEraseBkgnd(CDC* pDC); 
	//}}AFX_MSG	
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLORTEXT_STATIC_H__8E3ED5F7_9D99_4D1A_BFED_0B2A84437620__INCLUDED_)
