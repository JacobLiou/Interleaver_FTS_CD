// BasicClass.h: interface for the CBasicClass class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BASICCLASS_H__3D837D54_B57D_4E4E_90EA_045A2D2AB393__INCLUDED_)
#define AFX_BASICCLASS_H__3D837D54_B57D_4E4E_90EA_045A2D2AB393__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "math.h"

class CBasicClass  
{
public:
	CBasicClass();
	virtual ~CBasicClass();
	CString  ExtractFilePath();
	void CreateFullPath(CString strPath);
	void YieldToPeers();
	BOOL IsTheFileExist(LPCTSTR lpstrFileName);


};

#endif // !defined(AFX_BASICCLASS_H__3D837D54_B57D_4E4E_90EA_045A2D2AB393__INCLUDED_)
