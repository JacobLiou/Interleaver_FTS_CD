// InputSN.cpp : implementation file
//

#include "stdafx.h"
#include "wssautotestsystem.h"
#include "InputSN.h"
#include "MainFrm.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// InputSN property page

IMPLEMENT_DYNCREATE(InputSN, CPropertyPage)

InputSN::InputSN() : CPropertyPage(InputSN::IDD)
{
	//{{AFX_DATA_INIT(InputSN)
	m_strdcmuse = _T("1");
	
	m_strcorepn= _T("");
	for (int n=0;n<10;n++)
	{
      m_strcoersn[n].Format("%d",n+1);
	  m_strdcmsn[n].Format("%d",n+1);
	}
	//}}AFX_DATA_INIT
}

InputSN::~InputSN()
{
}

void InputSN::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(InputSN)
	DDX_Text(pDX, IDC_EDIT21, m_strdcmuse);
	DDX_Text(pDX, IDC_EDIT22, m_strcorepn);


	DDX_Text(pDX, IDC_EDIT3, m_strcoersn[0]);
	DDX_Text(pDX, IDC_EDIT4, m_strcoersn[1]);
	DDX_Text(pDX, IDC_EDIT5, m_strcoersn[2]);
	DDX_Text(pDX, IDC_EDIT6, m_strcoersn[3]);
	DDX_Text(pDX, IDC_EDIT7, m_strcoersn[4]);
	DDX_Text(pDX, IDC_EDIT8, m_strcoersn[5]);
	DDX_Text(pDX, IDC_EDIT9, m_strcoersn[6]);
	DDX_Text(pDX, IDC_EDIT10, m_strcoersn[7]);
	DDX_Text(pDX, IDC_EDIT23, m_strcoersn[8]);
	DDX_Text(pDX, IDC_EDIT24, m_strcoersn[9]);

	DDX_Text(pDX, IDC_EDIT13, m_strdcmsn[0]);
	DDX_Text(pDX, IDC_EDIT14, m_strdcmsn[1]);
	DDX_Text(pDX, IDC_EDIT15, m_strdcmsn[2]);
	DDX_Text(pDX, IDC_EDIT16, m_strdcmsn[3]);
	DDX_Text(pDX, IDC_EDIT17, m_strdcmsn[4]);
	DDX_Text(pDX, IDC_EDIT18, m_strdcmsn[5]);
	DDX_Text(pDX, IDC_EDIT19, m_strdcmsn[6]);
	DDX_Text(pDX, IDC_EDIT20, m_strdcmsn[7]);
	DDX_Text(pDX, IDC_EDIT25, m_strdcmsn[8]);
	DDX_Text(pDX, IDC_EDIT26, m_strdcmsn[9]);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(InputSN, CPropertyPage)
	//{{AFX_MSG_MAP(InputSN)
	ON_BN_CLICKED(IDOK, OnSavedata)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// InputSN message handlers

