// MyMenu.h: interface for the CMyMenu class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MYMENU_H__D00C2A51_8212_480D_B2A3_57B9B46C2AC7__INCLUDED_)
#define AFX_MYMENU_H__D00C2A51_8212_480D_B2A3_57B9B46C2AC7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/**************************************************
定义菜单项信息
**************************************************/
class CMenuItemInfo
{
public:
	CMenuItemInfo(){m_MenuID = 0;};
	~CMenuItemInfo(){};
	UINT m_Iconindex;//菜单项图标索引
	CString m_Text;//菜单项文本
	int m_MenuID;//菜单标识,-2顶层菜单,-1弹出式菜单,0分隔条,命令ID普通菜单
};

/***********************************
说明: 重新封装菜单,使菜单显示图标
***********************************/
class CMyMenu : public CMenu  
{
public:
	CMyMenu();
	virtual ~CMyMenu();
	bool AttachMenu(HMENU m_hmenu);
	virtual void DrawItem( LPDRAWITEMSTRUCT lpDrawItemStruct );
	virtual void MeasureItem( LPMEASUREITEMSTRUCT lpMeasureItemStruct );
	CImageList* m_imagelist;
protected:
	UINT m_index;
	UINT m_imageindex;
	CMenuItemInfo Menus[100];
	void ResetMenuStyle(HMENU m_hmenu,BOOL IsTop=TRUE);//修改菜单风格
	void DrawTopMenu(CDC* m_dc,CRect m_rect,bool m_selected); //绘制顶层标题
	void DrawMenuIcon(CDC* m_dc,UINT m_imageid,CRect m_rect,bool m_selected);

	void DrawText(CDC* m_dc,CRect m_rect,CString m_text);
	void DrawBestRect(CDC *pDC, CRect rect, COLORREF cr1,COLORREF cr2, BOOL bHor);
	void DrawBKColor(CDC* pDC, CRect rect, BOOL bSelected);


};

#endif // !defined(AFX_MYMENU_H__D00C2A51_8212_480D_B2A3_57B9B46C2AC7__INCLUDED_)
