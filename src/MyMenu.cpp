// MyMenu.cpp: implementation of the CMyMenu class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MyMenu.h"
#include "MainFrm.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
/***************************************
函  数  名: AttachMenu
作      用: 将菜单资源与菜单类关联,改变菜单风格
参      数: m_hmenu是菜单资源句柄
返  回  值: 执行成功返回值为true，否则出错
***************************************/
bool CMyMenu::AttachMenu(HMENU m_hmenu)
{
	Attach(m_hmenu);
	ResetMenuStyle(m_hmenu,true);
	return true;
}
CMyMenu::CMyMenu()
{
	m_index = 0;
	m_imageindex = 0;

}

CMyMenu::~CMyMenu()
{

}

//重新绘制菜单项
void CMyMenu::DrawItem( LPDRAWITEMSTRUCT lpDrawItemStruct )
{
	if (lpDrawItemStruct->CtlType = ODT_MENU)
	{
		if(lpDrawItemStruct->itemData == NULL)	
			return;
		CDC* pdc = CDC::FromHandle(lpDrawItemStruct->hDC);
		pdc->SetBkMode(TRANSPARENT);
		CRect m_rect (lpDrawItemStruct->rcItem);
		CString m_text = ((CMenuItemInfo*)(lpDrawItemStruct->itemData))->m_Text;

		UINT m_MenuID,m_State,m_imageid;
		m_imageid = ((CMenuItemInfo*)(lpDrawItemStruct->itemData))->m_Iconindex;
		m_State = lpDrawItemStruct->itemState;
		m_MenuID =  ((CMenuItemInfo*)(lpDrawItemStruct->itemData))->m_MenuID;

		switch(m_MenuID)
		{
		case -2:
			{
				DrawTopMenu(pdc,m_rect,m_State&ODS_SELECTED);
				DrawText(pdc,m_rect,m_text);
				break;
			}
		case -1:
			{
				if (m_State&ODS_SELECTED)
					DrawBestRect(pdc,m_rect,0xff00ff,0xfffff,false);
				else
					DrawTopMenu(pdc,m_rect,false);				
				DrawText(pdc,m_rect,m_text);
				break;				
			}
		case 0: 
			{
				CRect rect1(m_rect);
				rect1.DeflateRect(2,10,2,5);
				pdc->Draw3dRect(&rect1,RGB(64,0,128),RGB(255,255,255));
				break;
			}
		default:
			{
				CRect c_rect (m_rect);
				DrawBKColor(pdc,c_rect,m_State&ODS_SELECTED);
				DrawText(pdc,m_rect,m_text);
				DrawMenuIcon(pdc, m_imageid,m_rect,true);
				break;		
			}
		}	
	}
}
//根据菜单的风格确定菜单项的大小
void CMyMenu::MeasureItem( LPMEASUREITEMSTRUCT lpMeasureItemStruct )
{
	lpMeasureItemStruct->itemHeight = 26;
	lpMeasureItemStruct->itemWidth = 130;
	UINT m_type;
	m_type = ((CMenuItemInfo*)(lpMeasureItemStruct->itemData))->m_MenuID;
	switch(m_type)
	{
	case -2: //顶层菜单
		{
			lpMeasureItemStruct->itemWidth = ((CMenuItemInfo*)(lpMeasureItemStruct->itemData))->m_Text.GetLength()*13;
			break;
		}
	case -1: //弹出式菜单
		{
			lpMeasureItemStruct->itemWidth = ((CMenuItemInfo*)(lpMeasureItemStruct->itemData))->m_Text.GetLength()*10;			
			break;
		}
	case 0: //分隔条
		{
			lpMeasureItemStruct->itemHeight = 10;			
			break;		
		}
	default: //普通菜单项
		{
			break;
		}	
	}	
}

void CMyMenu::DrawTopMenu(CDC* m_dc,CRect m_rect,bool m_selected )
{
	CRect c_rect(m_rect);
	if (m_selected==true)
	{
		m_dc->SelectStockObject(BLACK_PEN);
		m_dc->Rectangle(&c_rect);
		c_rect.DeflateRect(1,1);
		m_dc->FillSolidRect(&c_rect,RGB(185, 185, 255));
	}
	else
	{
		CRect rect;
		AfxGetMainWnd()->GetClientRect(rect);
		rect.top = m_rect.top;
		rect.bottom = m_rect.bottom;
		rect.left= 440;
		rect.right +=4;
		//CRect c_rect(m_rect);
		m_dc->FillSolidRect(&rect,RGB(47,187, 255));
		m_dc->FillSolidRect(&m_rect,RGB(47,187, 255));
	}	
}

