// WSSAutoTestSystemDoc.h : interface of the CWSSAutoTestSystemDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_WSSAUTOTESTSYSTEMDOC_H__51859E3B_F22A_471E_9405_078708A50F15__INCLUDED_)
#define AFX_WSSAUTOTESTSYSTEMDOC_H__51859E3B_F22A_471E_9405_078708A50F15__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CWSSAutoTestSystemDoc : public CDocument
{
protected: // create from serialization only
	CWSSAutoTestSystemDoc();
	DECLARE_DYNCREATE(CWSSAutoTestSystemDoc)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWSSAutoTestSystemDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	virtual void SetTitle(LPCTSTR lpszTitle);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CWSSAutoTestSystemDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CWSSAutoTestSystemDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WSSAUTOTESTSYSTEMDOC_H__51859E3B_F22A_471E_9405_078708A50F15__INCLUDED_)
