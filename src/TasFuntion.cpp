#include "StdAfx.h"
#include "TasFuntion.h"

CTasFuntion::CTasFuntion()
{
	getModuleProductInfo = NULL;
	getProductKeyInfo = NULL;
	getMIMSLoginInfo = NULL;
	getTPConfigInfo = NULL;
	getFWConfigInfo = NULL;
	getProdTestTemplate = NULL;
	getTestProcessCode = NULL;
	getMESProcessCode = NULL;
	triggerProcessMoveIn = NULL;
	triggerProcessMoveOut = NULL;
	uploadTestData = NULL;
	getWOHeaderList = NULL;
	triggerUserSkillVerify = NULL;
	getStationName = NULL;
	triggerConversationPN = NULL;
	triggerWorkStationVerify = NULL;
	getOMSTestTemplate = NULL;
	triggerTestResultUpload = NULL;
	getSoftwareID = NULL;
	setSystemToSpecialMode = NULL;
	getSystemCurrentMode = NULL;
}

CTasFuntion::~CTasFuntion()
{

}

BOOL CTasFuntion::LoadDll()
{
	HINSTANCE m_hLoaddll; //DLL¾ä±ú
	char buf[MAX_PATH] = { 0 };
	GetCurrentDirectory(sizeof(buf), buf);
	CString strDllFileName ="";
	strDllFileName.Format("%s\\USL.TAS.C.dll", buf);
	m_hLoaddll = LoadLibrary(strDllFileName);
	if (m_hLoaddll)
	{
		setSystemToSpecialMode = (SetSystemToSpecialMode)GetProcAddress(m_hLoaddll, "SetSystemToSpecialMode");
		getModuleProductInfo = (GetModuleProductInfo)GetProcAddress(m_hLoaddll, "GetModuleProductInfo");
		getProductKeyInfo = (GetProductKeyInfo)GetProcAddress(m_hLoaddll, "GetProductKeyInfo");
		getMIMSLoginInfo = (GetMIMSLoginInfo)GetProcAddress(m_hLoaddll, "GetMIMSLoginInfo");
		getTPConfigInfo = (GetTPConfigInfo)GetProcAddress(m_hLoaddll, "GetTPConfigInfo");
		getFWConfigInfo = (GetFWConfigInfo)GetProcAddress(m_hLoaddll, "GetFWConfigInfo");
		getProdTestTemplate = (GetProdTestTemplate)GetProcAddress(m_hLoaddll, "GetProdTestTemplate");
		getTestProcessCode = (GetTestProcessCode)GetProcAddress(m_hLoaddll, "GetTestProcessCode");
		getMESProcessCode = (GetMESProcessCode)GetProcAddress(m_hLoaddll, "GetMESProcessCode");
		triggerProcessMoveIn = (TriggerProcessMoveIn)GetProcAddress(m_hLoaddll, "TriggerProcessMoveIn");
		triggerProcessMoveOut = (TriggerProcessMoveOut)GetProcAddress(m_hLoaddll, "TriggerProcessMoveOut");
		uploadTestData = (UploadTestData)GetProcAddress(m_hLoaddll, "UploadTestData");
		getWOHeaderList = (GetWOHeaderList)GetProcAddress(m_hLoaddll, "GetWOHeaderList");
		triggerUserSkillVerify = (TriggerUserSkillVerify)GetProcAddress(m_hLoaddll, "TriggerUserSkillVerify");
		getStationName = (GetStationName)GetProcAddress(m_hLoaddll, "GetStationName");
		triggerConversationPN = (TriggerConversationPN)GetProcAddress(m_hLoaddll, "TriggerConversationPN");
		triggerWorkStationVerify = (TriggerWorkStationVerify)GetProcAddress(m_hLoaddll, "TriggerWorkStationVerify");
		getOMSTestTemplate = (GetOMSTestTemplate)GetProcAddress(m_hLoaddll, "GetOMSTestTemplate");
		triggerTestResultUpload = (TriggerTestResultUpload)GetProcAddress(m_hLoaddll, "TriggerTestResultUpload");

		getSoftwareID = (GetSoftwareID)GetProcAddress(m_hLoaddll, "GetSoftwareID");
		
		getSystemCurrentMode = (GetSystemCurrentMode)GetProcAddress(m_hLoaddll, "GetSystemCurrentMode");

		setEmployeeAccount = (SetEmployeeAccount)GetProcAddress(m_hLoaddll, "SetEmployeeAccount");
		getFullProductKeyInfo = (GetFullProductKeyInfo)GetProcAddress(m_hLoaddll, "GetFullProductKeyInfo");
		getOplinkUserInfo = (GetOplinkUserInfo)GetProcAddress(m_hLoaddll, "GetOplinkUserInfo");
		createSNDataRootDir = (CreateSNDataRootDir)GetProcAddress(m_hLoaddll, "CreateSNDataRootDir");
		getFWStandardPath = (GetFWStandardPath)GetProcAddress(m_hLoaddll, "GetFWStandardPath");


	}
	else
	{
		AfxMessageBox("¼ÓÔØTAS DLL¿âÎÄ¼þÊ§°Ü");
		getModuleProductInfo = NULL;
		getProductKeyInfo = NULL;
		getMIMSLoginInfo = NULL;
		getTPConfigInfo = NULL;
		getFWConfigInfo = NULL;
		getProdTestTemplate = NULL;
		getTestProcessCode = NULL;
		getMESProcessCode = NULL;
		triggerProcessMoveIn = NULL;
		triggerProcessMoveOut = NULL;
		uploadTestData = NULL;
		getWOHeaderList = NULL;
		triggerUserSkillVerify = NULL;
		getStationName = NULL;
		triggerConversationPN = NULL;
		triggerWorkStationVerify = NULL;
		getOMSTestTemplate = NULL;
		triggerTestResultUpload = NULL;
		getSoftwareID = NULL;
		setSystemToSpecialMode = NULL;
		getSystemCurrentMode = NULL;
		return false;
	}
	return true;
}