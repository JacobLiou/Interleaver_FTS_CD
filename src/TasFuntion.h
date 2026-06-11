#pragma once

#include "TasInterface.h"


class CTasFuntion
{
public:
	CTasFuntion();
	~CTasFuntion();

	GetModuleProductInfo getModuleProductInfo;
	GetProductKeyInfo getProductKeyInfo;
	GetMIMSLoginInfo getMIMSLoginInfo;
	GetTPConfigInfo getTPConfigInfo;
	GetFWConfigInfo getFWConfigInfo;
	GetProdTestTemplate getProdTestTemplate;
	GetTestProcessCode getTestProcessCode;
	GetMESProcessCode getMESProcessCode;
	TriggerProcessMoveIn triggerProcessMoveIn;
	TriggerProcessMoveOut triggerProcessMoveOut;
	UploadTestData uploadTestData;
	GetWOHeaderList getWOHeaderList;
	TriggerUserSkillVerify triggerUserSkillVerify;
	GetStationName getStationName;
	TriggerConversationPN triggerConversationPN;
	TriggerWorkStationVerify triggerWorkStationVerify;
	GetOMSTestTemplate getOMSTestTemplate;
	TriggerTestResultUpload triggerTestResultUpload;
	GetSoftwareID getSoftwareID;
	SetSystemToSpecialMode setSystemToSpecialMode;
	GetSystemCurrentMode getSystemCurrentMode;

	SetEmployeeAccount setEmployeeAccount;
	GetFullProductKeyInfo getFullProductKeyInfo;
	GetOplinkUserInfo getOplinkUserInfo;
	CreateSNDataRootDir createSNDataRootDir;
	GetFWStandardPath getFWStandardPath;

	BOOL LoadDll();
};
