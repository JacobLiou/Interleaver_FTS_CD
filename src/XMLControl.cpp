// XMLControl.cpp: implementation of the CXMLControl class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "XMLControl.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CXMLControl::CXMLControl()
{
	m_pDoc = NULL;
	m_strFileName.Empty();
}

CXMLControl::~CXMLControl()
{
	
}

BOOL CXMLControl::FindNodeByTag(CString &strErr, CString strTagName, CString strContent, PDWORD pRetBuf, int &nCount, DWORD dwParent)
{
	try
	{
		if (m_pDoc == NULL)
			throw "请先选择xml文件!";
		
		//MSXML2::IXMLDOMNodePtr pNodePtr = NULL;
		MSXML2::IXMLDOMNodePtr pNodePtr = NULL;
		MSXML2::IXMLDOMNodeListPtr pNodeList = NULL;
		HRESULT hr;
		if (dwParent == 0)
			//hr = m_pDoc->get_childNodes(&pNodeList);
			pNodePtr = m_pDoc->selectSingleNode("//");
		else
			//hr = pNodePtr->get_childNodes(&pNodeList);
			pNodePtr.Attach((MSXML2::IXMLDOMNode*)dwParent);
		
		//if (!SUCCEEDED(hr))
		if (pNodePtr == NULL)
			throw "无法读取xml文件内容";
		
		hr = pNodePtr->get_childNodes(&pNodeList);
		if (!SUCCEEDED(hr))
			throw "无法读取xml文件内容";
		
		long lListItem;
		hr = pNodeList->get_length(&lListItem);
		if (!SUCCEEDED(hr))
			throw "无法读取xml文件内容";
		
		nCount = 0;
		for (long i = 0; i < lListItem; i++)
		{
			MSXML2::IXMLDOMNodePtr pCurNodePtr = NULL;
			hr = pNodeList->get_item(i, &pCurNodePtr);
			if (!SUCCEEDED(hr))
				throw "无法读取xml文件内容";
			
			BSTR bstrTemp;
			CString	strTemp;
			if (strTagName.Compare("BaseName") == 0)
			{
				pCurNodePtr->get_baseName(&bstrTemp);
				if (!SUCCEEDED(hr))
					throw "无法读取xml文件内容";
				strTemp = bstrTemp;
			}
			else
			{
				MSXML2::IXMLDOMNamedNodeMapPtr pAttrMap = NULL;
				hr = pCurNodePtr->get_attributes(&pAttrMap);
				if (!SUCCEEDED(hr))
					throw "无法读取xml文件内容";
				
				MSXML2::IXMLDOMNodePtr pAttrNode = pAttrMap->getNamedItem(strTagName.AllocSysString());
				if (pAttrNode == NULL)
					strTemp.Empty();
				else
				{
					VARIANT	varValue;
					hr = pAttrNode->get_nodeValue(&varValue);
					if (!SUCCEEDED(hr))
						throw "无法读取xml文件内容";
					strTemp = varValue.bstrVal;
				}
			}
			
			if (strTemp.Compare(strContent) == 0)
				pRetBuf[nCount++] = (DWORD)pCurNodePtr.Detach();
		}
		
		pNodePtr.Detach();
		return TRUE;
	}
	
	catch (LPTSTR lpErrMsg)
	{
		strErr = (lpErrMsg);
		return FALSE;
	}
}

BOOL CXMLControl::LoadXmlFile(CString strXMLFile)
{
	HRESULT hr = m_pDoc.CreateInstance(__uuidof(MSXML2::DOMDocument));
	if (!SUCCEEDED(hr))
		return FALSE;
	
	if (VARIANT_FALSE == m_pDoc->load(strXMLFile.AllocSysString()))
		return FALSE;
	
	m_strFileName = strXMLFile;
	return TRUE;
}

/////////////////////////////////////////////////////////////////////
//函数说明：
//    根据node标识获得node
//Add by wanxin
//Time:20140411
/////////////////////////////////////////////////////////////////////
CComPtr<MSXML2::IXMLDOMNode> CXMLControl::getXmlNodebyTag(CString activitylevel)
{
	CComPtr<MSXML2::IXMLDOMElement> spRootEle;
	CComPtr<MSXML2::IXMLDOMNode> spNodeAttrib;
	CComPtr<MSXML2::IXMLDOMNode> spNode;
	CComPtr<MSXML2::IXMLDOMNodeList> spNodeList;
	m_pDoc->get_documentElement(&spRootEle); //根节点
	spRootEle->get_childNodes(&spNodeList); //子节点列表
	
	long nLen;
	spNodeList->get_length(&nLen); //子节点数
	for (long i = 0; i != nLen; ++i) //遍历子节点
	{
		CComPtr<MSXML2::IXMLDOMNode> spNodeTemp;
		spNodeList->get_item(i, &spNodeTemp);
		
		MSXML2::DOMNodeType eNodeType;
		spNodeTemp->get_nodeType(&eNodeType);
		CString str;
		CComBSTR bsNodeName;
		spNodeTemp->get_nodeName(&bsNodeName);
		str = (char*)(_bstr_t)bsNodeName;
		if(activitylevel == str)
		{
			spNode = spNodeTemp;
			break;
		}
	}
	return spNode;
	
}


/////////////////////////////////////////////////////////////////////
//函数说明：
//    根据属性获得node
//Add by wanxin
//Time:20140411
/////////////////////////////////////////////////////////////////////
CComPtr<MSXML2::IXMLDOMNode> CXMLControl::getXmlNodebyAttribute(CString activitylevel)
{
	
	CComPtr<MSXML2::IXMLDOMElement> spRootEle;
	CComPtr<MSXML2::IXMLDOMNode> spNodeAttrib;
	CComPtr<MSXML2::IXMLDOMNode> spNode;
	CComPtr<MSXML2::IXMLDOMNodeList> spNodeList;
	m_pDoc->get_documentElement(&spRootEle); //根节点
	spRootEle->get_childNodes(&spNodeList); //子节点列表
	
	long nLen;
	spNodeList->get_length(&nLen); //子节点数
	for (long i = 0; i != nLen; ++i) //遍历子节点
	{
		
		spNodeList->get_item(i, &spNode);
		
		MSXML2::DOMNodeType eNodeType;
		spNode->get_nodeType(&eNodeType);
		if (eNodeType == MSXML2::NODE_ELEMENT) //只有NODE_ELEMENT类型才能包含有属性和子节点
		{
			//递归遍历节点属性
			CComPtr<MSXML2::IXMLDOMNamedNodeMap> spNameNodeMap;
			spNode->get_attributes(&spNameNodeMap);
			long nLength;
			spNameNodeMap->get_length(&nLength);
			for (long i = 0; i != nLength; ++i)
			{
				//注意属性也是一个IXMLDOMNode
				spNameNodeMap->get_item(i, &spNodeAttrib);
				//CString str = spNodeAttrib->get_nodeValue("type");
				CString str;
				VARIANT varVal;
				spNodeAttrib->get_nodeValue(&varVal);
				str = (char*)(_bstr_t)varVal;
				if(activitylevel == str)
				{
					break;
				}
				
			}
			break;
		}
	}
	return spNode;
}




