// XMLControl.h: interface for the CXMLControl class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_XMLCONTROL_H__4CCD1197_00B7_4847_BFF4_189280407ABA__INCLUDED_)
#define AFX_XMLCONTROL_H__4CCD1197_00B7_4847_BFF4_189280407ABA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "StdAfx.h"
#include <ATLBASE.H>
#include "BasicClass.h"
#include "..\\include\\userdefined.h"


#define CP_ACP                    0           // default to ANSI code page
#define CP_OEMCP                  1           // default to OEM  code page
#define CP_MACCP                  2           // default to MAC  code page
#define CP_THREAD_ACP             3           // current thread's ANSI code page
#define CP_SYMBOL                 42          // SYMBOL translations

#define CP_UTF7                   65000       // UTF-7 translation
#define CP_UTF8                   65001       // UTF-8 translation
using namespace MSXML2;

class CXMLControl  
{
public:
	BOOL SaveDataToXmlByTagForSWSScanStep(LPCSTR lpstrXML,LPCSTR lpstrStepCaption,LPCSTR lpTemp,pTestStepShowInfo pData,bool bTDL=FALSE);
	BOOL SaveDataToXmlByTagForPreAdjust(LPCSTR lpstrXML,LPCSTR lpstrStepCaption,LPCSTR lpTemp,pTestStepShowInfo pData);
	void ProcessChildNodeByTagValue(LPCSTR lpstrTag,LPCSTR lpValue,CComPtr<MSXML2::IXMLDOMNode> spRootNode,CComPtr<MSXML2::IXMLDOMNode>& spChildNode);
	void ProcessChildNodeByTag(LPCSTR lpstrTag,CComPtr<MSXML2::IXMLDOMElement> spRootNode,CComPtr<MSXML2::IXMLDOMNode>& spChildNode);
	BOOL GetNodeValueByTag(CString strTag,CString &strValue);
	CComPtr<MSXML2::IXMLDOMNode> getXmlNodebyAttribute(CString activitylevel);
	CComPtr<MSXML2::IXMLDOMNode> getXmlNodebyTag(CString activitylevel);
    BOOL GetStepParamInfoFromePaperless(bool bAllCH,LPCSTR lpstrXML, LPCSTR lpstrStepCaption,LPCSTR lpTemp,pTestStepShowInfo pData);
	BOOL GetParamInfoFromeSPEC(LPCSTR lpstrXML,pTestInfoSPEC pData);
	BOOL GetProductInfoFromPaperless(LPCSTR lpstrURL, pAtdSNInfo pInfo);
	BOOL GetUSERInfoFromPaperless(LPCSTR lpstrURL);
	BOOL GetPNBySNFromPaperless(LPCSTR lpstrURL, CString& lpstrPN);
	CString GetErrorMsg();
	///////////////////////////////////////////////////////////////////////////////
	BOOL GetHtmlSource(CString strURL, CString strDataFile, int nCodeType = CP_UTF8);
	CString VAR2Cstr(VARIANT varValue);
	BOOL GetNodeAttr(CString strAttrTag, CString &strContent, DWORD dwNodePtr);
	BOOL CloseXMLFile();
	BOOL ModifyNode(CString strTagName, CString strContent, DWORD dwNodePtr);
	BOOL SaveXmlFile(CString strTarget);
	BOOL LoadXmlFile(CString strXMLFile);
	BOOL FindNodeByTag(CString &strErr, CString strTagName, CString strContent, PDWORD pRetBuf, int &nCount, DWORD dwParent=0);
	CXMLControl();
	virtual ~CXMLControl();

private:
	CBasicClass m_basicoper;
	CString	m_strFileName;
	CString m_strError;
	MSXML2::IXMLDOMDocumentPtr m_pDoc;

};

#endif // !defined(AFX_XMLCONTROL_H__4CCD1197_00B7_4847_BFF4_189280407ABA__INCLUDED_)