void CMyMenu::DrawText(CDC* m_dc,CRect m_rect,CString m_text)
{
	CRect c_rect(m_rect);
	c_rect.DeflateRect(20,0,0,0);
	m_dc->DrawText(m_text,&c_rect,DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}

void CMyMenu::DrawBestRect(CDC *pDC, CRect rect, COLORREF cr1,COLORREF cr2, BOOL bHor)
{
	int r1 = GetRValue(cr1);//Red color1
	int g1 = GetGValue(cr1);//Green color1
	int b1 = GetBValue(cr1);//blue color1
	int r2 = GetRValue(cr2);//red color2
	int g2 = GetGValue(cr2);//green color2
	int b2 = GetBValue(cr2);//blue color2
	if(bHor)
	{
		float dr = ((float)(r2 - r1))/(float)(rect.Width());
		float dg = ((float)(g2 - g1))/(float)(rect.Width());
		float db = ((float)(b2 - b1))/(float)(rect.Width());
		for(int i = rect.left; i < rect.right; i ++)
		{
			int r = r1 + (int)(dr*((float)(i - rect.left)));
			int g = g1 + (int)(dg*((float)(i - rect.left)));
			int b = b1 + (int)(db*((float)(i - rect.left)));
			CPen pen(PS_SOLID, 1, RGB(r, g, b));
			CPen *old = pDC->SelectObject(&pen);
			pDC->MoveTo(i, rect.top);
			pDC->LineTo(i, rect.bottom);
			pDC->SelectObject(old);
		}
	}
	else
	{
		float dr = ((float)(r2 - r1))/(float)(rect.Height());
		float dg = ((float)(g2 - g1))/(float)(rect.Height());
		float db = ((float)(b2 - b1))/(float)(rect.Height());
		for(int i = rect.top; i < rect.bottom; i ++)
		{
			int r = r1 + (int)(dr*((float)(i - rect.top)));
			int g = g1 + (int)(dg*((float)(i - rect.top)));
			int b = b1 + (int)(db*((float)(i - rect.top)));
			CPen pen(PS_SOLID, 1, RGB(r, g, b));
			CPen *old = pDC->SelectObject(&pen);
			pDC->MoveTo(rect.left, i);
			pDC->LineTo(rect.right, i);
			pDC->SelectObject(old);
		}
	}
}

void CMyMenu::DrawBKColor(CDC* pDC, CRect rect, BOOL bSelected)
{
	if (bSelected)
	{
		pDC->SelectStockObject(BLACK_PEN);
		pDC->Rectangle(&rect);
		rect.DeflateRect(1,1);
		DrawBestRect(pDC,rect,0xfaa0,0xf00ff,false);//0xf000,0xff00ff,false);
	}
	else
	{
		pDC->FillSolidRect(rect,RGB(0x000000F9, 0x000000F8, 0x000000F7));
	}
}

void CMyMenu::ResetMenuStyle(HMENU m_hmenu,BOOL IsTop)
{
	CMenu* m_pMenu;
	m_pMenu = CMenu::FromHandle(m_hmenu);
	if (m_pMenu!= NULL)
	{
		for (UINT i = 0;i <m_pMenu->GetMenuItemCount();i++)
		{
			int m = m_pMenu->GetMenuItemID(i);
			Menus[m_index].m_MenuID = m;// m_pMenu->GetMenuItemID(i); //如果为弹出式菜单，返回-1，分隔条返回0，普通菜单，返回ID
			if ( ((Menus[m_index].m_MenuID<0) &&IsTop==	TRUE)) //顶层菜单
				Menus[m_index].m_MenuID = -2;
			Menus[m_index].m_Iconindex = -1;
			m_pMenu->GetMenuString(i,Menus[m_index].m_Text,MF_BYPOSITION);

			m_pMenu->ModifyMenu(i,MF_OWNERDRAW|MF_BYPOSITION |MF_STRING,Menus[m_index].m_MenuID,(LPCTSTR)(&Menus[m_index]));	
			if (Menus[m_index].m_MenuID>0)
			{
				Menus[m_index].m_Iconindex = m_imageindex;
				m_imageindex += 1;
			}
			m_index+=1;
			CMenu* m_pSubmenu = m_pMenu->GetSubMenu(i);
			if (m_pSubmenu )
			{
				ResetMenuStyle(m_pSubmenu->GetSafeHmenu());
			}
		}
	}
}

//绘制菜单图标
void CMyMenu::DrawMenuIcon(CDC* m_dc,UINT m_imageid,CRect m_rect,bool m_selected)
{
	m_imagelist->Draw(m_dc,m_imageid,CPoint(m_rect.left+2,m_rect.top+2),ILD_NORMAL);
}