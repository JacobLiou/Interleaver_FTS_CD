#if !defined(AFX_DATAHANDLEDLG_H__00544CE4_F2C6_415D_94A2_891E7D23811A__INCLUDED_)
#define AFX_DATAHANDLEDLG_H__00544CE4_F2C6_415D_94A2_891E7D23811A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DataHandleDlg.h : header file
//
#include "..\\include\\userdefined.h"
#include "ColorListBox.h"
#include "SWSOperDlg.h"
#include "..\\include\\excel.h"
#include "specchoose.h"
#define INTERLEAVER_MAX_PORTCOUNT 4;

/////////////////////////////////////////////////////////////////////////////
// CDataHandleDlg dialog

class CDataHandleDlg : public CPropertyPage
{
	DECLARE_DYNCREATE(CDataHandleDlg)

// Construction
public:
	CDataHandleDlg();
	~CDataHandleDlg();
	BOOL GetTestDataFromExcel(PChSummerize pstPortParaSummerize,int nPortCount);
	BOOL GetTestDataFromExcelCH(PChSummerize pstPortParaSummerize,int nPortCount);
	void ReleaseExcel();
	BOOL GetSWSScanSavePath(CString &strPath);
	BOOL GetSWSScanSavePathchange(CString &strPath);
	void SetTestInfo(pInterleaverProcessInfo pDataInfo,pTestStepShowInfo pData);
	BOOL GetReportParameter();
	void InitAllGlobePoint();

	BOOL GetOrigenalDataFromTxt(CString strFileName, CString &strErr);
	void InitializeITUInfo();
	BOOL GetDataIndex(double* pdblDataArray,DWORD dwSampleCount, double dblITUFreq, double dblOffSet, PDWORD pdwStartIndex, PDWORD pdwStopIndex);
    void CwValue(int cw_type);
	void CwstopValue(int cw_type);
	void ItuValue();
	BOOL ExcelValue();
	void MaxMinIlValue(int excel_num,int channel_num, double *dblmax_il, double *dblmin_il);
	double IsoValue(int excel_num, int channel_num, double iso_offset, double offset, double *dblAdjTotalISO,int nmodel=0);
	DWORD IL_ITU(double itu_f, int channel_num);
	double RippleValue(int channel_num,int excel_num,double offset);
	double PDLValue(int channel_num,int excel_num, double offset);
	double OnGainUniformity();
	BOOL ExcelValueFor200G();
	double MinIlValue(int excel_num, int channel_num);
	DWORD RetrievePortIndex(DWORD dwActiveChIndex,DWORD dwCurveCount);
	void MinMaxIL();
	void ReleaseAllGlobePoint();
	void SetSWSOperDlg(CSWSOperDlg * pDlg);
	void SetNTGraphPtr(CNTGraph* NTGraphPtr );
	BOOL InitializeExcel();
	void WriteDataToExcel(PChSummerize pstChannelParaSummerize);
	void ShowInfoToListBox(CString strMsg);
	void fnSaveSummerize(PChSummerize pstChannelParaSummerize);
	BOOL GetPaperlessPath(CString &strPath);
// Dialog Data
	//{{AFX_DATA(CDataHandleDlg)
	enum { IDD = IDD_DLG_DATA_HANDLE };
	CColorListBox	m_ctrlList;
	double	m_dbSetTemp;
	CString	m_strdatepath;
	CString	m_strconfigpath;
	BOOL	m_bcheck;
	BOOL	m_bchange;
	BOOL	m_bcheckH;
	BOOL	m_bcheckL;
	BOOL	m_bcheckR;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CDataHandleDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CDataHandleDlg)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBtnReport();
	afx_msg void OnBtnSendPaperless();
	afx_msg void OnDoReport();
	afx_msg void Oninifilepath();
	afx_msg void Onopendatefilepath();
	afx_msg void OnTDL();
	afx_msg void Ondoublecheck();

	afx_msg void OnRadio2();
	afx_msg void OnRadioA();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	BOOL Getmodulespecinfo();
	BOOL GetspecGroupinfo();
	double PortIsoValue(int excel_num, int channel_num, double iso_offset);
	void fnSaveSummerize1X4(PChSummerize pstChannelParaSummerize);
	BOOL GetTestDataFromExcel1X4(PChSummerize pstPortParaSummerize,int nPortCount);
	void WriteDataToExcel1X4(PChSummerize pstChannelParaSummerize);
	void RecursiveFindFile(CString strfolder, CString *strfilename,CString *strfilepath,DWORD *dwfielsum,CString strfiletype);
	pInterleaverProcessInfo m_pStepInfoPtr;
	pTestStepShowInfo m_pStepShow;
    void UPpaperless(CString strPath,bool bmux);
	int  Checkdoubletest();
  BOOL m_bReadspecgroup;
  BOOL m_bsigle;
	STParameter m_InitPara;
	STspecSummerize  m_specPara;
	STspecSummerize  m_specgroup[20];
	CString m_strspecname[20];
	CString m_strspecpath[20];
	CString m_strmodulespecname;
DWORD m_nspecsum;
	info_file* file_output;
	info_excel excel[MAX_PATH];
	info_cw    cw[BW_NUM][MAX_PATH];
	info_cw    cwstop[BW_NUM][MAX_PATH];
	info_il    maxline_il[MAX_PATH];
		info_il    il[MAX_PATH];
		info_il    minline_il[MAX_PATH];
			info_il    avgline_il[MAX_PATH];
	info_itu   itu[MAX_PATH];
	STFinalData	TotalTestData;
	DWORD      m_pdwChCountPerCurve[MAX_PATH];
	int m_nProductType;
	int m_nTotalChanel;
	int m_nTypeAB;
    double m_dbl1X4WDL,m_dblWDL,m_dblTDL[4];
	CSWSOperDlg *m_SWSOperPtr;
 
	CString m_strSWSReportFile;
	CString m_strSWSReportFiletwo;
	CString m_strSWSReportFiletemp;
	CString m_strScanRawFile;
    bool  m_bmux;
    DWORD m_dwmarkindex[4];
	double m_dblavgIL[3][200];
	double m_dblccf[200];
	int m_nportchannel;
     DWORD m_dwISOcheck;
	double m_dbladjISO[5][2];
	double m_dblfirstITU[3];
	_Application   ExcelApp; 
	Workbooks      wbsMyBooks; 
	_Workbook      wbMyBook; 
	Worksheets     wssMysheets; 
	_Worksheet     wsMysheet; 
	Range          rgMyRge; 
		CString     strReportTemplate;
		CString  m_strrepvalue[100];
		BOOL m_bfourline,m_bP1P2;
CString m_strspecinfo[20];
		
	CString strspecname[20];
	int nworkspec;
	int nchoosespecindex;
	bool m_bchoose;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DATAHANDLEDLG_H__00544CE4_F2C6_415D_94A2_891E7D23811A__INCLUDED_)