BOOL CXMLControl::SaveXmlFile(CString strTarget)
{
	if (m_pDoc != NULL)
	{
		HRESULT hr = m_pDoc->save(strTarget.AllocSysString());
		if (!SUCCEEDED(hr))
			return FALSE;
	}
	
	return TRUE;
}

BOOL CXMLControl::ModifyNode(CString strTagName, CString strContent, DWORD dwNodePtr)
{
	BOOL bSuccessful = FALSE;
	
	try
	{
		if (m_pDoc == NULL)
			throw "请先选择xml文件!";
		
		MSXML2::IXMLDOMNodePtr pNodePtr;
		pNodePtr.Attach((MSXML2::IXMLDOMNode*)dwNodePtr);
		HRESULT hr;
		
		if (strTagName.Compare("BaseName") == 0)
		{
			
		}
		else if (strTagName.Compare("NodeValue") == 0)
		{
			VARIANT varNodeValue;
			varNodeValue.vt = VT_BSTR;
			varNodeValue.bstrVal = strContent.AllocSysString();
			hr = pNodePtr->put_nodeTypedValue(varNodeValue);
			if (!SUCCEEDED(hr))
				throw "无法读取xml文件内容";
		}
		else
		{
			MSXML2::IXMLDOMNamedNodeMapPtr pAttrMap = NULL;
			hr = pNodePtr->get_attributes(&pAttrMap);
			if (!SUCCEEDED(hr))
				throw "无法读取xml文件内容";
			
			MSXML2::IXMLDOMNodePtr pAttrNode = pAttrMap->getNamedItem(strTagName.AllocSysString());
			if (pAttrNode == NULL)
				throw "无法读取xml文件内容";
			else
			{
				VARIANT	varValue;
				varValue.vt = VT_BSTR;
				varValue.bstrVal = strContent.AllocSysString();
				hr = pAttrNode->put_nodeValue(varValue);
				if (!SUCCEEDED(hr))
					throw "无法读取xml文件内容";
			}
		}
		
		pNodePtr.Detach();
		bSuccessful =  TRUE;
	}	
	catch (LPTSTR lpErrMsg)
	{
		m_strError = lpErrMsg;
		bSuccessful = FALSE;
	}
	return bSuccessful;
}

BOOL CXMLControl::CloseXMLFile()
{
	BOOL	bFun = TRUE;
	if (m_pDoc != NULL)
	{
		HRESULT hr = m_pDoc->save(m_strFileName.AllocSysString());
		//		m_pDoc = NULL;
		if (SUCCEEDED(hr))
			bFun = TRUE;
		else
			bFun = FALSE;
	}
	
	return bFun;
}
////////////////////////////////////////////////////////////////
//函数说明：
//    根据节点名称获得节点Value值
//Add by wanxin
//Time:20140410
////////////////////////////////////////////////////////////////
BOOL CXMLControl::GetNodeValueByTag(CString strTag,CString &strValue)
{
	CString strTemp;
	CComPtr<MSXML2::IXMLDOMNode>  spnode = NULL;
	try
	{
        spnode = getXmlNodebyTag(strTag);
		if (spnode == NULL) 
		{
            return FALSE;
		}
		
		//节点值
		VARIANT varVal;
		spnode->get_nodeTypedValue(&varVal);
		strValue = (char*)(_bstr_t)varVal;
		
	}
	catch (...)
	{
		return FALSE;		
	}
	return TRUE;
}

BOOL CXMLControl::GetNodeAttr(CString strAttrTag, CString &strContent, DWORD dwNodePtr)
{
	BOOL bSuccessful = FALSE;
	try
	{
		MSXML2::IXMLDOMNodePtr pNodePtr = NULL;
		MSXML2::IXMLDOMNodeListPtr pNodeList = NULL;
		HRESULT hr;
		pNodePtr.Attach((MSXML2::IXMLDOMNode*)dwNodePtr);
		
		if (pNodePtr == NULL)
			throw "无法读取xml文件内容";
		
		if (strAttrTag.Compare("BaseName") == 0)
		{
			BSTR	bstrBaseName;
			hr = pNodePtr->get_baseName(&bstrBaseName);
			if (!SUCCEEDED(hr))
				throw "无法读取xml文件内容";
			strContent = bstrBaseName;
		}
		else if (strAttrTag.Compare("NodeValue") == 0)
		{
			VARIANT varValue;
			hr = pNodePtr->get_nodeTypedValue(&varValue);
			if (!SUCCEEDED(hr))
				throw "无法读取xml文件内容";
			
			strContent = VAR2Cstr(varValue);
		}
		else
		{
			MSXML2::IXMLDOMNamedNodeMapPtr pAttrMap = NULL;
			hr = pNodePtr->get_attributes(&pAttrMap);
			if (!SUCCEEDED(hr))
				throw "无法读取xml文件内容";
			
			MSXML2::IXMLDOMNodePtr pAttrNode = pAttrMap->getNamedItem(strAttrTag.AllocSysString());
			if (pAttrNode == NULL)
				throw "无法读取xml文件内容";
			else
			{
				VARIANT	varValue;
				hr = pAttrNode->get_nodeValue(&varValue);
				if (!SUCCEEDED(hr))
					throw "无法读取xml文件内容";
				strContent = VAR2Cstr(varValue);
			}
		}
		
		pNodePtr.Detach();
		bSuccessful =  TRUE;
	}	
	catch (LPTSTR lpErrMsg)
	{
		m_strError = lpErrMsg;
		bSuccessful = FALSE;
	}
	return bSuccessful;
}

