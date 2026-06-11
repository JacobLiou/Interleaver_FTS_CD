#pragma once

typedef bool(*GetModuleProductInfo)(const char* pchrSerialNo, char** ppchrOutMsg);
typedef bool(*GetProductKeyInfo)(const char* pchrSerialNo, char* pchrOutPN, int iPNBufLen,
	char* pchrOutSpec, int iSpecBufLen, char* pchrOutWO, int iWOBufLen, char* pchrOutCurProcess, int iProcessBufLen,
	char* pchrOutCurStatus, int iStatusBufLen, char** ppchrOutErrorMsg);
typedef bool(*GetMIMSLoginInfo)(const char* pchrUserName, const char* pchrPassWord, const char* pchrLoginMode, char** ppchrOutMsg);
typedef bool(*GetTPConfigInfo)(const char* pchrPN, const char* pchrProcess, const char* pchrLoginMode,
	char* pchrOutConfig, int iConfigBufLen, char** ppchrOutErrorMsg);
typedef bool(*GetFWConfigInfo)(const char* pchrPN, char* pchrOutConfig, int iConfigBufLen, char** ppchrOutErrorMsg);
typedef bool(*GetProdTestTemplate)(const char* pchrSN, const char* pchrProcess,
	const char* pchrSaveFileName, bool bShowData, char* pchrOutTempName, int iOutBufLen, char** ppchrOutErrorMsg);
typedef bool(*GetTestProcessCode)(const char* pchrPN, const char* pchrMESProcess,
	char* pchrOutTestCode, int iCodeBufLen, char** ppchrErrorMsg);
typedef bool(*GetMESProcessCode)(const char* pchrPN, const char* pchrTestProcess,
	char* pchrMESCode, int icodeBufLen, char** ppchrErrorMsg);
typedef bool(*TriggerProcessMoveIn)(const char* pchrSN, const char* pchrMESProcess, const char* pchrStationID, char** ppchrOutErrorMsg);
typedef bool(*TriggerProcessMoveOut)(const char* pchrSN, const char* pchrStationID, char** ppchrOutErrorMsg);
typedef bool(*UploadTestData)(const char* pchrDataFileName, char** ppchrOutErrorMsg);
typedef bool(*GetWOHeaderList)(const char* pchrSN, const char* pchrDataCollectionDef,
	const char* pchrPostion, char* pchrOutValueList, int iOutBufLen, char** ppchrErrorMsg);
typedef bool(*TriggerUserSkillVerify)(const char* pchrEmployee, const char* pchrProcess, const char* pchrOperation, char** ppchrOutErrorMsg);
typedef bool(*GetStationName)(const char* pchrPCName, char* pchrOutStationID,
	int iIDBufLen, char* pchrOutStationName, int iNameBufLen, char** ppchrOutErrorMsg);
typedef bool(*TriggerConversationPN)(const char* pchrOrigin, int nConvType,
	char* pchrOutValue, int iOutBufLen, char** ppchrOutErrorMsg);
typedef bool(*TriggerWorkStationVerify)(const char* pchrStationID, const char* pchrUserID, const char* pchrType, char** ppchrOutErrorMsg);
typedef bool(*GetOMSTestTemplate)(const char* pchrPN, const char* pchrTemplateType, const char* pchrSaveFileName, char** ppchrOutErrorMsg);
typedef int(*TriggerTestResultUpload)(const char* pchrSN, char** ppchrOutErrorMsg);
typedef bool(*GetSoftwareID)(const char* pchrPN, const char* pchrProcess, const char* pchrSpec, const char* pchrWO, char** ppchrOutErrorMsg);
typedef bool(*SetSystemToSpecialMode)(const char* pchrUserName, const char* pchrPassWord, const char* pchrModeType, char** ppchrOutErrorMsg);
typedef bool(*GetSystemCurrentMode)(char* pchrOutCurrentMode, int iCurrentModeBufLen, char** ppchrOutMsg);

typedef bool(*SetEmployeeAccount)(const char* pchrEmployeeOplinkID, char** ppchrOutErrorMsg);
typedef bool(*GetFullProductKeyInfo)(const char* pchrSerialNo, char* pchrOutContainer, int iContainerBufLen,
	char* pchrOutMTSPN, int iMTSPNBufLen, char* pchrOutMTOPN, int iMTOPNBufLen, char* pchrOutOPLKPN, int iOPLKPNBufLen,
	char* pchrOutSpec, int iSpecBufLen, char* pchrOutWO, int iWOBufLen, char* pchrOutCurProcess, int iProcessBufLen,
	int* pintOutStuts, char** ppchrOutErrorMsg);

typedef bool(*GetOplinkUserInfo)(const char* pchrOplinkID, char* pchrOutUserName, int iUserNameBufLen, char* pchrOutDptName, int iDptNameBufLen,
	char* pchrPosName, int iPosNameBufLen, char* pchrOPCID, int iOPCIDBufLen, char** ppchrOutErrorMsg);

typedef bool(*CreateSNDataRootDir)(const char* pchrDUTSN, const char* pchrProdFamilyRootDir, char* pchrOutSNRootDir, int iSNRootDirBufLen,
	char** ppchrOutErrorMsg);
typedef bool(*GetFWStandardPath)(const char* pchrDUTPN, char* pchrOutFWBOMPN, int iFWBOMPNBufLen, char* pchrOutFWStandardPath, int iPathBufLen,
	char** ppchrOutErrorMsg);
