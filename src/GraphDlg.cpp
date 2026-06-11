// GraphDlg.cpp : implementation file
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "GraphDlg.h"
#include "..\\include\\userdefined.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGraphDlg property page

IMPLEMENT_DYNCREATE(CGraphDlg, CPropertyPage)

CGraphDlg::CGraphDlg() : CPropertyPage(CGraphDlg::IDD)
{
	//{{AFX_DATA_INIT(CGraphDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CGraphDlg::~CGraphDlg()
{

}

void CGraphDlg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGraphDlg)
	DDX_Control(pDX, IDC_NTGRAPHCTRL1, m_Graph1);
	DDX_Control(pDX, IDC_NTGRAPHCTRL2, m_Graph2);
	DDX_Control(pDX, IDC_NTGRAPHCTRL3, m_Graph3);
	DDX_Control(pDX, IDC_NTGRAPHCTRL4, m_Graph4);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CGraphDlg, CPropertyPage)
	//{{AFX_MSG_MAP(CGraphDlg)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGraphDlg message handlers

void CGraphDlg::OnOK() 
{
	// TODO: Add extra validation here
	
	//CPropertyPage::OnOK();
}
void CGraphDlg::OnSize(UINT nType, int cx, int cy)
{
	CPropertyPage::OnSize(nType, cx, cy);
	if (IsWindowVisible())
	{
		RECT rect;
		GetClientRect(&rect);
		m_Graph1.SetWindowPos(this,0,0,rect.right/2,(rect.bottom-10)/2,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_Graph2.SetWindowPos(this,rect.right/2,0,rect.right/2,(rect.bottom-10)/2,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_Graph3.SetWindowPos(this,0,(rect.bottom-10)/2,rect.right/2,(rect.bottom-10)/2,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_Graph4.SetWindowPos(this,rect.right/2,(rect.bottom-10)/2,rect.right/2,(rect.bottom-10)/2,SWP_NOZORDER|SWP_SHOWWINDOW);
	}
}

BOOL CGraphDlg::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// TODO: Add extra initialization here
	RECT rect;
	GetClientRect(&rect);
	m_Graph1.SetWindowPos(this,0,0,rect.right/2,(rect.bottom-20)/2,SWP_NOZORDER|SWP_SHOWWINDOW);
	m_Graph2.SetWindowPos(this,rect.right/2,0,rect.right/2,(rect.bottom-20)/2,SWP_NOZORDER|SWP_SHOWWINDOW);
	m_Graph3.SetWindowPos(this,0,(rect.bottom)/2,rect.right/2,(rect.bottom-30)/2,SWP_NOZORDER|SWP_SHOWWINDOW);
	m_Graph4.SetWindowPos(this,rect.right/2,(rect.bottom)/2,rect.right/2,(rect.bottom-30)/2,SWP_NOZORDER|SWP_SHOWWINDOW);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}
void CGraphDlg::SetNTGraphParam(int nIndex,int nType)
{
	switch (nIndex)
	{
	case 1:
		{
			switch (nType)
			{
			case LCTEMPSTABLE:
				{
					m_Graph1.ClearGraph();
					m_Graph1.SetXGridNumber(10);
					m_Graph1.SetYGridNumber(10);
					m_Graph1.SetXLabel("采样点数");
					m_Graph1.SetYLabel("温度");
					m_Graph1.SetRange (0, 20000, -45, 90);
					m_Graph1.SetElementLineColor(COLOR_YELLOW);
					m_Graph1.AddElement();
	                m_Graph1.SetElementLineColor(COLOR_PINK);
				}
				break;
			case SEARCHTP:
				break;
			case CALALLPORTIL:
				break;
			case CALATTEN:
				break;
			case OPTEST:
				break;
			case FINALTEST:
				break;
			}
		}
		break;
	case 2:
		{
			switch (nType)
			{
			case LCTEMPSTABLE:
				{
					m_Graph2.ClearGraph();
					m_Graph2.ClearGraph();
					m_Graph2.SetXGridNumber(10);
					m_Graph2.SetYGridNumber(10);
					m_Graph2.SetXLabel("采样点数");
					m_Graph2.SetYLabel("温度");
					m_Graph2.SetRange (0, 20000, -45, 90);
					m_Graph2.SetElementLineColor(COLOR_YELLOW);
					m_Graph2.AddElement();
	                m_Graph2.SetElementLineColor(COLOR_PINK);
				}
				break;
			case SEARCHTP:
				break;
			case CALALLPORTIL:
				break;
			case CALATTEN:
				break;
			case OPTEST:
				break;
			case FINALTEST:
				break;
			}
		}
		break;
	case 3:
		{
			switch (nType)
			{
			case LCTEMPSTABLE:
				{
					m_Graph3.ClearGraph();
					m_Graph3.ClearGraph();
					m_Graph3.SetXGridNumber(10);
					m_Graph3.SetYGridNumber(10);
					m_Graph3.SetXLabel("采样点数");
					m_Graph3.SetYLabel("温度");
					m_Graph3.SetRange (0, 20000, -45, 90);
					m_Graph3.SetElementLineColor(COLOR_YELLOW);
					m_Graph3.AddElement();
	                m_Graph3.SetElementLineColor(COLOR_PINK);
				}
				break;
			case SEARCHTP:
				break;
			case CALALLPORTIL:
				break;
			case CALATTEN:
				break;
			case OPTEST:
				break;
			case FINALTEST:
				break;
			}
		}
		break;
	case 4:
		{
			switch (nType)
			{
			case LCTEMPSTABLE:
				{
					m_Graph4.ClearGraph();
					m_Graph4.ClearGraph();
					m_Graph4.SetXGridNumber(10);
					m_Graph4.SetYGridNumber(10);
					m_Graph4.SetXLabel("采样点数");
					m_Graph4.SetYLabel("温度");
					m_Graph4.SetRange (0, 20000, -45, 90);
					m_Graph4.SetElementLineColor(COLOR_YELLOW);
					m_Graph4.AddElement();
	                m_Graph4.SetElementLineColor(COLOR_PINK);
				}
				break;
			case SEARCHTP:
				break;
			case CALALLPORTIL:
				break;
			case CALATTEN:
				break;
			case OPTEST:
				break;
			case FINALTEST:
				break;
			}
		}
		break;
	}
}