//{{AFX_INCLUDES()
#include "ntgraph.h"
//}}AFX_INCLUDES
#if !defined(AFX_CD_TEST_H__39CE5D3F_A761_4FFE_82A9_119C3BF8B89C__INCLUDED_)
#define AFX_CD_TEST_H__39CE5D3F_A761_4FFE_82A9_119C3BF8B89C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CD_Test.h : header file
//
#include "DataHandleDlg.h"
#include "BasicClass.h"
#include "ColorText_Static.h"
#include "SWSOperDlg.h"
#include "TasFuntion.h"
/////////////////////////////////////////////////////////////////////////////
// CCD_Test dialog
extern CBasicClass g_basicobj;
extern char g_chrcfgpath[256];
extern char g_chrreportinipath[256];
class CCD_Test : public CPropertyPage
{
	DECLARE_DYNCREATE(CCD_Test)

// Construction
public:
	void SplitPortName(LPCSTR lpPortNameArry,CString * pstrarry);
	void ReleaseExcel();
	BOOL InitializeExcel();
	BOOL CreatCfgFile();
	BOOL GetCDSaveFileName();
	void SetManualPointTestInfo(pInterleaverProcessInfo pDataInfo,pTestStepShowInfo pData,BOOL bShowType);
	BOOL GetCDScanSavePath(CString &strPath);
//	VOID ShowInfoToListBox(CString strMsg);
	CCD_Test();
	~CCD_Test();
	void ConvertGBKToUtf8(CString &strGBK);
	void ConvertUtf8ToGBK(CString &strGBK);
	BOOL SWMsgCheckShow();


	//CATMSRecord m_AtmsRecord;
	//CTasFuntion m_TasFun;
	
	//TCHAR	m_tszComputerName[32];
	
	CString m_MIMSMsg;
	CString m_SPECInfo;
	CString m_WOInfo;
	CString m_DataPathPN;

	BOOL CheckGlodenSample();
	BOOL SaveFusionData(char *pTmpr,pTestStepShowInfo pData);

CString m_strCDReportFile,m_strScanRawFile,m_strtempletfile;

	int m_nProductType;
	pInterleaverProcessInfo m_pStepInfoPtr;
	pTestStepShowInfo m_pStepShow;
	int m_nstartCH,m_nstopCH,m_nstep;
	CString m_strparaaddre[4][5];
	double m_dblparabw[4][5];
	int m_npara[4];
		_Application   ExcelApp; 
	Workbooks      wbsMyBooks; 
	_Workbook      wbMyBook; 
	Worksheets     wssMysheets; 
	_Worksheet     wsMysheet; 
	Range          rgMyRge; 
	
// Dialog Data
	//{{AFX_DATA(CCD_Test)
	enum { IDD = IDD_DLG_CDMANAGER };
	CColorText_Static	m_strcdoffsetname;
	CEdit	m_ctrlWL;
	CEdit	m_ctrlIL;
	CEdit	m_ctrlcdoffset;
	CColorText_Static	m_strwlname;
	CColorText_Static	m_strmaxilname;
	CComboBox	m_ctrTJname;
	CEdit	m_ctrlDCM1value;
	CEdit	m_ctrlDCM2value;
	CColorText_Static	m_strDCM2NAME;
	CColorText_Static	m_strDCM1NAME;
	CEdit	m_ctrlsettemp;
	CColorText_Static	m_strsettempname;
	CColorText_Static	m_ctrlCDname;
	CEdit	m_ctrlCDIPaddar;
	CButton	m_ctrlphoto;
	CButton	m_ctrloutput;
	CButton	m_ctrlscan;
	CNTGraph	m_ctrlNTFSR1;
	CNTGraph	m_ctrlNTFSR2;
	CString	m_dbSetTemp;
	CString	m_strDCM1;
	CString	m_strDCM2;
	CString	m_strcdoffset;
	CString	m_strIL;
	CString	m_strWL;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CCD_Test)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CCD_Test)
	afx_msg void OnCD_Scan();
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void Onshowphoto();
	afx_msg void OnSendPaperless();
	afx_msg void OnPairSNinput();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CD_TEST_H__39CE5D3F_A761_4FFE_82A9_119C3BF8B89C__INCLUDED_)
