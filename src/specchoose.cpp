// specchoose.cpp : implementation file
//

#include "stdafx.h"
#include "wssautotestsystem.h"
#include "specchoose.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// specchoose dialog


specchoose::specchoose(CWnd* pParent /*=NULL*/)
	: CDialog(specchoose::IDD, pParent)
{
	//{{AFX_DATA_INIT(specchoose)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void specchoose::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(specchoose)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(specchoose, CDialog)
	//{{AFX_MSG_MAP(specchoose)
	ON_BN_CLICKED(IDC_RADIO1, OnRadio1)
	ON_BN_CLICKED(IDC_RADIO2, OnRadio2)
	ON_BN_CLICKED(IDC_RADIO3, OnRadio3)
	ON_BN_CLICKED(IDC_RADIO4, OnRadio4)
	ON_BN_CLICKED(IDC_RADIO5, OnRadio5)
	ON_BN_CLICKED(IDC_RADIO6, OnRadio6)
	ON_BN_CLICKED(IDC_RADIO7, OnRadio7)
	ON_BN_CLICKED(IDC_RADIO8, OnRadio8)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// specchoose message handlers

void specchoose::OnRadio1() 
{
	// TODO: Add your control notification handler code here
	m_dwshoose=1;
}

void specchoose::OnRadio2() 
{
	// TODO: Add your control notification handler code here
	m_dwshoose=2;
}

void specchoose::OnRadio3() 
{
	// TODO: Add your control notification handler code here
	m_dwshoose=3;
}

void specchoose::OnRadio4() 
{
	// TODO: Add your control notification handler code here
	m_dwshoose=4;
}

void specchoose::OnRadio5() 
{
	// TODO: Add your control notification handler code here
	m_dwshoose=5;
}

void specchoose::OnRadio6() 
{
	// TODO: Add your control notification handler code here
	m_dwshoose=6;
}

void specchoose::OnRadio7() 
{
	// TODO: Add your control notification handler code here
	m_dwshoose=7;
}

void specchoose::OnRadio8() 
{
	// TODO: Add your control notification handler code here
	m_dwshoose=8;
}

BOOL specchoose::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_dwshoose=0;
//	CMainFrame *pMain;
//	pMain = (CMainFrame*)AfxGetApp()->GetMainWnd();	
//	m_dlgDataHandleDlg=pMain->m_sws
//		bool bspec[20][3];
//	CString strspecname[20];
//	int nworkspec=0;
		SetDlgItemText(IDC_STATIC_9,m_dlgDataHandleDlg->strspecname[0].Left(m_dlgDataHandleDlg->strspecname[0].GetLength()-4));
		SetDlgItemText(IDC_STATIC_10,m_dlgDataHandleDlg->m_strspecinfo[0]);
		for (int m=0;m<8;m++) 
		{
			GetDlgItem(IDC_RADIO1+m)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_STATIC_1+m)->ShowWindow(SW_HIDE);
		}
		int n=0;
		if (m_dlgDataHandleDlg->strspecname[1].GetLength()==0)
		{
			n=2;
			
		}
		else
		{
			n=1;
		
		}
		for (int i=0;n<m_dlgDataHandleDlg->nworkspec;n++,i++)
		{
			
			
			GetDlgItem(IDC_RADIO1+i)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_STATIC_1+i)->ShowWindow(SW_SHOW);
			SetDlgItemText(IDC_RADIO1+i,m_dlgDataHandleDlg->strspecname[n].Left(m_dlgDataHandleDlg->strspecname[n].GetLength()-4));
			SetDlgItemText(IDC_STATIC_1+i,m_dlgDataHandleDlg->m_strspecinfo[n]);
		}

	
	UpdateWindow();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void specchoose::OnOK() 
{
	// TODO: Add extra validation here
	UpdateWindow();
	if (m_dwshoose==0) 
	{
		UINT nRet = MessageBox("未选择匹配的spec，确定退出？", "提示", MB_OK|MB_OKCANCEL);
		if ( nRet == IDOK)
		{ 
			// 保存对话框
		}
		else
		{
			return;
		}
	}

	m_dlgDataHandleDlg->nchoosespecindex=m_dwshoose;
	m_dlgDataHandleDlg->m_bchoose=FALSE;
	CDialog::OnOK();
}

void specchoose::SetOperDlg(CDataHandleDlg * pDlg)
{

	m_dlgDataHandleDlg = pDlg;

}
