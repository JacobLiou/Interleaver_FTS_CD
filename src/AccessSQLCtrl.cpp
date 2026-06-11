// AccessSQLCtrl.cpp: implementation of the CAccessSQLCtrl class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "WSSAutoTestSystem.h"
#include "AccessSQLCtrl.h"
#include "DataManage.h"
#include "BasicClass.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

extern stLogInfo g_LogInfo;
extern CDataManage dataManage;
extern CBasicClass g_basicobj;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CAccessSQLCtrl::CAccessSQLCtrl()
{

}

CAccessSQLCtrl::~CAccessSQLCtrl()
{

}
//////////////////////////////////////////////////////////////////////
//函数说明：
//    返回错误消息函数
//Add by wanxin
//Time：20140411
//////////////////////////////////////////////////////////////////////
CString CAccessSQLCtrl::GetErrorMsg()
{
	return m_strErrorMsg;
}

//////////////////////////////////////////////////////////////////////
//函数说明：
//    通过查询无纸化系统获得的代码从数据库配置中查询当前测试步骤
//Add by wanxin
//Time：20140427
//////////////////////////////////////////////////////////////////////
BOOL CAccessSQLCtrl::GetTestProcessInfoByCode(pInterleaverAtdProcessInfo pProcessInfo)
{
	CString strHostName;
	_variant_t vFieldValue;//记录集字段变量
	CString sql,strTemp;
	BOOL bSuccessful = FALSE;
	_RecordsetPtr m_pRecord;
	
	try
	{		
				
		sql.Format("SELECT * FROM InterleaverProcessConfig WHERE PN =\"%s\" AND ProcessCode =\"%s\" ",pProcessInfo->strPN,
			pProcessInfo->strProcessCode);
				
		dataManage.p_Com->ActiveConnection = dataManage.p_Con.GetInterfacePtr();
		dataManage.p_Com->CommandType = adCmdText;
		dataManage.p_Com->CommandText =(_bstr_t) sql;
		//执行SQL语句
		m_pRecord = dataManage.p_Com->Execute(0,NULL,adCmdText);
		if (m_pRecord->BOF && m_pRecord->ADOEOF)
		{
			throw "通过测试步骤code查询测试步骤信息错误";
		}		

		vFieldValue = m_pRecord->GetCollect("ProcessName");
		if (!(vFieldValue.vt == VT_NULL))
		{
			strTemp = (LPSTR)_bstr_t(vFieldValue);
			pProcessInfo->strProcessName = strTemp;
		}
		else
		{
            throw"通过测试步骤code查询测试步骤信息错误";
		}
		vFieldValue = m_pRecord->GetCollect("TestProcessName");
		if (!(vFieldValue.vt==VT_NULL))
		{
			strTemp = (LPSTR)_bstr_t(vFieldValue);
			pProcessInfo->strTestProcess = strTemp;
		}
		else
		{
            throw"通过测试步骤code查询测试步骤信息错误";
		}

		vFieldValue = m_pRecord->GetCollect("Template_Name");
		if (!(vFieldValue.vt==VT_NULL))
		{
			strTemp = (LPSTR)_bstr_t(vFieldValue);
			pProcessInfo->strTemplateFile = strTemp;
		}
		else
		{
            throw"通过测试步骤code查询测试步骤信息错误";
		}
		
		bSuccessful = TRUE;
	}
	catch(_com_error &e)
	{
		m_strErrorMsg =  (TCHAR*)(_bstr_t)e.Description();
		bSuccessful = FALSE;
	}
	catch (char*pstrMsg)
	{
		m_strErrorMsg =  pstrMsg;
		bSuccessful = FALSE;
	}
	return bSuccessful;				  
}

