// CD_Test.cpp : implementation file
//

#include "stdafx.h"
#include "wssautotestsystem.h"
#include "CD_Test.h"
#include "MainFrm.h"
#include <locale.h>


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCD_Test property page

IMPLEMENT_DYNCREATE(CCD_Test, CPropertyPage)

CCD_Test::CCD_Test() : CPropertyPage(CCD_Test::IDD)
{
	//{{AFX_DATA_INIT(CCD_Test)
	m_dbSetTemp = _T("23");
	m_strDCM1 = _T("");
	m_strDCM2 = _T("");
	m_strcdoffset = _T("");
	m_strIL = _T("");
	m_strWL = _T("");
	//}}AFX_DATA_INIT
}

CCD_Test::~CCD_Test()
{
}

void CCD_Test::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCD_Test)
	DDX_Control(pDX, IDC_STATIC_cdoffset, m_strcdoffsetname);
	DDX_Control(pDX, IDC_EDIT_wl, m_ctrlWL);
	DDX_Control(pDX, IDC_EDIT_IL, m_ctrlIL);
	DDX_Control(pDX, IDC_EDIT_cdoffset, m_ctrlcdoffset);
	DDX_Control(pDX, IDC_STATIC_wl, m_strwlname);
	DDX_Control(pDX, IDC_STATIC_maxil, m_strmaxilname);
	DDX_Control(pDX, IDC_COMBO1, m_ctrTJname);
	DDX_Control(pDX, IDC_EDIT1_DCM1, m_ctrlDCM1value);
	DDX_Control(pDX, IDC_EDIT2_DCM2, m_ctrlDCM2value);
	DDX_Control(pDX, IDC_STATIC_DCM2, m_strDCM2NAME);
	DDX_Control(pDX, IDC_STATIC_DCM1, m_strDCM1NAME);
	DDX_Control(pDX, IDC_EDIT_settemp, m_ctrlsettemp);
	DDX_Control(pDX, IDC_STATIC_setemp, m_strsettempname);
	DDX_Control(pDX, IDC_BUTTON2, m_ctrlphoto);
	DDX_Control(pDX, IDC_BUTTON4, m_ctrloutput);
	DDX_Control(pDX, IDC_BUTTON1, m_ctrlscan);
	DDX_Control(pDX, IDC_NTGRAPH_FSR1, m_ctrlNTFSR1);
	DDX_Control(pDX, IDC_NTGRAPH_FSR2, m_ctrlNTFSR2);
	DDX_Text(pDX, IDC_EDIT_settemp, m_dbSetTemp);
	DDX_Text(pDX, IDC_EDIT1_DCM1, m_strDCM1);
	DDX_Text(pDX, IDC_EDIT2_DCM2, m_strDCM2);
	DDX_Text(pDX, IDC_EDIT_cdoffset, m_strcdoffset);
	DDX_Text(pDX, IDC_EDIT_IL, m_strIL);
	DDX_Text(pDX, IDC_EDIT_wl, m_strWL);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCD_Test, CPropertyPage)
//{{AFX_MSG_MAP(CCD_Test)
ON_BN_CLICKED(IDC_BUTTON1, OnCD_Scan)
ON_WM_SIZE()
ON_BN_CLICKED(IDC_BUTTON2, Onshowphoto)
ON_BN_CLICKED(IDC_BUTTON4, OnSendPaperless)
	ON_BN_CLICKED(IDC_BUTTON5, OnPairSNinput)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCD_Test message handlers

void CCD_Test::OnCD_Scan() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	
	if (m_dbSetTemp=="")
	{
		pMainWnd->m_plogDlg->LogInfo("请输入测试的温度",COLOR_RED);
		return;
	}	
	
	if (strlen(pMainWnd->m_OutStationID) == 0)
	{
		AfxMessageBox("工位代号 未配置，无法进行测试，请联系技术员！");
		return;
	}
	//rjf test
	/*if (!CheckGlodenSample())
		return;
	/*if (!CheckProductInfo())
		return;*/
	//通过原始扫描文件获得导表后文件名
	if (!GetCDSaveFileName()) 
	{
		MessageBox("获得SWS导表文件路径错误");
		return;
	}
	if (!CreatCfgFile())
	{
		MessageBox("创建新的CD扫描配置文件失败!", "ERROR", MB_ICONERROR);
		return ;
	}
	char chCurModName[1024] = "";
	GetModuleFileName(NULL, chCurModName, 1024);
	char drive[1024], path[1024], name[1024], ext[32];
	_splitpath(chCurModName, drive, path, name, ext);
	CString strFileName;
	strFileName.Format("%s%s\\CD_Scan\\CD_Scan.exe", drive, path);
	
	WinExec(strFileName, SW_NORMAL);
}

BOOL CCD_Test::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// TODO: Add extra initialization here
	//m_ctrlCDname.Set_BackColor(RGB(162,255,255)); //控件背景色  
	//m_ctrlCDname.Set_TextColor(RGB(0,0,0)); //字体颜色  
	m_nProductType=0;
	m_strsettempname.SetFont(200, _T("宋体")); //设置显示字体和大小
	//CString strCMDLine=AfxGetApp()->m_lpCmdLine;
	
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();


	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}




void CCD_Test::ConvertGBKToUtf8(CString &strGBK)
{
	int len = MultiByteToWideChar(CP_ACP, 0, (LPCTSTR)strGBK, -1, NULL, 0);
	wchar_t * wszUtf8 = new wchar_t[len];
	memset(wszUtf8, 0, len);
	MultiByteToWideChar(CP_ACP, 0, (LPCTSTR)strGBK, -1, wszUtf8, len);
	len = WideCharToMultiByte(CP_UTF8, 0, wszUtf8, -1, NULL, 0, NULL, NULL);
	char *szUtf8 = new char[len + 1];
	memset(szUtf8, 0, len + 1);
	WideCharToMultiByte(CP_UTF8, 0, wszUtf8, -1, szUtf8, len, NULL, NULL);
	strGBK = szUtf8;
	delete[] szUtf8;
	delete[] wszUtf8;
}

