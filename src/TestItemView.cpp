// TestItemView.cpp : implementation file
//

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "TestItemView.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTestItemView

IMPLEMENT_DYNCREATE(CTestItemView, CListView)

CTestItemView::CTestItemView()
{

}

CTestItemView::~CTestItemView()
{
}


BEGIN_MESSAGE_MAP(CTestItemView, CListView)
	//{{AFX_MSG_MAP(CTestItemView)
	ON_NOTIFY_REFLECT(NM_RCLICK, OnRclick)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTestItemView drawing

void CTestItemView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// CTestItemView diagnostics

#ifdef _DEBUG
void CTestItemView::AssertValid() const
{
	CListView::AssertValid();
}

void CTestItemView::Dump(CDumpContext& dc) const
{
	CListView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTestItemView message handlers

void CTestItemView::OnInitialUpdate() 
{
	CListView::OnInitialUpdate();
	CListCtrl& m_list = GetListCtrl();
	
	LONG lStyle;
	lStyle = GetWindowLong(m_list.m_hWnd, GWL_STYLE);//获取当前窗口style
	lStyle &= ~LVS_TYPEMASK; //清除显示方式位
	lStyle |= LVS_REPORT; //设置style
	SetWindowLong(m_list.m_hWnd, GWL_STYLE, lStyle);//设置style
	
	DWORD dwStyle = m_list.GetExtendedStyle();
	dwStyle |= LVS_EX_FULLROWSELECT;//选中某行使整行高亮（只适用与report风格的listctrl）
	dwStyle |= LVS_EX_GRIDLINES;//网格线（只适用与report风格的listctrl）
	dwStyle |= LVS_EX_CHECKBOXES;//item前生成checkbox控件
    m_list.SetExtendedStyle(dwStyle); //设置扩展风格: Add your specialized code here and/or call the base class
	RECT ret;
	m_list.GetClientRect(&ret);
	m_list.InsertColumn(0, "", LVCFMT_RIGHT);
	m_list.SetColumnWidth(0, (int)((ret.right -ret.left)*0.1));
	
	m_list.InsertColumn(1, "测试项", LVCFMT_LEFT);
	m_list.SetColumnWidth(1, (int)((ret.right -ret.left)*0.7));
	
	m_list.InsertColumn(2, "测试温度", LVCFMT_CENTER);
	m_list.SetColumnWidth(2, (int)((ret.right -ret.left)*0.2));

	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
    

}
CListCtrl& CTestItemView::GetTestPtr()
{
	return GetListCtrl();
}

void CTestItemView::OnRclick(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
// 	CListCtrl &CList = GetListCtrl();//获取当前列表控件的指针　　
// 	CMenu menu ,*pSubMenu;//定义下面要用到的cmenu对象
// 	menu.LoadMenu(IDR_TESTITEM_POMENU);//装载自定义的右键菜单
// 	pSubMenu = menu.GetSubMenu(0);//获取第一个弹出菜单，所以第一个菜单必须有子菜单
// 	CPoint oPoint;//定义一个用于确定光标位置的位置
// 	GetCursorPos( &oPoint);//获取当前光标的位置，以便使得菜单可以跟随光标	　　
// // 		　　int istat=CList.GetSelectionMark();//用istat存放当前选定的是第几项
// // 	　　
// // 		　　CString pString =CList.GetItemText(istat,0);//获取当前项中的数据，0代表是第0列
// // 	　　
// // 		　　pString="您选择的路径是:"+pString ;//显示当前选择项
// // 	　　
// // 		　　MessageBox(pString);//显示当前选中的路径	　　
// 	pSubMenu->TrackPopupMenu (TPM_LEFTALIGN, oPoint.x, oPoint.y, this); //在指定位置显示弹出菜单
// 	*pResult = 0;
}