//////////////////////////////////////////////////////////////////////
//函数说明：
//    通过PN读取数据库获得相应PN下对应的测试步骤信息
//Add by wanxin
//Time：20140427
//////////////////////////////////////////////////////////////////////
BOOL CAccessSQLCtrl::GetProcessInfoByPN(stInterleaverAtdProcessInfo stInfo,pInterleaverProcessInfo pProcessInfo,int& nCount)
{
	CString strHostName;
	_variant_t vFieldValue;//记录集字段变量
	CString sql,strTemp;
	BOOL bSuccessful = FALSE;
	int nIndex;
	_RecordsetPtr m_pRecord;
	
	try
	{						
		sql.Format("SELECT COUNT(*) AS NumberInfo FROM InterleaverStepConfig WHERE PN =\"%s\" AND ProcessName =\"%s\"",
			stInfo.strPN,stInfo.strProcessName);
		dataManage.p_Com->ActiveConnection = dataManage.p_Con.GetInterfacePtr();
		dataManage.p_Com->CommandType = adCmdText;
		dataManage.p_Com->CommandText =(_bstr_t) sql;
		//执行SQL语句
		m_pRecord = dataManage.p_Com->Execute(0,NULL,adCmdText);
		if (m_pRecord->BOF && m_pRecord->ADOEOF)
		{
			throw"通过PN查询测试步骤总数错误";
		}
		else
		{
			//测试步骤总数
			vFieldValue = m_pRecord->GetCollect("NumberInfo");
			strTemp = (LPSTR)_bstr_t(vFieldValue);
			nCount = atoi(strTemp);
			if (nCount >=1)
			{
				sql.Format("SELECT * FROM InterleaverStepConfig WHERE PN =\"%s\" AND ProcessName =\"%s\"",
			    stInfo.strPN,stInfo.strProcessName);
		
				dataManage.p_Com->ActiveConnection = dataManage.p_Con.GetInterfacePtr();
				dataManage.p_Com->CommandType = adCmdText;
				dataManage.p_Com->CommandText =(_bstr_t) sql;
				//执行SQL语句
				m_pRecord = dataManage.p_Com->Execute(0,NULL,adCmdText);
				if (m_pRecord->BOF && m_pRecord->ADOEOF)
				{
					throw"通过PN查询测试步骤错误";
				}
				nIndex = 0;
				while (!m_pRecord->ADOEOF)
				{		
					vFieldValue = m_pRecord->GetCollect("PN");
					if (!(vFieldValue.vt == VT_NULL))
					{
						strTemp = (LPSTR)_bstr_t(vFieldValue);
						pProcessInfo[nIndex].strPN = strTemp;
					}
					vFieldValue = m_pRecord->GetCollect("Step_Caption");
					if (!(vFieldValue.vt==VT_NULL))
					{
						strTemp = (LPSTR)_bstr_t(vFieldValue);
						pProcessInfo[nIndex].strStepCaption = strTemp;
					}
					vFieldValue = m_pRecord->GetCollect("TemplateFlag");
					if (!(vFieldValue.vt==VT_NULL))
					{
						strTemp = (LPSTR)_bstr_t(vFieldValue);
						pProcessInfo[nIndex].strTemplateFlag = strTemp;
					}
					vFieldValue = m_pRecord->GetCollect("DoOrNot");
					if ( !(vFieldValue.vt==VT_NULL))
					{
						strTemp = (LPSTR)_bstr_t(vFieldValue);
						pProcessInfo[nIndex].bDoOrNot = atoi(strTemp);
					}
					
					vFieldValue = m_pRecord->GetCollect("ProcessName");
					if ( !(vFieldValue.vt==VT_NULL))
					{
						strTemp = (LPSTR)_bstr_t(vFieldValue);
						pProcessInfo[nIndex].strProcess = strTemp;
					}
					vFieldValue = m_pRecord->GetCollect("Node");
					if ( !(vFieldValue.vt==VT_NULL))
					{
						strTemp = (LPSTR)_bstr_t(vFieldValue);
						pProcessInfo[nIndex].strNode = strTemp;
					}
					vFieldValue = m_pRecord->GetCollect("NodeFlag");
					if ( !(vFieldValue.vt==VT_NULL))
					{
						strTemp = (LPSTR)_bstr_t(vFieldValue);
						pProcessInfo[nIndex].nNodeFlag = atoi(strTemp);
					}
					vFieldValue = m_pRecord->GetCollect("Test_Type");
					if ( !(vFieldValue.vt==VT_NULL))
					{
						strTemp = (LPSTR)_bstr_t(vFieldValue);
						pProcessInfo[nIndex].strTestType = strTemp;
					}
					vFieldValue = m_pRecord->GetCollect("Port_Name");
					if ( !(vFieldValue.vt==VT_NULL))
					{
						strTemp = (LPSTR)_bstr_t(vFieldValue);
						pProcessInfo[nIndex].strPortName = strTemp;
					}
					vFieldValue = m_pRecord->GetCollect("All_CH");
					if ( !(vFieldValue.vt==VT_NULL))
					{
						strTemp = (LPSTR)_bstr_t(vFieldValue);
						pProcessInfo[nIndex].bAllCH = atoi(strTemp);
					}
					else
					{
                        pProcessInfo[nIndex].bAllCH=FALSE;
					}
					m_pRecord->MoveNext();
					nIndex++;				
				}							
			}
			else
			{
				throw"通过PN查询测试步骤错误";
			}
		}
		bSuccessful = TRUE;
	}
	catch(_com_error &e)
	{
		m_strErrorMsg =  (TCHAR*)(_bstr_t)e.Description();
		bSuccessful = FALSE;
	}
	return bSuccessful;				  
}
//////////////////////////////////////////////////////////////////////
//函数说明：
//    通过PN读取数据库获得相应PN下对应的测试步骤参数变量标识
//Add by wanxin
//Time：20140414
//////////////////////////////////////////////////////////////////////
BOOL CAccessSQLCtrl::GetParamFlagInfoByPN(LPCSTR lpstrPN,pInterleaverTestParam pTestParamInfo,int &nCount)
{
	CString strHostName;
	_variant_t vFieldValue;//记录集字段变量
	CString sql,strTemp;
	BOOL bSuccessful = FALSE;
	_RecordsetPtr m_pRecord;
	int nIndex;
	
	try
	{		
				
		sql.Format("SELECT * FROM InterleaverParamConfig WHERE PN =\"%s\"",lpstrPN);
		dataManage.p_Com->ActiveConnection = dataManage.p_Con.GetInterfacePtr();
		dataManage.p_Com->CommandType = adCmdText;
		dataManage.p_Com->CommandText =(_bstr_t) sql;
		//执行SQL语句
		m_pRecord = dataManage.p_Com->Execute(0,NULL,adCmdText);
		if (m_pRecord->BOF && m_pRecord->ADOEOF)
		{
			throw"通过PN查询测试参数标识量错误";
		}
		else
		{			
			nIndex = 0;
			while (!m_pRecord->ADOEOF)
			{
				vFieldValue = m_pRecord->GetCollect("PN");
				if (!(vFieldValue.vt == VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].strPN = strTemp;
				}
				vFieldValue = m_pRecord->GetCollect("Step");
				if ( ! (vFieldValue.vt == VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].strStep  = strTemp;
				}
				vFieldValue = m_pRecord->GetCollect("Process");
				if (!(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].strProcess  = strTemp;
				}
				vFieldValue = m_pRecord->GetCollect("Node");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].strNode = strTemp;
				}				
				vFieldValue = m_pRecord->GetCollect("IL_Flag");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].nILFlag = atoi(strTemp);
				}
				vFieldValue = m_pRecord->GetCollect("RL_Flag");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].nRLFlag = atoi(strTemp);
				}
				vFieldValue = m_pRecord->GetCollect("DIR_Flag");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].nDIRFlag= atoi(strTemp);
				}
				vFieldValue = m_pRecord->GetCollect("Shift_Flag");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].nShiftFlag = atoi(strTemp);
				}
				vFieldValue = m_pRecord->GetCollect("ISO_Flag");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].nISOFlag = atoi(strTemp);
				}
				vFieldValue = m_pRecord->GetCollect("PDL_Flag");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].nPDLFlag = atoi(strTemp);
				}
				vFieldValue = m_pRecord->GetCollect("Ripple_Flag");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].nRippleFlag = atoi(strTemp);
				}				
				vFieldValue = m_pRecord->GetCollect("Uni_Flag");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].nUniFlag = atoi(strTemp);
				}
				vFieldValue = m_pRecord->GetCollect("CD_Flag");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].nCDFlag = atoi(strTemp);
				}				
				vFieldValue = m_pRecord->GetCollect("GDR_Flag");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].nGDRFlag = atoi(strTemp);
				}				
				vFieldValue = m_pRecord->GetCollect("GDS_Flag");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].nGDSFlag = atoi(strTemp);
				}
				vFieldValue = m_pRecord->GetCollect("CrossTalk_Flag");
				if ( !(vFieldValue.vt==VT_NULL))
				{
					strTemp = (LPSTR)_bstr_t(vFieldValue);
					pTestParamInfo[nIndex].nCrosstalkFlag = atoi(strTemp);
				}				
				m_pRecord->MoveNext();			
				nIndex++;
			}
		}
		bSuccessful = TRUE;
	}
	catch(_com_error &e)
	{
		m_strErrorMsg =  (TCHAR*)(_bstr_t)e.Description();
		bSuccessful = FALSE;
	}
	return bSuccessful;				  
}
//////////////////////////////////////////////////////////////////////
//函数说明：
//    通过产品SN和测试步骤查询相应步骤测试状态
//Add by wanxin
//Time：20140414
//////////////////////////////////////////////////////////////////////
BOOL CAccessSQLCtrl::GetTestStatusByTestStep(pInterleaverStatus pData)
{
	CString strHostName;
	_variant_t vFieldValue;//记录集字段变量
	CString sql,strTemp;
	BOOL bSuccessful = FALSE;
	_RecordsetPtr m_pRecord;
	
	try
	{		
				
		ASSERT(pData);
		sql.Format("SELECT Step_Status FROM InterleaverTestStatus WHERE SN =\"%s\" AND Step=\"%s\" AND Process =\"%s\"",
			pData->strSN,pData->strStep,pData->strProcess);
		dataManage.p_Com->ActiveConnection = dataManage.p_Con.GetInterfacePtr();
		dataManage.p_Com->CommandType = adCmdText;
		dataManage.p_Com->CommandText =(_bstr_t) sql;
		//执行SQL语句
		m_pRecord = dataManage.p_Com->Execute(0,NULL,adCmdText);
		if (m_pRecord->BOF && m_pRecord->ADOEOF)
		{
			throw"通过SN和测试步骤查询测试状态错误";
		}
		else
		{			
			vFieldValue = m_pRecord->GetCollect("Step_Status");
			if (!(vFieldValue.vt == VT_NULL))
			{
				strTemp = (LPSTR)_bstr_t(vFieldValue);
				pData->nStepStatus = atoi(strTemp);
			}
		}
		bSuccessful = TRUE;
	}
	catch(_com_error &e)
	{
		m_strErrorMsg =  (TCHAR*)(_bstr_t)e.Description();
		bSuccessful = FALSE;
	}
	catch (char* pstrMsg)
	{
		m_strErrorMsg = pstrMsg;
		bSuccessful = FALSE;
	}
	return bSuccessful;	
}
//////////////////////////////////////////////////////////////////////
//函数说明：
//    从数据库中获得系统配置信息
//Add by wanxin
//Time：20140414
//////////////////////////////////////////////////////////////////////
BOOL CAccessSQLCtrl::GetSystemConfigInfo(pInterleaverSystemConfigInfo pData)
{
	CString strHostName;
	_variant_t vFieldValue;//记录集字段变量
	CString sql,strTemp;
	BOOL bSuccessful = FALSE;
	_RecordsetPtr m_pRecord;
	
	try
	{						
		sql.Format("SELECT * FROM InterleaverSystemConfig");
		dataManage.p_Com->ActiveConnection = dataManage.p_Con.GetInterfacePtr();
		dataManage.p_Com->CommandType = adCmdText;
		dataManage.p_Com->CommandText =(_bstr_t) sql;
		//执行SQL语句
		m_pRecord = dataManage.p_Com->Execute(0,NULL,adCmdText);
		if (m_pRecord->BOF && m_pRecord->ADOEOF)
		{
			throw"查询系统配置信息错误";
		}
		else
		{			
			vFieldValue = m_pRecord->GetCollect("PN");
			if (!(vFieldValue.vt == VT_NULL))
			{
				strTemp = (LPSTR)_bstr_t(vFieldValue);
				pData->strPN = strTemp;
			}

			vFieldValue = m_pRecord->GetCollect("ServerOn");
			if (!(vFieldValue.vt == VT_NULL))
			{
				strTemp = (LPSTR)_bstr_t(vFieldValue);
				pData->bServerOn = atoi(strTemp);
			}

			vFieldValue = m_pRecord->GetCollect("LocalOn");
			if (!(vFieldValue.vt == VT_NULL))
			{
				strTemp = (LPSTR)_bstr_t(vFieldValue);
				pData->bLocalOn = atoi(strTemp);
			}

			vFieldValue = m_pRecord->GetCollect("ServerDataPath");
			if (!(vFieldValue.vt == VT_NULL))
			{
				strTemp = (LPSTR)_bstr_t(vFieldValue);
				pData->strServerPath = strTemp;
			}

			vFieldValue = m_pRecord->GetCollect("LocalDataPath");
			if (!(vFieldValue.vt == VT_NULL))
			{
				strTemp = (LPSTR)_bstr_t(vFieldValue);
				pData->strLocalPath = strTemp;
			}

			vFieldValue = m_pRecord->GetCollect("PaperlessSNURL");
			if (!(vFieldValue.vt == VT_NULL))
			{
				strTemp = (LPSTR)_bstr_t(vFieldValue);
				pData->strPaperlessSNURL = strTemp;
			}
		}
		bSuccessful = TRUE;
	}
	catch(_com_error &e)
	{
		m_strErrorMsg =  (TCHAR*)(_bstr_t)e.Description();
		bSuccessful = FALSE;
	}
	return bSuccessful;	
}
//////////////////////////////////////////////////////////////////////
//函数说明：
//    通过测试步骤查询配置文件获得当前测试步骤无纸化模板地址
//Add by wanxin
//Time：20140427
//////////////////////////////////////////////////////////////////////
BOOL CAccessSQLCtrl::GetPaperlessURLInfoByTestProcess(LPCSTR lpstrProcess,CString& strURL)
{
	CString strHostName;
	_variant_t vFieldValue;//记录集字段变量
	CString sql,strTemp;
	BOOL bSuccessful = FALSE;
	_RecordsetPtr m_pRecord;
	
	try
	{		
				
		sql.Format("SELECT * FROM InterleaverStepVsPaperlessURL WHERE StepCaption =\"%s\"",lpstrProcess);		
		dataManage.p_Com->ActiveConnection = dataManage.p_Con.GetInterfacePtr();
		dataManage.p_Com->CommandType = adCmdText;
		dataManage.p_Com->CommandText =(_bstr_t) sql;
		//执行SQL语句
		m_pRecord = dataManage.p_Com->Execute(0,NULL,adCmdText);
		if (m_pRecord->BOF && m_pRecord->ADOEOF)
		{
			throw "通过测试步骤查询无纸化下载地址错误";
		}		

		vFieldValue = m_pRecord->GetCollect("PaperlessURL");
		if (!(vFieldValue.vt == VT_NULL))
		{
			strTemp = (LPSTR)_bstr_t(vFieldValue);
			strURL = strTemp;
		}
		else
		{
            throw"通过测试步骤查询无纸化下载地址错误";
		}
		
		bSuccessful = TRUE;
	}
	catch(_com_error &e)
	{
		m_strErrorMsg =  (TCHAR*)(_bstr_t)e.Description();
		bSuccessful = FALSE;
	}
	catch (char*pstrMsg)
	{
		m_strErrorMsg =  pstrMsg;
		bSuccessful = FALSE;
	}
	return bSuccessful;				  
}
//////////////////////////////////////////////////////////////////////
//函数说明：
//    通过测试步骤判断数据中是否存在和SN判断是否存在
//Add by wanxin
//Time：20140430
//////////////////////////////////////////////////////////////////////
BOOL CAccessSQLCtrl::JudeTestStepExsit(pInterleaverStatus pProcessInfo)
{
	CString strHostName;
	_variant_t vFieldValue;//记录集字段变量
	CString sql,strTemp;
	BOOL bSuccessful = FALSE;
	_RecordsetPtr m_pRecord;
	int nCount =0;
	
	try
	{						
		sql.Format("SELECT COUNT(*) AS NumberInfo FROM InterleaverTestStatus WHERE SN =\"%s\" AND Step =\"%s\"",
		pProcessInfo->strSN,pProcessInfo->strStep);
		dataManage.p_Com->ActiveConnection = dataManage.p_Con.GetInterfacePtr();
		dataManage.p_Com->CommandType = adCmdText;
		dataManage.p_Com->CommandText =(_bstr_t) sql;
		//执行SQL语句
		m_pRecord = dataManage.p_Com->Execute(0,NULL,adCmdText);
		if (m_pRecord->BOF && m_pRecord->ADOEOF)
		{
			throw"通过PN查询测试步骤总数错误";
		}
		else
		{
			//测试步骤总数
			vFieldValue = m_pRecord->GetCollect("NumberInfo");
			strTemp = (LPSTR)_bstr_t(vFieldValue);
			nCount = atoi(strTemp);
			if (nCount >=1)
			{
				bSuccessful = TRUE;
			}
			else
			{
				bSuccessful = FALSE;
			}
		}
	}
	catch(_com_error &e)
	{
		m_strErrorMsg =  (TCHAR*)(_bstr_t)e.Description();
		bSuccessful = FALSE;
	}
	catch (char*pstrMsg)
	{
		m_strErrorMsg =  pstrMsg;
		bSuccessful = FALSE;
	}
	return bSuccessful;	
}
//////////////////////////////////////////////////////////////////////
//函数说明：
//    插入测试步骤信息
//Add by wanxin
//Time：20140430
//////////////////////////////////////////////////////////////////////
BOOL CAccessSQLCtrl::InsertInterleaverTestStatus(pInterleaverStatus pProcessInfo)
{
	CString strHostName;
	_variant_t vFieldValue;//记录集字段变量
	CString sql,strTemp;
	BOOL bSuccessful = FALSE;
	_RecordsetPtr m_pRecord;
	
	try
	{						
		sql.Format("INSERT INTO InterleaverTestStatus (PN,SN,Step,Process,Node) VALUES(\"%s\",\"%s\",\"%s\",\"%s\",\"%s\")",
		pProcessInfo->strPN,pProcessInfo->strSN,pProcessInfo->strStep,pProcessInfo->strProcess,pProcessInfo->strNode);
		dataManage.p_Com->ActiveConnection = dataManage.p_Con.GetInterfacePtr();
		dataManage.p_Com->CommandType = adCmdText;
		dataManage.p_Com->CommandText =(_bstr_t) sql;
		//执行SQL语句
		m_pRecord = dataManage.p_Com->Execute(0,NULL,adCmdText);
		m_pRecord->Update();
		if (m_pRecord == NULL)
		{
			throw"插入SN测试状态信息错误";
		}
		
	}
	catch(_com_error &e)
	{
		m_strErrorMsg =  (TCHAR*)(_bstr_t)e.Description();
		bSuccessful = FALSE;
	}
	catch (char*pstrMsg)
	{
		m_strErrorMsg =  pstrMsg;
		bSuccessful = FALSE;
	}
	return bSuccessful;	
}
//////////////////////////////////////////////////////////////////////
//函数说明：
//    根据测试步骤和产品类型获得相应步骤保存路径
//Add by wanxin
//Time：20140514
//////////////////////////////////////////////////////////////////////
BOOL CAccessSQLCtrl::GetSWSScanDataPathByProcess(pInterleaverProcessInfo pProcessInfo,int nType,CString& strPath)
{

    CString strHostName;
	_variant_t vFieldValue;//记录集字段变量
	CString sql,strTemp;
	BOOL bSuccessful = FALSE;
	_RecordsetPtr m_pRecord;
	
	try
	{	
		if(nType>4)
		{
           nType=4;
		}
		strTemp.Format("%d",nType);
		sql.Format("SELECT * FROM InterleaverSaveDataConfig WHERE StepCaption =\"%s\" AND ProductType =\"%s\"",
		pProcessInfo->strStepCaption,strTemp);
		dataManage.p_Com->ActiveConnection = dataManage.p_Con.GetInterfacePtr();
		dataManage.p_Com->CommandType = adCmdText;
		dataManage.p_Com->CommandText =(_bstr_t) sql;
		//执行SQL语句
		m_pRecord = dataManage.p_Com->Execute(0,NULL,adCmdText);
		if (m_pRecord->BOF && m_pRecord->ADOEOF)
		{
			throw"根据测试步骤查询扫描保存路径错误";
		}
		else
		{
			//测试步骤总数
			vFieldValue = m_pRecord->GetCollect("SaveDataPath");
			strTemp = (LPSTR)_bstr_t(vFieldValue);
			strPath.Format("%s\\%s",strTemp,pProcessInfo->strPN);
		//	strPath = strTemp;
		}
		bSuccessful = TRUE;
	}
	catch(_com_error &e)
	{
		m_strErrorMsg =  (TCHAR*)(_bstr_t)e.Description();
		bSuccessful = FALSE;
	}
	catch (char*pstrMsg)
	{
		m_strErrorMsg =  pstrMsg;
		bSuccessful = FALSE;
	}
	return bSuccessful;	
}