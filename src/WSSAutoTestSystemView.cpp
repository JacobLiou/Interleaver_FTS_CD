// WSSAutoTestSystemView.cpp : implementation of the CWSSAutoTestSystemView class
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"

#include "WSSAutoTestSystemDoc.h"
#include "WSSAutoTestSystemView.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemView

IMPLEMENT_DYNCREATE(CWSSAutoTestSystemView, CFormView)

BEGIN_MESSAGE_MAP(CWSSAutoTestSystemView, CFormView)
	//{{AFX_MSG_MAP(CWSSAutoTestSystemView)
	ON_WM_SIZE()
	ON_WM_CANCELMODE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemView construction/destruction

CWSSAutoTestSystemView::CWSSAutoTestSystemView()
	: CFormView(CWSSAutoTestSystemView::IDD)
{
	//{{AFX_DATA_INIT(CWSSAutoTestSystemView)
	//}}AFX_DATA_INIT
	// TODO: add construction code here

}

CWSSAutoTestSystemView::~CWSSAutoTestSystemView()
{
}

void CWSSAutoTestSystemView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWSSAutoTestSystemView)
	//DDX_Control(pDX, IDC_OP8169CTRL, m_HP8169);
	//}}AFX_DATA_MAP
}

BOOL CWSSAutoTestSystemView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CFormView::PreCreateWindow(cs);
}

void CWSSAutoTestSystemView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	GetParentFrame()->RecalcLayout();
	ResizeParentToFit();
    m_Sheet.AddPage(&m_dlgTestStep);
	m_Sheet.AddPage(&m_dlgSWSScan);
	m_Sheet.AddPage(&m_dlgCDTest);
	m_Sheet.AddPage(&m_dlgInputSN);
	m_Sheet.AddPage(&m_dlgSpecchoose);

	m_Sheet.SetActivePage(0);

	if(!m_Sheet.Create(this, WS_CHILD | WS_VISIBLE, WS_EX_CONTROLPARENT))
	{
		MessageBox("Create Test Item Page faild!");
	}
	m_Sheet.ShowWindow(SW_SHOW);
}

/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemView diagnostics

#ifdef _DEBUG
void CWSSAutoTestSystemView::AssertValid() const
{
	CFormView::AssertValid();
}

void CWSSAutoTestSystemView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CWSSAutoTestSystemDoc* CWSSAutoTestSystemView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CWSSAutoTestSystemDoc)));
	return (CWSSAutoTestSystemDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CWSSAutoTestSystemView message handlers

void CWSSAutoTestSystemView::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	if (IsWindowVisible())
	{
		m_Sheet.SetWindowPos(this,0,0,cx,cy,SWP_NOZORDER|SWP_NOACTIVATE);
		m_Sheet.GetTabControl()->SetWindowPos(this,0,0,cx,cy,SWP_NOZORDER|SWP_NOACTIVATE);
	}
	
}

void CWSSAutoTestSystemView::OnCancelMode() 
{
	CFormView::OnCancelMode();
	
	// TODO: Add your message handler code here
	
}