void CCD_Test::ConvertUtf8ToGBK(CString &strGBK)
{
	int len = MultiByteToWideChar(CP_UTF8, 0, (LPCTSTR)strGBK, -1, NULL, 0);
	wchar_t * wszUtf8 = new wchar_t[len];
	memset(wszUtf8, 0, len);
	MultiByteToWideChar(CP_UTF8, 0, (LPCTSTR)strGBK, -1, wszUtf8, len);
	len = WideCharToMultiByte(CP_ACP, 0, wszUtf8, -1, NULL, 0, NULL, NULL);
	char *szUtf8 = new char[len + 1];
	memset(szUtf8, 0, len + 1);
	WideCharToMultiByte(CP_ACP, 0, wszUtf8, -1, szUtf8, len, NULL, NULL);
	strGBK = szUtf8;
	delete[] szUtf8;
	delete[] wszUtf8;
}

void CCD_Test::OnSize(UINT nType, int cx, int cy) 
{
	CPropertyPage::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	if (IsWindowVisible())
	{
		RECT rect;
		int nWidth,nHeight;
		GetClientRect(&rect);
		nWidth = rect.right - rect.left;
		nHeight = rect.bottom-rect.top;
		//m_ctrlStepInfo.SetWindowPos(this,0,0,rect.right,rect.top+30,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_ctrlNTFSR1.SetWindowPos(this,0,rect.top+5,rect.right/2-30,nHeight/3*2,SWP_NOZORDER|SWP_SHOWWINDOW);
		//m_ctrlChGroupBox.SetWindowPos(this,1,rect.top+35+nHeight/2+5,250,nHeight/2-1,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_ctrlNTFSR2.SetWindowPos(this,rect.right/2+50,rect.top+5,rect.right/2-5,nHeight/3*2,SWP_NOZORDER|SWP_SHOWWINDOW);
		//dongm
		m_strcdoffsetname.SetWindowPos(this,rect.right/2-25,rect.top+5,60,50,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_ctrlcdoffset.SetWindowPos(this,rect.right/2-25,rect.top+70,60,50,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_strmaxilname.SetWindowPos(this,rect.right/2-25,rect.top+140,60,50,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_ctrlIL.SetWindowPos(this,rect.right/2-25,rect.top+210,60,60,SWP_NOZORDER|SWP_SHOWWINDOW);
		m_strwlname.SetWindowPos(this,rect.right/2-25,rect.top+280,60,50,SWP_NOZORDER|SWP_SHOWWINDOW);
								m_ctrlWL.SetWindowPos(this,rect.right/2-25,rect.top+350,60,50,SWP_NOZORDER|SWP_SHOWWINDOW);
								
								m_strsettempname.SetWindowPos(this,5,nHeight/3*2+50,150,50,SWP_NOZORDER|SWP_SHOWWINDOW);       
								m_ctrlsettemp.SetWindowPos(this,200,nHeight/3*2+50,100,50,SWP_NOZORDER|SWP_SHOWWINDOW);
								
								m_strDCM1NAME.SetWindowPos(this,320,nHeight/3*2+50,50,50,SWP_NOZORDER|SWP_SHOWWINDOW);
								m_ctrlDCM1value.SetWindowPos(this,380,nHeight/3*2+50,200,50,SWP_NOZORDER|SWP_SHOWWINDOW);
								
								m_strDCM2NAME.SetWindowPos(this,590,nHeight/3*2+50,50,50,SWP_NOZORDER|SWP_SHOWWINDOW);
								m_ctrlDCM2value.SetWindowPos(this,650,nHeight/3*2+50,200,50,SWP_NOZORDER|SWP_SHOWWINDOW);
								m_ctrTJname.SetWindowPos(this,870,nHeight/3*2+50,200,100,SWP_NOZORDER|SWP_SHOWWINDOW);
								m_ctrlscan.SetWindowPos(this,5,nHeight/3*2+120,200,50,SWP_NOZORDER|SWP_SHOWWINDOW);
								
								m_ctrlphoto.SetWindowPos(this,400,nHeight/3*2+120,200,50,SWP_NOZORDER|SWP_SHOWWINDOW);
								
								m_ctrloutput.SetWindowPos(this,800,nHeight/3*2+120,200,50,SWP_NOZORDER|SWP_SHOWWINDOW);
								
								
	}
}

void CCD_Test::Onshowphoto() 
{
	// TODO: Add your control notification handler code here
	double dblITU[100];
	double dbloffset[100];
	double dblfreq[20000],dblCD[20000],dblil[20000];
	CString strsp[10];
	int nmakearry[100],nmake=0;
	CString stralignmentfile,strtemp;
	int ncount=(m_nstopCH-m_nstartCH)/m_nstep+1;
	CString tempfilepath,strTemp;
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
    strTemp = pMainWnd->m_basicoper.ExtractFilePath();
	tempfilepath.Format("%s\CD_Scan\\Temp_testfile.txt",strTemp);
	
	//	char* old_locale = _strdup( setlocale(LC_CTYPE,NULL) ); 
	//setlocale( LC_CTYPE, "chs" );
	//CStdioFile file;
	//file.Open(tempfilepath,CStdioFile::modeRead);
	//
	//file.ReadString(stralignmentfile);
	//setlocale( LC_CTYPE, old_locale ); 
	//free( old_locale );
	
	
	CStdioFile file(tempfilepath,CFile::modeRead|CFile::typeText);
	file.ReadString(stralignmentfile);
    file.Close();
	int index=0,ntotal=0;
	if (!g_basicobj.IsTheFileExist(stralignmentfile))
	{
		strtemp.Format("文件%s找不到，请检查！",stralignmentfile);
		MessageBox(strtemp);
		return;
	}
	CStdioFile strreadfile(stralignmentfile,CFile::modeRead|CFile::typeText);
	strreadfile.ReadString(strtemp);
	strreadfile.ReadString(strtemp);
	while (strreadfile.ReadString(strtemp))
	{
		
		strsp[7].Empty();
		SplitPortName(strtemp,strsp);
		if (strsp[7]!="")
		{
			dblil[index]=atof(strsp[2]);
			dblfreq[index]=atof(strsp[6]);
			dblCD[index]=atof(strsp[7]);
		}
		else
		{
			strreadfile.Close();
			break;
		}	   
		
		index++;
	}
	ntotal=index;
	
	for (int j=1;j<ntotal-1;j++)
	{
		if ((fabs(dblCD[j-1])>fabs(dblCD[j]))&&(fabs(dblCD[j+1])>fabs(dblCD[j])))
		{
			nmakearry[nmake]=j;
			nmake++;
			if (nmake>99)
			{
				MessageBox("文件数据不对，检查数据！");
				return;
			}
		}
	}
	for (int i=0;i<ncount;i++)
	{
		dblITU[i]=m_nstartCH+i*m_nstep;
	}
	double dbldiff=100000,dbldiffmax=-1000,dbldiffmax2=-1000;
	int noffsetmax=0,noffsetmax2=0;
	int nITUarry[100];
	
    double dblfreq1,dblfreq2;
    dblfreq1=m_nstartCH;
    dblfreq2=m_nstopCH;
	double dblmaxil=0,dblminil=100;
    for (int k=0;k<ncount;k++)
	{
		
		dbldiff=100000;
       	for (int g=0;g<nmake;g++)
		{
			if (fabs(dblfreq[nmakearry[g]]-dblITU[k])<dbldiff)
			{
                dbldiff=fabs(dblfreq[nmakearry[g]]-dblITU[k]);
				nITUarry[k]=nmakearry[g];
			}
       	}
        
		dbloffset[k]=dbldiff;
		if (dbldiff>dbldiffmax) 
		{
			dbldiffmax=dbldiff;
			noffsetmax=k;
			
		}
		else
		{
			if (dbldiff>dbldiffmax2) 
			{
				dbldiffmax2=dbldiff;
                noffsetmax2=k;
			}
		}
		
		
    }
	int k = 0;
	for ( k=0;k<ntotal;k++)
	{
		if ((fabs(dblfreq[k])>dblfreq1)&&(fabs(dblfreq[k])<dblfreq2))
		{
			if (fabs(dblil[k])>fabs(dblmaxil))
			{
				dblmaxil=dblil[k];
			}
			if (fabs(dblil[k])<fabs(dblminil))
			{
				dblminil=dblil[k];
			}
		}
	}
	//init NT
	m_strcdoffset.Format("%.2f",dbldiffmax);
	m_strIL.Format("%.2f",fabs(dblmaxil));
	m_strWL.Format("%.2f",fabs(dblmaxil)-fabs(dblminil));
	m_ctrlNTFSR1.ClearGraph();
	m_ctrlNTFSR1.SetElementLineColor(COLOR_YELLOW);
	m_ctrlNTFSR1.SetXGridNumber(20);//设置X轴等分点数，即网格宽度（注意和函数SetRange()的关系）
	m_ctrlNTFSR1.SetYGridNumber(6);//设置Y轴等分点数
	strtemp.Format("CH:%.0f",dblITU[noffsetmax]);
	m_ctrlNTFSR1.SetCaption(strtemp);//设置标题
	m_ctrlNTFSR1.SetXLabel("0.5GHZ/格");//设置横轴名称
	m_ctrlNTFSR1.SetYLabel("CD");//设置纵轴名称
	m_ctrlNTFSR1.SetRange(-10, 10,-90, 90);
	m_ctrlNTFSR1.AutoRange();
	m_ctrlNTFSR2.ClearGraph();
	m_ctrlNTFSR2.SetElementLineColor(COLOR_YELLOW);
	m_ctrlNTFSR2.SetXGridNumber(20);//设置X轴等分点数，即网格宽度（注意和函数SetRange()的关系）
	m_ctrlNTFSR2.SetYGridNumber(6);//设置Y轴等分点数
	strtemp.Format("CH:%.0f",dblITU[noffsetmax2]);
	m_ctrlNTFSR2.SetCaption(strtemp);//设置标题
	m_ctrlNTFSR2.SetXLabel("0.5GHZ/格");//设置横轴名称
	m_ctrlNTFSR2.SetYLabel("CD");//设置纵轴名称
	m_ctrlNTFSR2.SetRange(-10, 10,-90, 90);
	
    for (int p=-5;p<6;p++)
	{
		//m_ctrlNTFSR1.AutoRange();
		//	m_ctrlNTFSR2.AutoRange();
		m_ctrlNTFSR1.PlotXY(dblfreq[nITUarry[noffsetmax]+p]-dblITU[noffsetmax],dblCD[nITUarry[noffsetmax]+p],0);
		m_ctrlNTFSR2.PlotXY(dblfreq[nITUarry[noffsetmax2]+p]-dblITU[noffsetmax2],dblCD[nITUarry[noffsetmax2]+p],0);
	}
	UpdateData(false);
}

void CCD_Test::OnSendPaperless() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	PChSummerize pstChannelParaSummerize = NULL;
	
	
	CString strMsg,strtemp;
	
	
	try
	{
		pstChannelParaSummerize = new STChSummerize[m_nProductType];
		ZeroMemory(pstChannelParaSummerize, m_nProductType*sizeof(STChSummerize));
		for (int nfile=0;nfile<m_nProductType;nfile++)
		{
			CString strPortName = m_pStepShow->stData[nfile].strPortName;
			strPortName.MakeUpper();
			if (m_nProductType > 2)
			{
				if (strPortName.Find("DEMUX-EVEN") != -1)
					m_strCDReportFile.Format("%s-Demux-EVEN-导表.csv", m_strScanRawFile);
				else if (strPortName.Find("DEMUX-ODD") != -1)
					m_strCDReportFile.Format("%s-Demux-ODD-导表.csv", m_strScanRawFile);
				else if (strPortName.Find("MUX-EVEN") != -1)
					m_strCDReportFile.Format("%s-Mux-EVEN-导表.csv", m_strScanRawFile);
				else if (strPortName.Find("MUX-ODD") != -1)
					m_strCDReportFile.Format("%s-Mux-ODD-导表.csv", m_strScanRawFile);
				else
					m_strCDReportFile.Format("%s-Demux-EVEN-导表.csv", m_strScanRawFile);
			}
			else
			{
				if (strPortName.Find("EVEN")!=-1)
				{
					m_strCDReportFile.Format("%s-EVEN-导表.csv", m_strScanRawFile);
					
				}
				else
				{
					m_strCDReportFile.Format("%s-ODD-导表.csv", m_strScanRawFile);
				}
			}
			
			if (!g_basicobj.IsTheFileExist(m_strCDReportFile))
			{
				strtemp.Format("文件%s找不到，请检查！",m_strCDReportFile);
				MessageBox(strtemp);
				return;
			}
			
			Range range;
			CString strItemName;
			VARIANT varTempVal;
			CStdioFile strrepfile(m_strCDReportFile,CFile::modeRead|CFile::typeText);
            strrepfile.ReadString(strtemp);
			strrepfile.ReadString(strtemp);
			strrepfile.ReadString(strtemp);
			CString strvalue[30];
			int m=1;		
			char *s = strtemp.GetBuffer(strtemp.GetLength());
			char *d = ",";
			char *p; 
			p = strtok(s,d); 
			while(p)
			{
				strvalue[m].Format("%s",p);
				p=strtok(NULL,d);
				m++;
			} 
			for (int j=0;j<m_npara[0];j++)
			{
				
				
				pstChannelParaSummerize[nfile].dblGDR[j]=  atof(strvalue[atoi(m_strparaaddre[0][j])]);
			}
			int j = 0;
			for (j=0;j<m_npara[1];j++)
			{
				
				
				pstChannelParaSummerize[nfile].dblGDS[j]=  atof(strvalue[atoi(m_strparaaddre[1][j])]);
			}
			for ( j=0;j<m_npara[2];j++)
			{
				
				
				pstChannelParaSummerize[nfile].dblCD[j]=  atof(strvalue[atoi(m_strparaaddre[2][j])]);
			}
			for ( j=0;j<m_npara[3];j++)
			{
				
				
				pstChannelParaSummerize[nfile].dblPMD[j]=  atof(strvalue[atoi(m_strparaaddre[3][j])]);
			}
			
			strrepfile.Close();	
		}
		if (m_pStepShow->nPortCount>2)
		{
			m_pStepShow->nstart=0;
			m_pStepShow->nstop=4;
			
		}
		else
		{
			m_pStepShow->nstart=0;
			m_pStepShow->nstop=2;
		}
		
		//根据测试步骤信息填写相应的参数到无纸化模板中
		if (m_pStepShow->nPortCount !=m_nProductType ) 
		{
			throw "实际测试Port总数与配置Port总数不一致";
		}
		//获得Excel导表数据后复制给定义的数据结构体
		for (int i=0;i<m_pStepShow->nPortCount;i++)
		{
			// m_pStepShow->stData.nParamCount.
			
			for(int j=0;j<m_pStepShow->stData[i].nParamCount;j++)
			{
				
				if (m_pStepShow->stData[i].stParamDef[j].strName == "GDR")
				{
					for (int ipara=0;ipara<m_npara[0];ipara++)
					{
						if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_dblparabw[0][ipara])< 0.001 ) 
						{
							if (pstChannelParaSummerize[i].dblGDR[ipara] > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i].dblGDR[ipara]< m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//								ShowInfoToListBox("测试GDR不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i].dblGDR[ipara];
						}						
					}			
					
				}
				if (m_pStepShow->stData[i].stParamDef[j].strName == "GDS")
				{
					for (int ipara=0;ipara<m_npara[1];ipara++)
					{
						if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_dblparabw[1][ipara])< 0.001 ) 
						{
							if (pstChannelParaSummerize[i].dblGDS[ipara] > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i].dblGDS[ipara]< m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//								ShowInfoToListBox("测试GDS不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i].dblGDS[ipara];
						}						
					}			
					
				}
				if (m_pStepShow->stData[i].stParamDef[j].strName == "CD")
				{
					for (int ipara=0;ipara<m_npara[2];ipara++)
					{
						if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_dblparabw[2][ipara])< 0.001 ) 
						{
							if (pstChannelParaSummerize[i].dblCD[ipara] > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i].dblCD[ipara]< m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//								ShowInfoToListBox("测试CD不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i].dblCD[ipara];
						}						
					}			
					
				}
				if (m_pStepShow->stData[i].stParamDef[j].strName == "PMD")
				{
					for (int ipara=0;ipara<m_npara[3];ipara++)
					{
						if (fabs(m_pStepShow->stData[i].stParamDef[j].dbBandWidth - m_dblparabw[3][ipara])< 0.001 ) 
						{
							if (pstChannelParaSummerize[i].dblPMD[ipara] > m_pStepShow->stData[i].stParamDef[j].dbMax
								|| pstChannelParaSummerize[i].dblPMD[ipara]< m_pStepShow->stData[i].stParamDef[j].dbMin)
							{
								//	ShowInfoToListBox("测试DGD不在合格范围内");
							}
							m_pStepShow->stData[i].stParamDef[j].dbValue = pstChannelParaSummerize[i].dblPMD[ipara];
						}						
					}			
					
				}
			}
		}
		
		
		if (m_pStepInfoPtr->strNode =="调节")
		{
			//根据不同测试步骤，保存不同数据到XML文件中
			//if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"room",m_pStepShow)) 
			if(!SaveFusionData("RT", m_pStepShow))
			{
				throw"保存测试数据到无纸化模板中错误";
			}
		}
		else if (m_pStepInfoPtr->strNode == "初测")
		{
			//根据不同测试步骤，保存不同数据到XML文件中
			//if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"room",m_pStepShow)) 
			if (!SaveFusionData("RT", m_pStepShow))
			{
				throw"保存测试数据到无纸化模板中错误";	
			}
		}
		else if (m_pStepInfoPtr->strNode == "终测") 
		{
			if(atof(m_dbSetTemp) <5.0)
			{
				//根据不同测试步骤，保存不同数据到XML文件中
				//if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"low",m_pStepShow)) 
				if (!SaveFusionData("LT", m_pStepShow))
				{
					throw"保存测试数据到无纸化模板中错误";	
				}
			}
			else if(atof(m_dbSetTemp) > 20 && atof(m_dbSetTemp) < 45)
			{
				//根据不同测试步骤，保存不同数据到XML文件中
				//if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"room",m_pStepShow)) 
				if (!SaveFusionData("RT", m_pStepShow))
				{
					throw"保存测试数据到无纸化模板中错误";	
				}
			}
			else if(atof(m_dbSetTemp) > 45)
			{
				//根据不同测试步骤，保存不同数据到XML文件中
				//if (!pMainWnd->m_ctrxml.SaveDataToXmlByTagForSWSScanStep(pMainWnd->m_strXMLFile,m_pStepInfoPtr->strTemplateFlag,"high",m_pStepShow))
				if (!SaveFusionData("HT", m_pStepShow))
				{
					throw"保存测试数据到无纸化模板中错误";	
				}
			}
		}
		
		//上传无纸化数据
		/*if (!pMainWnd->SetFileByMSMQ(pMainWnd->m_strXMLFile))
		{
			throw"上传无纸化数据未成功";
		}*/
		
		strMsg.Format("%s-%s测试数据上传无纸化成功!",m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
		pMainWnd->m_plogDlg->LogInfo(strMsg,COLOR_BLUE);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		
		strMsg.Format("%s-%s步骤测试完成\n 请点击信息加载进入下一个步骤测试",m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
		AfxMessageBox(strMsg);
		
		
	}
	catch (char* strMsg)
	{
		pMainWnd->m_plogDlg->LogInfo(strMsg,COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox(strMsg,"提示",MB_OK);
	}
	catch(...)
	{
		pMainWnd->m_plogDlg->LogInfo("出现未知错误",COLOR_RED);
		pMainWnd->m_plogDlg->ShowWindow(SW_SHOW);
		MessageBox("出现未知错误","提示",MB_OK);
	}
	if (pstChannelParaSummerize!=NULL)
	{
		delete [] pstChannelParaSummerize;
		pstChannelParaSummerize =NULL;
	}
	
}

BOOL CCD_Test::SaveFusionData(char *pTmpr, pTestStepShowInfo pData)
{
	bool m_bshow = 0;
	CString strFileName;
	TCHAR tszCurrentFolder[MAX_PATH];
	GetCurrentDirectory(MAX_PATH, tszCurrentFolder);
	char *pcharOutString = NULL;
	char pchrTemplate[1024] = { 0 };
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	strFileName.Format("%s\\Temple\\%s.xml", tszCurrentFolder, pMainWnd->m_strProductSN);
	char chTempPath[MAX_PATH] = { 0 };
	sprintf_s(chTempPath, "%s\\Temple", tszCurrentFolder);
	g_basicobj.CreateFullPath(chTempPath);
	
	bool bTempFlag = pMainWnd->m_TasFun.getProdTestTemplate(pMainWnd->m_strProductSN, pMainWnd->m_FusionProcess, strFileName,
		m_bshow, pchrTemplate, 1024, &pcharOutString);
	if (!bTempFlag)
	{
		CString strMsg = "";
		strMsg.Format("%s", pcharOutString);
		AfxMessageBox(strMsg);
		return FALSE;
	}
	CATMSRecord saveRec;
	saveRec.LoadTemplate(strFileName.GetBuffer(0));
	strFileName.ReleaseBuffer();
	pMainWnd->m_FusionTemplt.SetMfgRecordByKey("Test_Station", pMainWnd->m_OutStationID);
	pMainWnd->m_FusionTemplt.SetMfgRecordByKey("Operator", pMainWnd->m_UserMsg.GetBuffer(0));
	pMainWnd->m_FusionTemplt.SetMfgRecordByKey("Test_Type", TTR_TESTTYPE_TESTDATA);
	if(pMainWnd->m_LoginMode.Find("RD")!=-1)
		pMainWnd->m_FusionTemplt.SetMfgRecordByKey("Perms_Level", TTR_TESTMODE_RD);
	else if (pMainWnd->m_LoginMode.Find("RD") != -1)
		pMainWnd->m_FusionTemplt.SetMfgRecordByKey("Perms_Level", TTR_TESTMODE_DEBUG);
	else
		pMainWnd->m_FusionTemplt.SetMfgRecordByKey("Perms_Level", TTR_TESTMODE_MFG);
	pMainWnd->m_FusionTemplt.SetMiscSoftwareInfo("SOFTWARE2227_ITL_CDFTS", "V1.0.2.0", "2024-05-07", "Jinfang Ruan");
	for (int nIndex = pData->nstart;nIndex < pData->nstop;nIndex++)
	{
		int nPortCount = pMainWnd->m_FusionTemplt.GetAllPortsCount();
		if (nPortCount == 0)
		{
			CString strMsg = "";
			strMsg.Format("模板获取端口数量为空！");
			AfxMessageBox(strMsg);
			return FALSE;
		}
		CPortAttr *pPorts = new CPortAttr[nPortCount];
		pMainWnd->m_FusionTemplt.GetAllPorts(pPorts, nPortCount);
		//pData->stData[nIndex].strPortName.GetBuffer(0)
		char chPortValue[256] = { 0 };
		for (int nPort = 0;nPort < nPortCount;nPort++)
		{
			if (StrStrI(pData->stData[nIndex].strPortName.GetBuffer(0), pPorts[nPort].m_Name) != NULL)
			{
				strcpy_s(chPortValue, pPorts[nPort].m_Value);
				break;
			}
			pData->stData[nIndex].strPortName.ReleaseBuffer();
		}
		
		int nParamCount = pMainWnd->m_FusionTemplt.GetAllParamsCount(pTmpr, "Interleaver", chPortValue);
		if (nParamCount == 0)
			continue;
		CParamAttr *pParam = new CParamAttr[nParamCount];
		int nRes = pMainWnd->m_FusionTemplt.GetParams(pTmpr, "Interleaver", chPortValue, pParam, nParamCount);
		if (nRes != 0)
		{
			char chErrMsg[256] = { 0 };
			pMainWnd->m_FusionTemplt.GetErrMsg(nRes, chErrMsg, 256);
			::MessageBox(NULL, chErrMsg, "发送数据出错!", MB_OK | MB_ICONWARNING);
			return FALSE;
		}
		for (int mx = 0;mx < pData->stData[nIndex].nParamCount;mx++)
		{
			char chValue[64] = { 0 };
			sprintf_s(chValue, 64, "%.4f", pData->stData[nIndex].stParamDef[mx].dbValue);
			//WDL每个Port下只有一个，其他参数还需要根据passband条件查找
			if (pData->stData[nIndex].stParamDef[mx].strName == "WDL")
			{
				for (int i = 0;i < nParamCount;i++)
				{
					if (strcmp(pParam[i].m_Name, "WDL") == 0)
					{
						nRes = pMainWnd->m_FusionTemplt.SetParam(pParam[i].m_TenvKey, pParam[i].m_ObjectKey, pParam[i].m_PortKey, pParam[i].m_CondKey, pParam[i].m_Name, chValue, "", "", "");
						if (nRes != 0)
						{
							char chErrMsg[256] = { 0 };
							pMainWnd->m_FusionTemplt.GetErrMsg(nRes, chErrMsg, 256);
							::MessageBox(NULL, chErrMsg, "发送数据出错!", MB_OK | MB_ICONWARNING);
							return FALSE;
						}
						break;
					}
				}
			}
			else
			{
				for (int i = 0;i < nParamCount;i++)
				{
					//条件判断
					if (strcmp(pParam[i].m_Name, pData->stData[nIndex].stParamDef[mx].strName.GetBuffer(0)) == 0)
					{
						int nSettingCount= pMainWnd->m_FusionTemplt.GetCondSettingCounts(pParam[i].m_CondKey);
						if (nSettingCount == 0)
							continue;
						CSettingAttr *pSettingAttr = new CSettingAttr[nSettingCount];
						nRes = pMainWnd->m_FusionTemplt.GetCondSettingByKey(pParam[i].m_CondKey, pSettingAttr, nSettingCount);
						if (nRes != 0)
						{
							char chErrMsg[256] = { 0 };
							pMainWnd->m_FusionTemplt.GetErrMsg(nRes, chErrMsg, 256);
							::MessageBox(NULL, chErrMsg, "发送数据出错!", MB_OK | MB_ICONWARNING);
							return FALSE;
						}
						BOOL isSamePassband = FALSE;
						for (int nCon = 0;nCon < nSettingCount;nCon++)
						{
							if (strcmp(pSettingAttr[nCon].m_Name, "PASSBAND") == 0)
							{
								if (fabs(atof(pSettingAttr[nCon].m_Value) - pData->stData[nIndex].stParamDef[mx].dbBandWidth) < 0.01)
								{
									isSamePassband = TRUE;								
								}
								break;
							}
						}
						delete[] pSettingAttr;
						if (!isSamePassband)
							continue;
						nRes = pMainWnd->m_FusionTemplt.SetParam(pParam[i].m_TenvKey, pParam[i].m_ObjectKey, pParam[i].m_PortKey, pParam[i].m_CondKey, pParam[i].m_Name, chValue, "", "", "");
						if (nRes != 0)
						{
							char chErrMsg[256] = { 0 };
							pMainWnd->m_FusionTemplt.GetErrMsg(nRes, chErrMsg, 256);
							::MessageBox(NULL, chErrMsg, "发送数据出错!", MB_OK | MB_ICONWARNING);
							return FALSE;
						}
						break;
					}
				}
			}
		}
		delete[] pParam;
	}

	CString strFile = "";
	strFile.Format("%s\\data\\%s.xml", tszCurrentFolder, pMainWnd->m_strProductSN);
	char chDataPath[MAX_PATH] = { 0 };
	sprintf_s(chDataPath, "%s\\data", tszCurrentFolder);
	g_basicobj.CreateFullPath(chDataPath);
	int nRes = pMainWnd->m_FusionTemplt.SaveTestData(strFile.GetBuffer(0));
	strFile.ReleaseBuffer();
	if (nRes != 0)
	{
		char chErrMsg[256] = { 0 };
		pMainWnd->m_FusionTemplt.GetErrMsg(nRes, chErrMsg, 256);
		::MessageBox(NULL, chErrMsg, "发送数据出错!", MB_OK | MB_ICONWARNING);
		return FALSE;
	}
	char *pUploadErr = new char[1024];
	memset(pUploadErr, 0, 1024);
	if (!pMainWnd->m_TasFun.uploadTestData(strFile, &pUploadErr))
	{
		Sleep(1000);
		if (!pMainWnd->m_TasFun.uploadTestData(strFile, &pUploadErr))
		{
			Sleep(1000);
			if (!pMainWnd->m_TasFun.uploadTestData(strFile, &pUploadErr))
			{
				Sleep(1000);
				::MessageBox(NULL, pUploadErr, "发送数据出错!", MB_OK | MB_ICONWARNING);
				return FALSE;
			}
		}
	}

	memset(pUploadErr, 0, 1024);
	if (pMainWnd->m_TasFun.triggerTestResultUpload(pMainWnd->m_strProductSN, &pUploadErr)<0)
	{
		::MessageBox(NULL, pUploadErr, "发送数据出错!", MB_OK | MB_ICONWARNING);
		return FALSE;
	}
	return TRUE;
}


BOOL CCD_Test::CheckGlodenSample()//确认工位状态
{
	//是否点检、goldensimple测试等
	CString strMsg;
	
	char* pcharOutString = NULL;
	DWORD dwNameLen = 32;
	TCHAR m_tszComputerName[32];
	CString strCouName;
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	CString strWorkStation = pMainWnd->m_OutStationID;
	//strUserMsg = "11091";
	if (pMainWnd->m_TasFun.triggerWorkStationVerify)
	{
		bool m_Flag = pMainWnd->m_TasFun.triggerWorkStationVerify(strWorkStation, pMainWnd->m_UserMsg, "", &pcharOutString);
		if (!m_Flag)
		{
			strMsg.Format("Goldensample 未测试，%s,%s,%s", pMainWnd->m_UserMsg, strWorkStation, pcharOutString);
			AfxMessageBox(strMsg);
			return false;
		}
	}
	strMsg.Format("goldensimple 测试信息，%s,%s", pMainWnd->m_UserMsg, strWorkStation);
	//AfxMessageBox(strMsg);
	return true;

}

BOOL CCD_Test::GetCDScanSavePath(CString &strPath)
{
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	if (m_pStepInfoPtr !=NULL && m_pStepShow!=NULL)
	{		
		
		//确认双线或者四线
		if (m_pStepShow->nPortCount >2)
		{
			//			GetDlgItem(IDC_RADIO_MUX)->ShowWindow(SW_SHOW);
			//			GetDlgItem(IDC_RADIO_DEMUX)->ShowWindow(SW_SHOW);
			m_nProductType =4;
        }
		else
		{
			//			GetDlgItem(IDC_RADIO_MUX)->ShowWindow(SW_HIDE);
			//			GetDlgItem(IDC_RADIO_DEMUX)->ShowWindow(SW_HIDE);
			m_nProductType =2;
		}
		
		strPath = pMainWnd->m_SaveDataPath;
		//根据测试步骤获得保存数据路径
		/*if (!pMainWnd->m_AccessCtrl.GetSWSScanDataPathByProcess(m_pStepInfoPtr,m_nProductType,strPath))
		{
            AfxMessageBox(pMainWnd->m_AccessCtrl.GetErrorMsg());
			return FALSE;
		}*/
	}
	else
	{
		return FALSE;
	}
	return TRUE;
	
}

void CCD_Test::SetManualPointTestInfo(pInterleaverProcessInfo pDataInfo, pTestStepShowInfo pData, BOOL bShowType)
{
	CString strMsg;
	ASSERT(pDataInfo);
	ASSERT(pData);
	//m_bInital = bShowType;
    m_pStepInfoPtr = pDataInfo;
	m_pStepShow = pData;
	//	if (!m_bInital) 
	//	{
	//		m_ctrlTestInfo.Set_BackColor(RGB(162,255,255)); //控件背景色  
	//		m_ctrlTestInfo.Set_TextColor(COLOR_GREEN); //字体颜色  
	//		m_ctrlTestInfo.SetFont(200, _T("宋体")); //设置显示字体和大小  
	//        strMsg.Format("当前测试:(%s)%s-%s",m_pStepInfoPtr->strNode,m_pStepInfoPtr->strProcess,m_pStepInfoPtr->strStepCaption);
	//		m_ctrlTestInfo.SetWindowText(strMsg); //设置显示内容  
	//		//解析测试步骤动态创建需要填写的项
	//		AnalysisProcessInfo(m_pStepInfoPtr);
	//	}
}

BOOL CCD_Test::GetCDSaveFileName()
{
	
    CString strTemp,strScanFileName,strTJname;
	CString strFileName,filepath;
	int nPos=-1;
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	UpdateData(TRUE);
	if (!GetCDScanSavePath(strTemp))
	{
		return FALSE;
	}

	
	filepath.Format("%s\\%s",strTemp,pMainWnd->m_strProductSN);
	g_basicobj.CreateFullPath(filepath);
	CString strtempfilename;
	strtempfilename.Format("%s-%s",pMainWnd->m_strProductSN,m_pStepInfoPtr->strTemplateFile.Left(m_pStepInfoPtr->strTemplateFile.GetLength()-4));
	
	if (m_pStepInfoPtr->strNode == "调节") 
	{
		int nsel=0;
		nsel=m_ctrTJname.GetCurSel();
		if (nsel<0)
		{
			MessageBox("请选中调节的工序名字，如UV前，UV后");
			return false;
		}
		m_ctrTJname.GetLBText(nsel,strTJname);
		if (m_nProductType ==2)
		{
			m_strScanRawFile.Format("%s\\%s\\%s=%s=R=%s-%s-%s.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_strDCM1,m_strDCM2,strTJname);	
		}
		else if (m_nProductType ==4)
		{
			
			m_strScanRawFile.Format("%s\\%s\\%s=调节%s=R=%s-%s-%s.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_strDCM1,m_strDCM2,strTJname);
			
		}			
	}
	else if (m_pStepInfoPtr->strNode == "初测")
	{
		m_strScanRawFile.Format("%s\\%s\\%s=%s=R.txt",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption);		
	}
	else if (m_pStepInfoPtr->strNode =="终测")
	{		
		
		if (m_nProductType ==2)
		{
			//m_strScanRawFile.Format("%s\\%s\\%s=%s=R.txt",strTemp,pMainWnd->m_strProductSN,pMainWnd->m_strProductSN,m_pStepInfoPtr->strStepCaption);
			m_strScanRawFile.Format("%s\\%s\\%s=%s=%s",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);	
			
		}
		else if (m_nProductType ==4)
		{
			
			m_strScanRawFile.Format("%s\\%s\\%s=%s=%s",strTemp,pMainWnd->m_strProductSN,strtempfilename,m_pStepInfoPtr->strStepCaption,m_dbSetTemp);
			
			
		}
	}
	
	strFileName = m_strScanRawFile;
	if (-1 == GetFileAttributes(filepath))
	{
		
		CreateDirectory(filepath, NULL);
	}
	//	nPos = strFileName.Replace(".txt",".xls");
	//	if (nPos ==0) 
	//	{
	//		AfxMessageBox("获得导表文件名错误");
	//		return FALSE;
	//	}
	
	return TRUE;
}

BOOL CCD_Test::CreatCfgFile()
{
	CString strTemp,strReportTemplate,strCurrentPath,strnewpath;
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	strTemp = pMainWnd->m_basicoper.ExtractFilePath();
 
	strCurrentPath.Format("%s\\config\\ReportConfig\\%s",g_chrcfgpath,m_pStepInfoPtr->strTemplateFile);
	strnewpath.Format("%s\\CD_Scan\\Temp_config.txt",strTemp);
	if(!pMainWnd->m_basicoper.IsTheFileExist(strCurrentPath))
	{
		MessageBox("导表的INI配置文件不存在!", "ERROR", MB_ICONERROR);
		return FALSE;	
	}
	CStdioFile stroldfile(strCurrentPath,CFile::typeText|CFile::modeRead);
	CStdioFile strnewfile(strnewpath,CFile::modeCreate|CFile::modeWrite|CFile::typeText);
	CString strread,strwrite,strtempstr;	
	stroldfile.ReadString(strread);
	strnewfile.WriteString(strread+"\n");
	strwrite.Format("2.CD扫描的原始文件,%s,\n",m_strScanRawFile);
    strnewfile.WriteString(strwrite);
	m_strtempletfile.Format("3.CD导表的模板和脚本,%s\\config\\ExcelTemplate\\%s,%s\\config\\ExcelTemplate,",g_chrcfgpath,m_pStepInfoPtr->strPN,g_chrcfgpath);
	
	strnewfile.WriteString(m_strtempletfile+"\n");	
	strTemp.Format("4.产品类型,%d,",m_nProductType);
	strnewfile.WriteString(strTemp+"\n");
	strnewfile.Close();
	stroldfile.ReadString(strread);
	char *chToken = strtok(strread.GetBuffer(1024), ",");
	
	chToken = strtok(NULL, ",");
	m_nstartCH=atoi(chToken);
	chToken = strtok(NULL, ",");
	m_nstopCH=atoi(chToken);
	chToken = strtok(NULL, ",");
	m_nstep=atoi(chToken);
    for (int iread=0;iread<4;iread++)
	{
		stroldfile.ReadString(strread);
		chToken = strtok(strread.GetBuffer(1024), ",");
		chToken = strtok(NULL, ",");
		m_npara[iread]=atoi(chToken);
		for (int i=0;i<m_npara[iread];i++)
		{
			chToken = strtok(NULL, ",");
			m_dblparabw[iread][i]=atof(chToken);
			chToken = strtok(NULL, ",");
			m_strparaaddre[iread][i]=chToken;
			
		}
    }
	
	stroldfile.Close();
	
	return TRUE;
}

BOOL CCD_Test::InitializeExcel()
{
	struct      tm*  pTime = NULL;
	CString     strTime,str1;
	//open the driver of excel
	LPDISPATCH lpDisp; //接口指针
	COleVariant covOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);
	COleVariant	covTrue((short)TRUE);
	COleVariant	covFalse((short)FALSE);
	//open the driver of excel
	if (!ExcelApp.CreateDispatch("Excel.Application",NULL)) 
	{ 
		return FALSE; 
	} 
	
	ExcelApp.SetVisible(FALSE); 
	
	// end add  the product type here
	wbsMyBooks.AttachDispatch(ExcelApp.GetWorkbooks(),true); 
	lpDisp = wbsMyBooks.Open(m_strCDReportFile,
		covOptional, covOptional, covOptional, covOptional,
		covOptional, covOptional, covOptional, covOptional,
		covOptional, covOptional, covOptional, covOptional,
		covOptional,covOptional
		);
	wbMyBook.AttachDispatch(lpDisp);
	wssMysheets.AttachDispatch(wbMyBook.GetWorksheets(),true);
	wsMysheet.AttachDispatch(wssMysheets.GetItem(_variant_t("50-100")),true);	
	rgMyRge.AttachDispatch(wsMysheet.GetCells(),true); 
	
	return TRUE;
}

void CCD_Test::ReleaseExcel()
{
	COleVariant	covTrue((short)TRUE);
	COleVariant	covFalse((short)FALSE);
	COleVariant covOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);
	if(wbMyBook != NULL)
	{
		// close the workbook here
		//book.Close(covTrue, COleVariant(""), covOptional);
		//wbMyBook.Save();
		wbMyBook.Close(covTrue, COleVariant(""), covOptional);
		//wbMyBook.Close(_variant_t((short)FALSE),_variant_t((short)FALSE),_variant_t((short)FALSE));
		wbMyBook.ReleaseDispatch(); 
		wbMyBook = NULL;
	}
	
	if(ExcelApp != NULL)
	{
		// close the Excel here
		//delete memory
		rgMyRge.ReleaseDispatch(); 
		wsMysheet.ReleaseDispatch(); 
		wssMysheets.ReleaseDispatch(); 
		wbsMyBooks.ReleaseDispatch(); 
		wbsMyBooks = NULL;
		ExcelApp.Quit();
		ExcelApp.ReleaseDispatch();
		ExcelApp = NULL;
	}
}

void CCD_Test::SplitPortName(LPCSTR lpPortNameArry, CString *pstrarry)
{
	char szBuf[MAX_PATH];
	char *token =NULL;
	char spec[] =",";
	CString strTemp;
	int nCount;
    ZeroMemory(szBuf,sizeof(char)*MAX_PATH);
	strcpy(szBuf,lpPortNameArry);
    nCount =0;
	token = strtok(szBuf,spec);
	ASSERT(token);
	strTemp = token;
	strTemp.MakeLower();
    pstrarry[nCount] = strTemp;
	
	nCount ++;
	while(TRUE)
	{
		token = strtok(NULL,spec);
		if (token ==NULL)
		{
			break;
		}
		strTemp = token;
		strTemp.MakeLower();
		pstrarry[nCount] = strTemp;
		nCount ++;
	}
	
}

void CCD_Test::OnPairSNinput() 
{
	// TODO: Add your control notification handler code here
  //	PairSN *pDlg= new PairSN;
	
	//	pDlg->Create(IDD_DLG_SN,this);
		
	//	pDlg->ShowWindow(SW_SHOW);
}