CString CXMLControl::VAR2Cstr(VARIANT varValue)
{
	CString	strRet;
	switch(varValue.vt)
    { /* vt */
	case VT_BSTR:
		strRet = varValue.bstrVal;
		break;
	case VT_I4:
		//s.Format(_T("%d"), va->lVal);
		//return s;
		strRet.Format("%d", varValue.lVal);
		break;
	case VT_R8:
		strRet.Format(_T("%f"), varValue.dblVal);
		break;
		// add more and more
	default:
		strRet.Empty();
		break;
	} /* vt */
	
	return strRet;
}

BOOL CXMLControl::GetHtmlSource(CString strURL, CString strDataFile, int nCodeType)
{
	IXMLHTTPRequestPtr xmlrequest;
	_variant_t varp(false);
	BSTR bstrbody;
	DWORD	dwCodeLen;
	TCHAR	*ptStr =NULL;
	BOOL bSuccessful = FALSE;
	
	try
	{
		xmlrequest.CreateInstance("MSXML2.XMLHTTP");	
		xmlrequest->open(_bstr_t("GET"), _bstr_t(strURL.AllocSysString()),varp);
		xmlrequest->send();
		
		xmlrequest->get_responseText(&bstrbody);
		dwCodeLen = WideCharToMultiByte(nCodeType, NULL, bstrbody, -1, NULL, NULL, 0, FALSE);
		if (ptStr ==NULL)
		{
			ptStr = new TCHAR[dwCodeLen];
		}
		
		WideCharToMultiByte(nCodeType, NULL, bstrbody, -1, ptStr, dwCodeLen, NULL, FALSE);
		CStdioFile file;
		//if (-1 == GetFileAttributes(FileName))
		if(!file.Open(strDataFile, CFile::typeBinary|CFile::modeCreate|CFile::modeWrite))
		{
			throw"创建XML文件错误";
		}
		
		file.Write(ptStr, sizeof(TCHAR)*dwCodeLen-1);
		
		file.Close();
		bSuccessful = TRUE;
	}
	catch (char *pstrMsg)
	{
        m_strError = pstrMsg;
		bSuccessful = FALSE;
	}
	catch (...)
	{
        m_strError = "其他未知错误";
		bSuccessful = FALSE;
	}
	
	if (ptStr!=NULL)
	{
		delete [] ptStr;
		ptStr = NULL;
	}
	
	return bSuccessful;
	
}
////////////////////////////////////////////////////////////////////
//函数说明：
//    获得错误信息
//Add by wanxin
//Time:20140410
////////////////////////////////////////////////////////////////////
CString CXMLControl::GetErrorMsg()
{
	return m_strError;
}

BOOL CXMLControl::GetUSERInfoFromPaperless(LPCSTR lpstrURL)
{
	BOOL bSuccessful =FALSE;
	CString strFileName;
	CString strURL,strTemp;
	
	try
	{
		strTemp = m_basicoper.ExtractFilePath();
		
		strFileName.Format("%s\\user_temp.xml",strTemp);
		strURL = lpstrURL;
		//获得XML模板文件
		if (!GetHtmlSource(strURL,strFileName))
		{
			throw"从无纸化系统获得模板信息错误";
		}
        //加载XML模板文件
		if (!LoadXmlFile(strFileName))
		{
			throw"加载下载模板错误";
		}
		if (!GetNodeValueByTag("STATUS",strTemp))
		{
			throw"从模板中解析STATUS错误";
		}
		if (atoi(strTemp)==0) 
		{
			bSuccessful = FALSE;
		}
		else
		{
			bSuccessful = TRUE;

		}
		
		
	
		
	}
	catch (char *pstrMsg)
	{
        m_strError = pstrMsg;
		bSuccessful = FALSE;
		
	}
	catch (...)
	{
        m_strError = "其他未知错误";
		bSuccessful = FALSE;
	}
	
    return bSuccessful;
}
////////////////////////////////////////////////////////////////////
//函数说明：
//    通过SN从无纸化上获得PN
//Add by wanxin
//Time:20140427
////////////////////////////////////////////////////////////////////
BOOL CXMLControl::GetProductInfoFromPaperless(LPCSTR lpstrURL, pAtdSNInfo pInfo)
{
	BOOL bSuccessful =FALSE;
	CString strFileName;
	CString strURL,strTemp;
	
	try
	{
		strTemp = m_basicoper.ExtractFilePath();
		
		strFileName.Format("%s\\temp.xml",strTemp);
		strURL = lpstrURL;
		//获得XML模板文件
		if (!GetHtmlSource(strURL,strFileName))
		{
			throw"从无纸化系统获得模板信息错误";
		}
        //加载XML模板文件
		if (!LoadXmlFile(strFileName))
		{
			throw"加载下载模板错误";
		}
		if (!GetNodeValueByTag("PN",strTemp))
		{
			throw"从模板中解析PN错误";
		}
		pInfo->strPN = strTemp;
		
		if (!GetNodeValueByTag("PC",strTemp))
		{
			throw"从模板中解析PC错误";
		}
		pInfo->strPC = strTemp;
		
		if (!GetNodeValueByTag("PT",strTemp))
		{
			throw"从模板中解析PT错误";
		}
		pInfo->strPT = strTemp;
		
		if (!GetNodeValueByTag("SpecNo",strTemp))
		{
			throw"从模板中解析SpecNo错误";
		}
		pInfo->strSpecNo = strTemp;
		
		if (!GetNodeValueByTag("Spec",strTemp))
		{
			throw"从模板中解析Spec错误";
		}
		pInfo->strSpec = strTemp;
		
		if (!GetNodeValueByTag("SO",strTemp))
		{
			throw"从模板中解析SO错误";
		}
		pInfo->strSO = strTemp;
		
		if (!GetNodeValueByTag("PROCESS_TYPE",strTemp))
		{
			throw"从模板中解析PROCESS_TYPE错误";
		}
		pInfo->strProcessType = strTemp;
		
		if (!GetNodeValueByTag("PROCESS_TYPE_UP",strTemp))
		{
			throw"从模板中解析PROCESS_TYPE_UP错误";
		}
		pInfo->strUpProcessType = strTemp;
		bSuccessful = TRUE;
	}
	catch (char *pstrMsg)
	{
        m_strError = pstrMsg;
		bSuccessful = FALSE;
		
	}
	catch (...)
	{
        m_strError = "其他未知错误";
		bSuccessful = FALSE;
	}
	
    return bSuccessful;
}


