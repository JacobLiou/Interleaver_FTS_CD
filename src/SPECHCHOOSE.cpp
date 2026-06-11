// SPECHCHOOSE.cpp : implementation file
//

#include "stdafx.h"
#include "wssautotestsystem.h"
#include "SPECHCHOOSE.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// SPECHCHOOSE dialog


SPECHCHOOSE::SPECHCHOOSE(CWnd* pParent /*=NULL*/)
	: CDialog(SPECHCHOOSE::IDD, pParent)
{
	//{{AFX_DATA_INIT(SPECHCHOOSE)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void SPECHCHOOSE::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(SPECHCHOOSE)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(SPECHCHOOSE, CDialog)
	//{{AFX_MSG_MAP(SPECHCHOOSE)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SPECHCHOOSE message handlers

void SPECHCHOOSE::OnOK() 
{
	// TODO: Add extra validation here
	
	CDialog::OnOK();
}
