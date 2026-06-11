// TreeInfoView.cpp : implementation file
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "TreeInfoView.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTreeInfoView

IMPLEMENT_DYNCREATE(CTreeInfoView, CTreeView)

CTreeInfoView::CTreeInfoView()
{
	ImageList4Tree = NULL;
	if (ImageList4Tree ==NULL) 
	{
		ImageList4Tree = new CImageList;
	}
}

CTreeInfoView::~CTreeInfoView()
{
	if (ImageList4Tree!=NULL) 
	{
		delete ImageList4Tree;
		ImageList4Tree = NULL;
	}
}


BEGIN_MESSAGE_MAP(CTreeInfoView, CTreeView)
	//{{AFX_MSG_MAP(CTreeInfoView)
	ON_NOTIFY_REFLECT(TVN_ITEMEXPANDING, OnItemexpanding)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTreeInfoView drawing

void CTreeInfoView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// CTreeInfoView diagnostics

#ifdef _DEBUG
void CTreeInfoView::AssertValid() const
{
	CTreeView::AssertValid();
}

void CTreeInfoView::Dump(CDumpContext& dc) const
{
	CTreeView::Dump(dc);
}
#endif //_DEBUG

CString CTreeInfoView::GetErrorMsg()
{
    return m_strErrorMsg;
}
/////////////////////////////////////////////////////////////////////////////
// CTreeInfoView message handlers
////////////////////////////////////////////
//函数说明：
//   删除树控件中所有Item信息
//Add by wanxin
///////////////////////////////////////////////////
void CTreeInfoView::DeletAllInfo()
{
	GetTreeCtrl().DeleteAllItems();
}
///////////////////////////////////////////////////
//函数说明：
//    添加测试步骤到树形控件中
//Add by wanxin
//Time:20140414
/////////////////////////////////////////////////////
BOOL CTreeInfoView::AddTestStepInfoToView(pInterleaverProcessInfo pData,int nStatus)
{
	HTREEITEM hProcess;
	HTREEITEM hStep;
	CString strMsg;	
	int nTemp;
	BOOL bSuccessful = FALSE;
	stInterleaverStatus  stStatus;
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	ASSERT(pData);
	try
	{
		CTreeCtrl& getTreeCtrl = GetTreeCtrl();	
		getTreeCtrl.DeleteAllItems();
		nTemp = 0;
		//根节点以PN开始
		strMsg.Format("SN: %s",pMainWnd->m_strProductSN);
		m_root = getTreeCtrl.InsertItem(strMsg,2,2);
		
		//Process
		strMsg.Format("%s",pData->strProcess);
		hProcess = getTreeCtrl.InsertItem(strMsg,3,3,m_root);	
	
		if (nStatus ==0)
		{
			//Step
			strMsg.Format("%s",pData->strStepCaption);
			hStep = getTreeCtrl.InsertItem(strMsg,1,1,hProcess);
		
		}
		else if(nStatus ==1)
		{
			//Step
			strMsg.Format("%s",pData->strStepCaption);
			hStep = getTreeCtrl.InsertItem(strMsg,0,0,hProcess);
		}
		getTreeCtrl.Expand(hProcess,TVE_EXPAND);
		getTreeCtrl.Expand(m_root,TVE_EXPAND);
		getTreeCtrl.Expand(hStep,TVE_EXPAND);
		bSuccessful = TRUE;
	}
	catch (char* pstrMsg)
	{
		m_strErrorMsg =pstrMsg;
		bSuccessful = FALSE;
	}
	catch (...)
	{
		bSuccessful = FALSE;
		m_strErrorMsg ="其他未知错误";
	}
	return bSuccessful;
}

void CTreeInfoView::OnInitialUpdate() 
{
	// TODO: Add your specialized code here and/or call the base class
	CTreeView::OnInitialUpdate();	
	// TODO: Add your specialized code here and/or call the base class
	HICON icon[4];
	
	icon[0]=AfxGetApp()->LoadIcon(IDI_ICON19);	
	icon[1]=AfxGetApp()->LoadIcon(IDI_ICON20);
	icon[2]=AfxGetApp()->LoadIcon(IDI_ICON9);
	icon[3]=AfxGetApp()->LoadIcon(IDI_ICON10);
	

	ImageList4Tree->Create(25,25,0,4,4); //16,16为图标分辩率，4,4为该list最多能容纳的图标数	
	for(int i=0;i<4;i++)		
	{
		ImageList4Tree->Add(icon[i]); //读入图标		
	}
	CTreeCtrl& getTreeCtrl = GetTreeCtrl();	
	getTreeCtrl.SetImageList(ImageList4Tree,TVSIL_NORMAL);
}

BOOL CTreeInfoView::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	cs.style|=TVS_HASLINES|TVS_SINGLEEXPAND|WS_VISIBLE|TVS_LINESATROOT ; 
	return CTreeView::PreCreateWindow(cs);
}

void CTreeInfoView::CalcWindowRect(LPRECT lpClientRect, UINT nAdjustType) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	CTreeView::CalcWindowRect(lpClientRect, nAdjustType);
}

void CTreeInfoView::OnItemexpanding(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	
	if (pNMTreeView->action == TVE_COLLAPSE)
	{
		*pResult = TRUE;
	}
	else 
	{
		*pResult = 0;
	}
}