////////////////////////////////////////////////////////////////////
//函数说明：
//    通过SN从无纸化上获得PN
//Add by wanxin
//Time:20140410
////////////////////////////////////////////////////////////////////
BOOL CXMLControl::GetPNBySNFromPaperless(LPCSTR lpstrURL, CString& lpstrPN)
{
	BOOL bSuccessful =FALSE;
	CString strFileName;
	CString strURL,strTemp;
	
	try
	{
		strTemp = m_basicoper.ExtractFilePath();
		
		strFileName.Format("%s\\temp.xml",strTemp);
		strURL = lpstrURL;
		//获得XML模板文件
		if (!GetHtmlSource(strURL,strFileName))
		{
			throw"从无纸化系统获得模板信息错误";
		}
        //加载XML模板文件
		if (!LoadXmlFile(strFileName))
		{
			throw"加载下载模板错误";
		}
		if (!GetNodeValueByTag("PN",strTemp))
		{
			throw"从模板中解析PN错误";
		}
		lpstrPN = strTemp;
		bSuccessful = TRUE;
	}
	catch (char *pstrMsg)
	{
        m_strError = pstrMsg;
		bSuccessful = FALSE;
		
	}
	catch (...)
	{
        m_strError = "其他未知错误";
		bSuccessful = FALSE;
	}
	
    return bSuccessful;
}




//节点处理函数
//void CXMLControl::ProcessNode( LPCSTR lpstrTag,CComPtr<IXMLDOMNode>& spNode)
//{
//	CComBSTR bsNodeName;
//	spNode->get_nodeName(&bsNodeName); //节点名
//	AfxMessageBox(_bstr_t(bsNodeName));
//	CComVariant varVal;
//	spNode->get_nodeTypedValue(&varVal); //节点值
//	AfxMessageBox(_bstr_t(varVal.bstrVal));
//	
//	DOMNodeType eNodeType;
//	spNode->get_nodeType(&eNodeType);
//	if (eNodeType == NODE_ELEMENT) //只有NODE_ELEMENT类型才能包含有属性和子节点
//	{
//		//递归遍历节点属性
//		CComPtr<IXMLDOMNamedNodeMap> spNameNodeMap;
//		spNode->get_attributes(&spNameNodeMap);
//		long nLength;
//		spNameNodeMap->get_length(&nLength);
//		for (long i = 0; i != nLength; ++i)
//		{
//			CComPtr<IXMLDOMNode> spNodeAttrib; //注意属性也是一个IXMLDOMNode
//			spNameNodeMap->get_item(i, &spNodeAttrib);
//			ProcessNode(spNodeAttrib);
//		}
//		
//		//递归遍历子节点
//		CComPtr<IXMLDOMNodeList> spNodeList;
//		spNode->get_childNodes(&spNodeList);
//		spNodeList->get_length(&nLength);
//		for (i = 0; i != nLength; ++i)
//		{
//			CComPtr<IXMLDOMNode> spChildNode;
//			spNodeList->get_item(i, &spChildNode);
//			ProcessNode(spChildNode);
//		}
//	}
//}
////////////////////////////////////////////////////////////////////
//函数说明：
//    根据节点名称获得对应子节点信息
//Add by wanxin
//Time:20140508
////////////////////////////////////////////////////////////////////
void CXMLControl::ProcessChildNodeByTag(LPCSTR lpstrTag,CComPtr<MSXML2::IXMLDOMElement> spRootNode,CComPtr<MSXML2::IXMLDOMNode>& spChildNode)
{
	CComPtr<MSXML2::IXMLDOMElement> spRootEle;
	CComPtr<MSXML2::IXMLDOMNode> spNodeAttrib;
	
	CComPtr<MSXML2::IXMLDOMNodeList> spNodeList;
	long nLen;	
	CString str0;
	
	spRootNode->get_childNodes(&spNodeList); //子节点列表
	
	spNodeList->get_length(&nLen); 
	for (long i = 0; i != nLen; ++i) //遍历子节点
	{
		CComPtr<MSXML2::IXMLDOMNode> spNode;
		spNodeList->get_item(i, &spNode);
		
		CComBSTR bsNodeName;
		spNode->get_nodeName(&bsNodeName);
		str0 = (char*)(_bstr_t)bsNodeName;
		if (str0 == lpstrTag)
		{
			spChildNode = spNode;
			break;
		}	
	}
}
////////////////////////////////////////////////////////////////////
//函数说明：
//    根据节点名称、属性获得对应子节点信息
//Add by wanxin
//Time:20140508
////////////////////////////////////////////////////////////////////
void CXMLControl::ProcessChildNodeByTagValue(LPCSTR lpstrTag,LPCSTR lpValue,CComPtr<MSXML2::IXMLDOMNode> spRootNode,CComPtr<MSXML2::IXMLDOMNode>& spChildNode)
{
	CComPtr<MSXML2::IXMLDOMElement> spRootEle;
	CComPtr<MSXML2::IXMLDOMNode> spNodeAttrib;
	
	CComPtr<MSXML2::IXMLDOMNodeList> spNodeList;
	long nLen;	
	CString str0,str1;
	CString strTemp;
	strTemp = lpstrTag;
	BOOL bFind =FALSE;
	
	spRootNode->get_childNodes(&spNodeList); //子节点列表
	
	spNodeList->get_length(&nLen); 
	
	for (long i = 0; i != nLen; ++i) //遍历子节点
	{
		bFind =FALSE;
		CComPtr<MSXML2::IXMLDOMNode> spNode;
		spNodeList->get_item(i, &spNode);
		spChildNode = spNode; 
		
		CComBSTR bsNodeName;
		spNode->get_nodeName(&bsNodeName);
		str0 = (char*)(_bstr_t)bsNodeName;
		str0.MakeLower();
		strTemp = lpstrTag;
		strTemp.MakeLower();
		
		if (str0 == strTemp)  //先判断节点名称
		{
			MSXML2::DOMNodeType eNodeType;
			spNode->get_nodeType(&eNodeType);
			if (eNodeType == MSXML2::NODE_ELEMENT) //只有NODE_ELEMENT类型才能包含有属性和子节点
			{
				//递归遍历节点属性
				CComPtr<MSXML2::IXMLDOMNamedNodeMap> spNameNodeMap;
				spNode->get_attributes(&spNameNodeMap);
				long nLength;
				spNameNodeMap->get_length(&nLength);
				for (long i = 0; i != nLength; ++i)
				{
					CComPtr<MSXML2::IXMLDOMNode> spNodeAttrib; //注意属性也是一个IXMLDOMNode
					spNameNodeMap->get_item(i, &spNodeAttrib);
					
					VARIANT	varValue;
					CString str1;
					spNodeAttrib->get_nodeValue(&varValue);
					str1 = varValue.bstrVal;
					str1.MakeLower();
					strTemp =lpValue;
					strTemp.MakeLower();
					
					if (str1 == strTemp) //判断属性名称
					{
						bFind = TRUE;
						break;
					}
				}
			}
			
		}
		if (bFind == TRUE) 
		{
			break;
		}
		
		
	}
}