void InputSN::OnSavedata() 
{
	// TODO: Add your control notification handler code here
	CString strURL,strMsg;
	UpdateData();
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	m_dwcoersnnumber=0;
	m_dwdcmsnnumber=0;
	CString strPN[10];
	strPN[0]=m_strcorepn;
/*
	for (int n=0;n<atoi(m_strcoersnnumber);n++)
	{
       	strURL.Format("%s%s",pMainWnd->m_stSystemConfig.strPaperlessSNURL,m_strcoersn[n]);
		
		//从无纸化系统中获得当前SN产品的基本信息
		if (!pMainWnd->m_ctrxml.GetProductInfoFromPaperless(strURL,&pMainWnd->m_stSNInfo)) 
		{
			strMsg.Format("%s\n无纸化上获得PN错误",pMainWnd->m_ctrxml.GetErrorMsg());
			MessageBox("无纸化上获得PN错误");
			return;
		}
		strPN[n]=pMainWnd->m_stSNInfo.strPN;
		if (n>0)
		{
			if (0!=strcmp( strPN[n], strPN[n-1]))
			{
				strMsg.Format("第%d个SN无纸化查询到的PN(%s)和上一个PN(%s)的不一致",n+1, strPN[n],strPN[n-1]);
				MessageBox(strMsg);
				return;
			} 
		}
	}
	*/
	CString strTemp,strscript,strkey,strvalue;
	CString striniptah; 
	CString strdatapath;
	int error = -1;
	strdatapath.Format("%s\\config\\ParamConfig\\Data_path.ini",g_chrcfgpath);

	error = GetPrivateProfileString("data_path", "CORE_path", "ERROR", m_strcoerallpath.GetBuffer(MAX_PATH), MAX_PATH, strdatapath);
	if (error < 1)
	{
		MessageBox("读取CORE_path文件出错!", "ERROR", MB_ICONERROR);
		return ;
	}
	error = GetPrivateProfileString("data_path", "DCM_path", "ERROR", m_strdcmallpath.GetBuffer(MAX_PATH), MAX_PATH, strdatapath);
	if (error < 1)
	{
		MessageBox("读取DCM_path文件出错!", "ERROR", MB_ICONERROR);
		return ;
	}
	
	strTemp = pMainWnd->m_basicoper.ExtractFilePath();
	striniptah.Format("%s\\CD_Scan\\amalgamate.ini",strTemp);
	WritePrivateProfileString("COER", "DCM_use", m_strdcmuse, striniptah);
	WritePrivateProfileString("COER", "PN", strPN[0], striniptah);
	strvalue.Format("%s\\config\\ParamConfig\\%s.ini",g_chrcfgpath,strPN[0]);
	if (!g_basicobj.IsTheFileExist(strvalue))
	{
		strMsg.Format("未找到%s文件，请检查PN输入是否正确或者配置文件有缺失",strvalue);
		MessageBox(strMsg);
		return;
		
	}
  	WritePrivateProfileString("COER", "Parafile", strvalue, striniptah);
	strscript.Format("%s\\config\\ExcelTemplate\\%s_script_ODD_NOPDL.txt",g_chrcfgpath,strPN[0]);	
		if (!g_basicobj.IsTheFileExist(strscript))
	{
		strMsg.Format("未找到%s文件，请检查PN输入是否正确或者配置文件有缺失",strscript);
		MessageBox(strMsg);
		return;
		
	}
	WritePrivateProfileString("COER", "script_odd_path", strscript, striniptah);
	strscript.Format("%s\\config\\ExcelTemplate\\%s_script_EVEN_NOPDL.txt",g_chrcfgpath,strPN[0]);
		if (!g_basicobj.IsTheFileExist(strscript))
	{
		strMsg.Format("未找到%s文件，请检查PN输入是否正确或者配置文件有缺失",strscript);
		MessageBox(strMsg);
		return;
		
	}
	WritePrivateProfileString("COER", "script_even_path", strscript, striniptah);
	
	for (int n=0;n<10;n++) 
	{
		if (m_strcoersn[n].GetLength()<5)
		{
			continue;
		}
		strkey.Format("SN_%d",n+1);
		WritePrivateProfileString("COER", strkey, m_strcoersn[n], striniptah);
		strkey.Format("PATH_%d",n+1);
		strTemp.Format("%s\\%s",m_strcoerallpath,m_strcoersn[n]);
		if (-1 == GetFileAttributes(strTemp))
		{
			strMsg.Format("未找到%s文件夹，请检查SN输入是否正确",strTemp);
			MessageBox(strMsg);
			return;
		}
	    WritePrivateProfileString("COER", strkey, strTemp, striniptah);	
		m_dwcoersnnumber++;

	}
	int n = 0;
	for ( n=0;n<10;n++) 
	{
		if (m_strdcmsn[n].GetLength()<5)
		{
			continue;
		}
		strkey.Format("SN_%d",n+1);
		WritePrivateProfileString("DCM1", strkey, m_strdcmsn[n], striniptah);
		strkey.Format("PATH_%d",n+1);
		strTemp.Format("%s\\%s",m_strdcmallpath,m_strdcmsn[n]);
			if (-1 == GetFileAttributes(strTemp))
		{
			strMsg.Format("未找到%s文件夹，请检查SN输入是否正确",strTemp);
			MessageBox(strMsg);
			return;
		}
	    WritePrivateProfileString("DCM1", strkey, strTemp, striniptah);

		m_dwdcmsnnumber++;
	}
	strTemp.Format("%d",m_dwcoersnnumber);
	WritePrivateProfileString("COER", "coer_sum", strTemp, striniptah);
	strTemp.Format("%d",m_dwdcmsnnumber);
	WritePrivateProfileString("DCM1", "dcm1_sum", strTemp, striniptah);
	MessageBox("SN输入完成！");
		char chCurModName[1024] = "";
	GetModuleFileName(NULL, chCurModName, 1024);
	char drive[1024], path[1024], name[1024], ext[32];
	_splitpath(chCurModName, drive, path, name, ext);
		CString strFileName;
	strFileName.Format("%s%s\CD_Scan\\CD_Scan.exe", drive, path);
	
	WinExec(strFileName, SW_NORMAL);
	//	pMainWnd->m_plogDlg->LogInfo("SN输入完成！",COLOR_BLUE);
/*
WritePrivateProfileStringA(
    LPCSTR lpAppName,
    LPCSTR lpKeyName,
    LPCSTR lpString,
    LPCSTR lpFileName
    );*/

}
