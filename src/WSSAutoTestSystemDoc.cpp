// WSSAutoTestSystemDoc.cpp : implementation of the CWSSAutoTestSystemDoc class
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"

#include "WSSAutoTestSystemDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemDoc

IMPLEMENT_DYNCREATE(CWSSAutoTestSystemDoc, CDocument)

BEGIN_MESSAGE_MAP(CWSSAutoTestSystemDoc, CDocument)
	//{{AFX_MSG_MAP(CWSSAutoTestSystemDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemDoc construction/destruction

CWSSAutoTestSystemDoc::CWSSAutoTestSystemDoc()
{
	// TODO: add one-time construction code here

}

CWSSAutoTestSystemDoc::~CWSSAutoTestSystemDoc()
{
}

BOOL CWSSAutoTestSystemDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemDoc serialization

void CWSSAutoTestSystemDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemDoc diagnostics

#ifdef _DEBUG
void CWSSAutoTestSystemDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CWSSAutoTestSystemDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemDoc commands

void CWSSAutoTestSystemDoc::SetTitle(LPCTSTR lpszTitle) 
{
	// TODO: Add your specialized code here and/or call the base class
	lpszTitle ="光联通讯";
	CDocument::SetTitle(lpszTitle);
}