BOOL CXMLControl::GetParamInfoFromeSPEC(LPCSTR lpstrXML,pTestInfoSPEC pData)
{
    	BOOL bSuccessful =FALSE;
	CString strFileName;
	CString strURL,strTemp;
	CString strPortName;
	int nCount=0;
	int nPortCount;
	try
	{
		
		strFileName = lpstrXML;
        //加载XML模板文件
		if (!LoadXmlFile(strFileName))
		{
			throw"加载下载模板错误";
		}
	    	if (!GetNodeValueByTag("SPECNO",pData->strSpecNo))
				{
					throw"从模板中解析SpecNo错误";
				
				}
				if (!GetNodeValueByTag("PN",pData->strPN))
				{
					throw"从模板中解析PN错误";
					
				}
		for (int nIndex=0;nIndex < 2;nIndex++)
		{
			nCount= 0;
			if (nIndex==0) 
			{
				strPortName="Com-To-Even";
			}
			else
			{
                strPortName="Com-To-Odd";
			}
		
			
			CComPtr<MSXML2::IXMLDOMElement> spRootEle;
			
			CComPtr<MSXML2::IXMLDOMNode> spNodeAttrib;
			CComPtr<MSXML2::IXMLDOMNode> spNode;
			
			long nLen;		
			m_pDoc->get_documentElement(&spRootEle); //根节点
			
            CComPtr<MSXML2::IXMLDOMNode> spChild0;
			//获得第一级子节点
			ProcessChildNodeByTag("WDM",spRootEle,spChild0); 
			CComPtr<MSXML2::IXMLDOMNode> spChild1;
			//获得第二级子节点
			ProcessChildNodeByTagValue("Temperature","room",spChild0,spChild1); 
			//获得第三级子节点
            CComPtr<MSXML2::IXMLDOMNode> spChild2;
			ProcessChildNodeByTagValue(strPortName,strPortName,spChild1,spChild2);
			//ProcessChildNodeByTagValue(strPortName,lpstrStepCaption,spChild1,spChild2);
			//第三级子节点下所有节点都名称即为测试参数
			CComPtr<MSXML2::IXMLDOMNodeList> spNodeList;
			spChild2->get_childNodes(&spNodeList); //子节点列表
			
			spNodeList->get_length(&nLen); 
			pData->nParamCount = nLen; //参数个数
			
			for (long i = 0; i != nLen; ++i) //遍历子节点
			{
				CComPtr<MSXML2::IXMLDOMNode> spChildNode; //第四级级子节点
				spNodeList->get_item(i, &spChildNode);
				
				CString str;
				CComBSTR bsNodeName;
				spChildNode->get_nodeName(&bsNodeName);
				str = (char*)(_bstr_t)bsNodeName;
                pData->strParaName[i] = str; //参数名称
				
				MSXML2::DOMNodeType eNodeType;
				spChildNode->get_nodeType(&eNodeType);
				if (eNodeType == MSXML2::NODE_ELEMENT) //只有NODE_ELEMENT类型才能包含有属性和子节点
				{
					//递归遍历节点属性
					CComPtr<MSXML2::IXMLDOMNamedNodeMap> spNameNodeMap;
					spChildNode->get_attributes(&spNameNodeMap);
					long nLength;
					spNameNodeMap->get_length(&nLength);
					for (long j = 0; j != nLength; ++j)
					{
						CComPtr<MSXML2::IXMLDOMNode> spNodeAttrib; //注意属性也是一个IXMLDOMNode
						spNameNodeMap->get_item(j, &spNodeAttrib);
						
						VARIANT	varValue;
						CString str1;
						spNodeAttrib->get_nodeName(&bsNodeName);
						str1 = (char*)(_bstr_t)bsNodeName;
						
						
						if (str1 == "RESULT")
						{
							pData->dblpara[nIndex][i]  = 0.0;
							spNodeAttrib->get_nodeValue(&varValue);
							str1 = varValue.bstrVal;
							pData->dblpara[nIndex][i] = atof(str1);
							
						}					
						
					}
				}
			}
		}
		if (!CloseXMLFile())
		{
			throw"保存XML模板错误";
		}
		bSuccessful = TRUE;
	}
	catch (char *pstrMsg)
	{
        m_strError = pstrMsg;
		bSuccessful = FALSE;
		
	}
	catch (...)
	{
        m_strError = "其他未知错误";
		bSuccessful = FALSE;
	}
	
    return bSuccessful;
}
////////////////////////////////////////////////////////////////////
//函数说明：
//    从XML中根据节点名称、步骤名称解析XML获得参数信息
//Add by wanxin
//Time:20140410
////////////////////////////////////////////////////////////////////
BOOL CXMLControl::GetStepParamInfoFromePaperless(bool bAllCH,LPCSTR lpstrXML, LPCSTR lpstrStepCaption,LPCSTR lpTemp,pTestStepShowInfo pData)
{
	
	BOOL bSuccessful =FALSE;
	CString strFileName;
	CString strURL,strTemp;
	CString strPortName;
	int nCount=0;
	int nPortCount;
	try
	{
		
		strFileName = lpstrXML;
        //加载XML模板文件
		if (!LoadXmlFile(strFileName))
		{
			throw"加载下载模板错误";
		}
		if (bAllCH)
		{
			if (pData->nPortCount>4) 
			{
				nPortCount=pData->nPortCount+1;
				pData->stData[pData->nPortCount].strPortName="Mux-Port5";
			}
			else if (pData->nPortCount<4)
			{
				nPortCount=pData->nPortCount+96;
				for (int nfreq=0;nfreq<48;nfreq++)
				{
					if (NULL==StrStrI(pData->stData[0].strPortName,"odd")) 
					{
						strTemp.Format("%s-%d",pData->stData[0].strPortName,191300+nfreq*100);
						pData->stData[nfreq+50].strPortName=strTemp;
						strTemp.Format("%s-%d",pData->stData[1].strPortName,191350+nfreq*100);
						pData->stData[nfreq+2].strPortName=strTemp;
					}
					else
					{
						strTemp.Format("%s-%d",pData->stData[0].strPortName,191350+nfreq*100);
						pData->stData[nfreq+2].strPortName=strTemp;
						
						strTemp.Format("%s-%d",pData->stData[1].strPortName,191300+nfreq*100);
						pData->stData[nfreq+50].strPortName=strTemp;
						
					}
				}
			}
			else 
			{
				nPortCount=pData->nPortCount+96*2;
				pData->stData[98].strPortName=pData->stData[2].strPortName;
				pData->stData[99].strPortName=pData->stData[3].strPortName;
				for (int nfreq=0;nfreq<48;nfreq++)
				{
					if (NULL==StrStrI(pData->stData[0].strPortName,"odd")) 
					{
						strTemp.Format("%s-%d",pData->stData[0].strPortName,191300+nfreq*100);
						pData->stData[nfreq+50].strPortName=strTemp;
						strTemp.Format("%s-%d",pData->stData[1].strPortName,191350+nfreq*100);
						pData->stData[nfreq+2].strPortName=strTemp;
					}
					else
					{
						strTemp.Format("%s-%d",pData->stData[0].strPortName,191350+nfreq*100);
						pData->stData[nfreq+2].strPortName=strTemp;
						
						strTemp.Format("%s-%d",pData->stData[1].strPortName,191300+nfreq*100);
						pData->stData[nfreq+50].strPortName=strTemp;
						
					}
				}
				int nfreq = 0;
				for ( nfreq=0;nfreq<48;nfreq++)
				{
					if (NULL==StrStrI(pData->stData[98].strPortName,"odd")) 
					{
						strTemp.Format("%s-%d",pData->stData[98].strPortName,191300+nfreq*100);
						pData->stData[nfreq+148].strPortName=strTemp;
						strTemp.Format("%s-%d",pData->stData[99].strPortName,191350+nfreq*100);
						pData->stData[nfreq+100].strPortName=strTemp;
					}
					else
					{
						strTemp.Format("%s-%d",pData->stData[98].strPortName,191350+nfreq*100);
						pData->stData[nfreq+100].strPortName=strTemp;
						
						strTemp.Format("%s-%d",pData->stData[99].strPortName,191300+nfreq*100);
						pData->stData[nfreq+148].strPortName=strTemp;
						
					}
				}
			}
		}	
		else
		{
			nPortCount=pData->nPortCount;
		}
		for (int nIndex=0;nIndex < nPortCount;nIndex++)
		{
			nCount= 0;
			strPortName = pData->stData[nIndex].strPortName;
			
			CComPtr<MSXML2::IXMLDOMElement> spRootEle;
			
			CComPtr<MSXML2::IXMLDOMNode> spNodeAttrib;
			CComPtr<MSXML2::IXMLDOMNode> spNode;
			
			long nLen;		
			m_pDoc->get_documentElement(&spRootEle); //根节点
			
            CComPtr<MSXML2::IXMLDOMNode> spChild0;
			//获得第一级子节点
			ProcessChildNodeByTag("WDM",spRootEle,spChild0); 
			CComPtr<MSXML2::IXMLDOMNode> spChild1;
			//获得第二级子节点
			ProcessChildNodeByTagValue("Temperature",lpTemp,spChild0,spChild1); 
			//获得第三级子节点
            CComPtr<MSXML2::IXMLDOMNode> spChild2;
			ProcessChildNodeByTagValue(strPortName,strPortName,spChild1,spChild2);
			//ProcessChildNodeByTagValue(strPortName,lpstrStepCaption,spChild1,spChild2);
			//第三级子节点下所有节点都名称即为测试参数
			CComPtr<MSXML2::IXMLDOMNodeList> spNodeList;
			spChild2->get_childNodes(&spNodeList); //子节点列表
			
			spNodeList->get_length(&nLen); 
			pData->stData[nIndex].nParamCount = nLen; //参数个数
			
			for (long i = 0; i != nLen; ++i) //遍历子节点
			{
				CComPtr<MSXML2::IXMLDOMNode> spChildNode; //第四级级子节点
				spNodeList->get_item(i, &spChildNode);
				
				CString str;
				CComBSTR bsNodeName;
				spChildNode->get_nodeName(&bsNodeName);
				str = (char*)(_bstr_t)bsNodeName;
                pData->stData[nIndex].stParamDef[i].strName = str; //参数名称
				
				MSXML2::DOMNodeType eNodeType;
				spChildNode->get_nodeType(&eNodeType);
				if (eNodeType == MSXML2::NODE_ELEMENT) //只有NODE_ELEMENT类型才能包含有属性和子节点
				{
					//递归遍历节点属性
					CComPtr<MSXML2::IXMLDOMNamedNodeMap> spNameNodeMap;
					spChildNode->get_attributes(&spNameNodeMap);
					long nLength;
					spNameNodeMap->get_length(&nLength);
					for (long i = 0; i != nLength; ++i)
					{
						CComPtr<MSXML2::IXMLDOMNode> spNodeAttrib; //注意属性也是一个IXMLDOMNode
						spNameNodeMap->get_item(i, &spNodeAttrib);
						
						VARIANT	varValue;
						CString str1;
						spNodeAttrib->get_nodeName(&bsNodeName);
						str1 = (char*)(_bstr_t)bsNodeName;
						
						
						if (str1 == "passband")
						{
							pData->stData[nIndex].stParamDef[nCount].dbBandWidth = 0.0;
							spNodeAttrib->get_nodeValue(&varValue);
							str1 = varValue.bstrVal;
							pData->stData[nIndex].stParamDef[nCount].dbBandWidth = atof(str1);
							pData->stData[nIndex].stParamDef[nCount].strBandWidth=str1;
						}
						else if (str1 == "MIN") //判断属性名称，获得最大、最小阈值
						{							
							pData->stData[nIndex].stParamDef[nCount].dbMin = 0.0;
							spNodeAttrib->get_nodeValue(&varValue);
							str1 = varValue.bstrVal;
							pData->stData[nIndex].stParamDef[nCount].dbMin = atof(str1);							
						}	
						else if (str1 =="MAX")
						{
							pData->stData[nIndex].stParamDef[nCount].dbMax = 0.0;
							spNodeAttrib->get_nodeValue(&varValue);
							str1 = varValue.bstrVal;
							pData->stData[nIndex].stParamDef[nCount].dbMax=atof(str1);
							nCount++;
							break;
						}
						
					}
				}
			}
		}
		if (!CloseXMLFile())
		{
			throw"保存XML模板错误";
		}
		bSuccessful = TRUE;
	}
	catch (char *pstrMsg)
	{
        m_strError = pstrMsg;
		bSuccessful = FALSE;
		
	}
	catch (...)
	{
        m_strError = "其他未知错误";
		bSuccessful = FALSE;
	}
	
    return bSuccessful;
}
////////////////////////////////////////////////////////////////////
//函数说明：
//    保存预调数据到XML文件中
//Add by wanxin
//Time:20140515
////////////////////////////////////////////////////////////////////
BOOL CXMLControl::SaveDataToXmlByTagForPreAdjust(LPCSTR lpstrXML,LPCSTR lpstrStepCaption,LPCSTR lpTemp,pTestStepShowInfo pData)
{
	BOOL bSuccessful =FALSE;
	CString strFileName;
	CString strURL,strTemp;
	CString strPortName;
	HRESULT hr;
	
	try
	{
		
		strFileName = lpstrXML;
        //加载XML模板文件
		if (!LoadXmlFile(strFileName))
		{
			throw"加载下载模板错误";
		}
		CComPtr<MSXML2::IXMLDOMElement> spRootEle;
		
		CComPtr<MSXML2::IXMLDOMNode> spNodeAttrib;
		CComPtr<MSXML2::IXMLDOMNode> spNode;
		
		long nLen;		
		m_pDoc->get_documentElement(&spRootEle); //根节点
		
		CComPtr<MSXML2::IXMLDOMNode> spChild0;
		//获得第一级子节点
		ProcessChildNodeByTag("WDM",spRootEle,spChild0); 
		CComPtr<MSXML2::IXMLDOMNode> spChild1;
		//获得第二级子节点
		ProcessChildNodeByTagValue("Temperature",lpTemp,spChild0,spChild1); 
		for (int nIndex=0;nIndex < pData->nPortCount;nIndex++)
		{
			
			strPortName = pData->stData[nIndex].strPortName;
			
			//获得第三级子节点
            CComPtr<MSXML2::IXMLDOMNode> spChild2;
			ProcessChildNodeByTagValue(strPortName,lpstrStepCaption,spChild1,spChild2);
			
			CString strPort;
			CComBSTR bsNodeName;
			spChild2->get_nodeName(&bsNodeName);
			strPort = (char*)(_bstr_t)bsNodeName;
			if (strPort  == strPortName) 
			{
				//第三级子节点下所有节点都名称即为测试参数
				CComPtr<MSXML2::IXMLDOMNodeList> spNodeList;
				
				spChild2->get_childNodes(&spNodeList); //子节点列表
				
				spNodeList->get_length(&nLen); 
				//pData->stData[nIndex].nParamCount = nLen; //参数个数
				
				for (long i = 0; i != nLen; ++i) //遍历子节点
				{
					CComPtr<MSXML2::IXMLDOMNode> spChildNode; //第四级级子节点
					spNodeList->get_item(i, &spChildNode);
					
					
					CString str;
					CComBSTR bsNodeName;
					spChildNode->get_nodeName(&bsNodeName);
					str = (char*)(_bstr_t)bsNodeName;
					
					if (str ==pData->stData[nIndex].stParamDef[i].strName) 
					{
						VARIANT	varValue;
						CString strContent;
						strContent.Format("%.4f",pData->stData[nIndex].stParamDef[i].dbValue);
						varValue.vt = VT_BSTR;
						varValue.bstrVal = strContent.AllocSysString();
						//varValue.dblVal = pData->stData[nIndex].stParamDef[i].dbValue;(_bstr_t)strContent
						hr = spChildNode->put_nodeTypedValue(varValue);
						if (!SUCCEEDED(hr))
							throw "无法设置xml内容";
						//spChildNode->GetnextSibling();
						
					}
					
					//	spChild2->appendChild(spChildNode);
				}
				if (!SaveXmlFile(m_strFileName))
				{
					throw"保存XML模板错误";
				}				
			}			
		}
		
		if (!CloseXMLFile())
		{
			throw"关闭XML模板错误";
		}
		
		bSuccessful = TRUE;
	}
	catch (char *pstrMsg)
	{
        m_strError = pstrMsg;
		bSuccessful = FALSE;
		
	}
	catch (...)
	{
        m_strError = "其他未知错误";
		bSuccessful = FALSE;
	}
	
    return bSuccessful;
}
////////////////////////////////////////////////////////////////////
//函数说明：
//    保存SWS导表数据到XML文件中
//Add by wanxin
//Time:20140515
////////////////////////////////////////////////////////////////////
BOOL CXMLControl::SaveDataToXmlByTagForSWSScanStep(LPCSTR lpstrXML,LPCSTR lpstrStepCaption,LPCSTR lpTemp,pTestStepShowInfo pData,bool bTDL)
{
	BOOL bSuccessful =FALSE;
	CString strFileName;
	CString strURL,strTemp;
	CString strPortName;
	HRESULT hr;
	BOOL  bCaptionFlag;
	
	try
	{
		
		strFileName = lpstrXML;
        //加载XML模板文件
		if (!LoadXmlFile(strFileName))
		{
			throw"加载下载模板错误";
		}
		CComPtr<MSXML2::IXMLDOMElement> spRootEle;
		
		CComPtr<MSXML2::IXMLDOMNode> spNodeAttrib;
		CComPtr<MSXML2::IXMLDOMNode> spNode;
		
		long nLen;		
		m_pDoc->get_documentElement(&spRootEle); //根节点
		
		CComPtr<MSXML2::IXMLDOMNode> spChild0;
	  

		//获得第一级子节点
		ProcessChildNodeByTag("WDM",spRootEle,spChild0); 
		CComPtr<MSXML2::IXMLDOMNode> spChild1;
		//获得第二级子节点
		ProcessChildNodeByTagValue("Temperature",lpTemp,spChild0,spChild1); 
		for (int nIndex=pData->nstart;nIndex < pData->nstop;nIndex++)
		{			
			//获得第三级子节点
			strPortName = pData->stData[nIndex].strPortName;
			strPortName.MakeLower();
			
			CComPtr<MSXML2::IXMLDOMNode> spChild2;
			ProcessChildNodeByTagValue(strPortName,strPortName,spChild1,spChild2);
			
			CString strPort;
			CComBSTR bsNodeName;
			spChild2->get_nodeName(&bsNodeName);
			strPort = (char*)(_bstr_t)bsNodeName;
			strPort.MakeLower();
			
			if (strPort  == strPortName) 
			{
				//第三级子节点下所有节点都名称即为测试参数
				CComPtr<MSXML2::IXMLDOMNodeList> spNodeList;
				
				spChild2->get_childNodes(&spNodeList); //子节点列表
				
				spNodeList->get_length(&nLen); 
				
				for (long i = 0; i != nLen; ++i) //遍历子节点
				{
					CComPtr<MSXML2::IXMLDOMNode> spChildNode; //第四级级子节点
					spNodeList->get_item(i, &spChildNode);
					
					//参数名称
					CString str;
					CComBSTR bsNodeName;
					spChildNode->get_nodeName(&bsNodeName);
					str = (char*)(_bstr_t)bsNodeName;
					if (bTDL)
					{
						if (str!="TDL")
						{

                           continue;
						}
					}
					else
					{
                       if (str=="TDL")
						{

                           continue;
						}
					}
					for(int mx=0;mx<pData->stData[nIndex].nParamCount;mx++)
					{
						bCaptionFlag = FALSE;
						if (str == pData->stData[nIndex].stParamDef[mx].strName) 
						{						
							//遍历属性名称	
							MSXML2::DOMNodeType eNodeType;
							spChildNode->get_nodeType(&eNodeType);
							if (eNodeType == MSXML2::NODE_ELEMENT) //只有NODE_ELEMENT类型才能包含有属性和子节点
							{
								//递归遍历节点属性
								CComPtr<MSXML2::IXMLDOMNamedNodeMap> spNameNodeMap;
								spChildNode->get_attributes(&spNameNodeMap);
								long nLength;
								spNameNodeMap->get_length(&nLength);
								for (long i = 0; i != nLength; ++i)
								{
									CComPtr<MSXML2::IXMLDOMNode> spNodeAttrib; //注意属性也是一个IXMLDOMNode
									spNameNodeMap->get_item(i, &spNodeAttrib);
									
									VARIANT	varValue;
									CString str1;
									spNodeAttrib->get_nodeName(&bsNodeName);
									str1 = (char*)(_bstr_t)bsNodeName;
									
									if (str1 == "Caption")
									{
										spNodeAttrib->get_nodeValue(&varValue);
										str1 = varValue.bstrVal;
										if (str1 == lpstrStepCaption ) 
										{
											bCaptionFlag = TRUE;
											if (str=="WDL")
											{
												VARIANT	varValue;
												CString strContent;
												strContent.Format("%.4f",pData->stData[nIndex].stParamDef[mx].dbValue);
												varValue.vt = VT_BSTR;
												varValue.bstrVal = strContent.AllocSysString();
												//varValue.dblVal = pData->stData[nIndex].stParamDef[i].dbValue;(_bstr_t)strContent
												hr = spChildNode->put_nodeTypedValue(varValue);
												if (!SUCCEEDED(hr))
													throw "无法设置xml内容";
												break;
											}
											if (str=="TDL")
											{
												VARIANT	varValue;
												CString strContent;
												strContent.Format("%.4f",pData->stData[nIndex].stParamDef[mx].dbValue);
												varValue.vt = VT_BSTR;
												varValue.bstrVal = strContent.AllocSysString();
												//varValue.dblVal = pData->stData[nIndex].stParamDef[i].dbValue;(_bstr_t)strContent
												hr = spChildNode->put_nodeTypedValue(varValue);
												if (!SUCCEEDED(hr))
													throw "无法设置xml内容";
												break;
											}
										}										
									}
									
									if (str1 =="passband" && bCaptionFlag) 
									{
										spNodeAttrib->get_nodeValue(&varValue);
										str1 = varValue.bstrVal;
										if (-1!=str1.Find("G"))
										{
											if (0==strcmp(pData->stData[nIndex].stParamDef[mx].strBandWidth ,str1))
											{
												VARIANT	varValue;
												CString strContent;
												strContent.Format("%.4f",pData->stData[nIndex].stParamDef[mx].dbValue);
												varValue.vt = VT_BSTR;
												varValue.bstrVal = strContent.AllocSysString();
												//varValue.dblVal = pData->stData[nIndex].stParamDef[i].dbValue;(_bstr_t)strContent
												hr = spChildNode->put_nodeTypedValue(varValue);
												if (!SUCCEEDED(hr))
													throw "无法设置xml内容";
												break;
											}
										}
										else
										{
											
											if (fabs(pData->stData[nIndex].stParamDef[mx].dbBandWidth - atof(str1))<0.0001)
											{
												VARIANT	varValue;
												CString strContent;
												strContent.Format("%.4f",pData->stData[nIndex].stParamDef[mx].dbValue);
												varValue.vt = VT_BSTR;
												varValue.bstrVal = strContent.AllocSysString();
												//varValue.dblVal = pData->stData[nIndex].stParamDef[i].dbValue;(_bstr_t)strContent
												hr = spChildNode->put_nodeTypedValue(varValue);
												if (!SUCCEEDED(hr))
													throw "无法设置xml内容";
												break;
											}
										}
										break;
									}								
								}
							}
							continue;
						}	
					}	
				}
				if (!SaveXmlFile(m_strFileName))
				{
					throw"保存XML模板错误";
				}				
			}
		}
		
		if (!CloseXMLFile())
		{
			throw"关闭XML模板错误";
		}
		
		bSuccessful = TRUE;
	}
	catch (char *pstrMsg)
	{
        m_strError = pstrMsg;
		bSuccessful = FALSE;
		
	}
	catch (...)
	{
        m_strError = "其他未知错误";
		bSuccessful = FALSE;
	}
	
    return bSuccessful;
}