// MainFrm.h : interface of the CMainFrame class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_MAINFRM_H__EB2DEA00_78A8_45E1_8D02_434C70152A2E__INCLUDED_)
#define AFX_MAINFRM_H__EB2DEA00_78A8_45E1_8D02_434C70152A2E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "BasicClass.h"
#include "MyMenu.h"
#include "LogInfoDlg.h"
#include "TestItemView.h"
#include "TreeInfoView.h"
#include "WSSAutoTestSystemView.h"
#include "MyPropertySheet.h"
#include "DefStatic.h"
#include "XMLControl.h"
#include "AccessSQLCtrl.h"
#include "..\\include\\userdefined.h"
#include "ProgStatusBar.h"
#include "TasFuntion.h"


class CMainFrame : public CFrameWnd
{
	
protected: // create from serialization only
	CMainFrame();
	DECLARE_DYNCREATE(CMainFrame)

// Attributes
public:
	//////////////////////////与系统相关////////////////////////////
	CLogInfoDlg*  m_plogDlg;
	CTestItemView * m_pTestItemView;
	CTreeInfoView * m_pTreeInfoView;
	CWSSAutoTestSystemView* m_pShowView;
	CBasicClass m_basicoper;
	CTasFuntion m_TasFun;
	char m_OutStationID[64];
	char m_OutStationName[64];
	CATMSRecord m_FusionTemplt;

	BOOL LoadFusionTemplt();
	BOOL SWMsgCheckShow();
	void ConvertGBKToUtf8(CString &strGBK);
	void ConvertUtf8ToGBK(CString &strGBK);
	BOOL GetStepParamInfoFromFusion(bool bAllCH, LPCSTR lpstrStepCaption, LPCSTR lpTemp, pTestStepShowInfo pData);

	CString m_UserMsg;
	CString m_PNInfo;
	CString m_SNInfo;
	CString m_FusionProcess;
	CString m_SoftID;
	CString m_LoginMode;
	CString m_SecondCalMsg;
	CString m_SecondCalPSW;
	CString m_MESMode;
	CString m_CurProcessInfo;
	CString m_TestProcessInfo;
	char m_tszComputerName[32];

	BOOL m_bLoadInfo;
	int  m_nTestParamCount;
	int  m_nTestStepCount;    //测试步骤总数

	CComboBox  m_ctrlPN;
	CEdit   m_ctrlSN;
	CDefStatic PNStatic,SNStatic;

	CString m_strProductSN;
	CString m_SaveDataPath;
	CString m_strPN;
    BOOL m_bspeccheck;
	bool m_bAllCH;
	CXMLControl m_ctrxml;
	stAtdSNInfo m_stSNInfo;
	CAccessSQLCtrl m_AccessCtrl;
	WORD m_wSpecsum;
	stInterleaverSPECInfo  m_stSpecinfo[INTERLEAVERPROCESSCOUNT];
	stInterleaverProcessInfo m_stStepInfo[INTERLEAVERPROCESSCOUNT];
	stInterleaverStatus  m_stStepStatus[INTERLEAVERPROCESSCOUNT];
	stInterleaverTestParam m_stTestParamInfo[INTERLEAVERPROCESSCOUNT];
	stTestStepShowInfo  m_stStepShow;
	stInterleaverSystemConfigInfo  m_stSystemConfig;
	
	
	stInterleaverAtdProcessInfo  m_stTestProcess;
	stInterleaverStatus  m_stTestStatus;
	CString m_strXMLFile;
	CString m_strErrorMsg;

// Operations
public:
	////////////////////////////测试相关/////////////////////
	BOOL SetFileByMSMQ(CString strFile);
    BOOL initalConfigInfo();
	BOOL DoProcessInfo();
	BOOL DoStepInfo(int nStepIndex);
	BOOL DownLoadTestXML();
	BOOL ParaseXMLToGetStepParam(pInterleaverProcessInfo pDataInfo,LPCSTR lpstrTemp="RT");
	void SplitPortName(LPCSTR lpPortNameArry);
	////////////////////////////系统相关/////////////////////
	void TerminateProgramThread();
	void YieldToPeers();
	void SetToolBarStyle();
	void SetToolBar1Style();
	void SetMenuStyle();
	BOOL GetProductInfoFromFusion(pAtdSNInfo snInfo);
	
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // control bar embedded members
	CProgStatusBar  m_wndStatusBar;
	CToolBar    m_wndToolBar;
	CToolBar    m_OperToolBar;
	CImageList m_toolimages;
	CReBar m_rebar;
	CReBar m_rebar2;
	
	CImageList m_imagelist;
	
	CSplitterWnd m_splitter;
    CSplitterWnd m_splitter2;
	CMyMenu m_menu;
	
	
	


// Generated message map functions
protected:
	//{{AFX_MSG(CMainFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnShowLog();
	afx_msg void OnShowTable();
	afx_msg void OnStartTesting();
	afx_msg void OnStopTesting();
	afx_msg void OnSkipTesting();
	afx_msg void OnAbout();
	afx_msg void OnLoadInfo();
	afx_msg void OnSetfocusSN();
	afx_msg LRESULT OnProgress(WPARAM wp, LPARAM lp);
	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAINFRM_H__EB2DEA00_78A8_45E1_8D02_434C70152A2E__INCLUDED_)
