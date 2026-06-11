// Specshoose.cpp : implementation file
//

#include "stdafx.h"

#include "wssautotestsystem.h"
#include "Specshoose.h"
#include "MainFrm.h"
#include <map>
#include <iostream>
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
using namespace std;
/////////////////////////////////////////////////////////////////////////////
// Specshoose property page

IMPLEMENT_DYNCREATE(Specshoose, CPropertyPage)

Specshoose::Specshoose() : CPropertyPage(Specshoose::IDD)
{
	//{{AFX_DATA_INIT(Specshoose)
	// NOTE: the ClassWizard will add member initialization here
	
	
	
	for (int n=0;n<5;n++)
	{
		m_strspecname[n]=_T("");
		m_strspecnumb[n]=_T("");
	}
	for (int m=0;m<20;m++)
	{
        m_strcoersn[m]=_T("");
	}
	//}}AFX_DATA_INIT
	//AddPN();
}

Specshoose::~Specshoose()
{
}

void Specshoose::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Specshoose)
	DDX_Control(pDX, IDC_LIST1, m_ctrlShowMSG);
	
	DDX_Control(pDX, IDC_COMBO1, m_ctrlSelPN[0]);
	DDX_Control(pDX, IDC_COMBO2, m_ctrlSelPN[1]);
	DDX_Control(pDX, IDC_COMBO3, m_ctrlSelPN[2]);
	DDX_Control(pDX, IDC_COMBO4, m_ctrlSelPN[3]);
	DDX_Control(pDX, IDC_COMBO5, m_ctrlSelPN[4]);
	
	DDX_Text(pDX, IDC_EDIT22, m_strspecnumb[0]);
	
	
	DDX_Text(pDX, IDC_EDIT28, m_strspecnumb[1]);
	

	DDX_Text(pDX, IDC_EDIT30, m_strspecnumb[2]);
	

	DDX_Text(pDX, IDC_EDIT32, m_strspecnumb[3]);
	
	
	DDX_Text(pDX, IDC_EDIT34, m_strspecnumb[4]);
	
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
	
	DDX_Text(pDX, IDC_EDIT13, m_strcoersn[10]);
	DDX_Text(pDX, IDC_EDIT14, m_strcoersn[11]);
	DDX_Text(pDX, IDC_EDIT15, m_strcoersn[12]);
	DDX_Text(pDX, IDC_EDIT16, m_strcoersn[13]);
	DDX_Text(pDX, IDC_EDIT17, m_strcoersn[14]);
	DDX_Text(pDX, IDC_EDIT18, m_strcoersn[15]);
	DDX_Text(pDX, IDC_EDIT19, m_strcoersn[16]);
	DDX_Text(pDX, IDC_EDIT20, m_strcoersn[17]);
	DDX_Text(pDX, IDC_EDIT25, m_strcoersn[18]);
	DDX_Text(pDX, IDC_EDIT26, m_strcoersn[19]);

	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Specshoose, CPropertyPage)
//{{AFX_MSG_MAP(Specshoose)
	ON_BN_CLICKED(IDC_BUTTON_PN, OnButtonPN)
//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Specshoose message handlers
void Specshoose::AddPN() 
{
	CString strPN[100];
	CString strfolder;
	DWORD dwfielsum=0;
	ZeroMemory(g_chrcfgpath, sizeof(g_chrcfgpath));
	GetCurrentDirectory(MAX_PATH, g_chrcfgpath);
	strfolder.Format("%s\\config\\spec",g_chrcfgpath);
	RecursiveFindFile(strfolder, strPN,&dwfielsum,".ini");
	for (int n=0;n<5;n++)
	{
		m_ctrlSelPN[n].ResetContent();
		m_ctrlSelPN[n].InsertString(0,"");
		
		for (int m=0;m<dwfielsum;m++)
		{
			m_ctrlSelPN[n].InsertString(m+1,strPN[m]);			
		}
		m_ctrlSelPN[n].SetCurSel(0);
	}
	
}
void Specshoose::RecursiveFindFile(CString strfolder, CString *strfilename,DWORD *dwfielsum,CString strfiletype)
{
	CFileFind ff; 
	DWORD index=0;
	BOOL bFind = ff.FindFile(strfolder + "\\*.*"); 
	CString strtempfile;
	while(bFind)   
	{       
		bFind = ff.FindNextFile(); 
		if (ff.IsDots() || ff.IsSystem() || ff.IsHidden())
			continue;   
		
		if (!ff.IsDirectory())    
		{          
			strtempfile=ff.GetFileName(); 
			unsigned int loc = strtempfile.Find( strfiletype, 0 );	
			
			if( loc != -1 ) 
			{		
				if (-1!=strtempfile.Find(".ini")) 
				{
					strfilename[index] = strtempfile.Left(strtempfile.GetLength()-4); 
					
					index++;
				}
			}			
		}
		else
		{
			strtempfile=ff.GetFileName(); 
			strfilename[index] = strtempfile; 
		
			index++;		
		}
		
		
	} 
	
	*dwfielsum=index;
	
}
void Specshoose::OnButtonPN() 
{
	// TODO: Add extra validation here
	AddPN();
	MessageBox("获取成功，请选择！");
}
void Specshoose::OnOK() 
{
	// TODO: Add extra validation here

	CString strURL,strMsg,strXMLFile,strspecinifile,strTitle;
	int i=0;
	UpdateData();
	for (int n=0;n<5;n++)
	{
		i=m_ctrlSelPN[n].GetCurSel();
		m_ctrlSelPN[n].GetLBText(i,strTitle);
		m_strspecname[n]=strTitle;
	}
	CString  strTemp;
	strTemp.Format("%s\\config\\data",g_chrcfgpath);
	g_basicobj.CreateFullPath(strTemp);
	
	CMainFrame* pMainWnd = (CMainFrame*)AfxGetApp()->GetMainWnd();
	for (int nsn=0;nsn<20;nsn++)
	{
		if (!m_strcoersn[nsn].IsEmpty()) 
		{
			strXMLFile.Format("%s\\config\\data\\%s.xml",g_chrcfgpath,m_strcoersn[nsn]);
			strURL.Format("http://172.18.1.101/AMTS/atd_GenerateMessage.aspx?type=1&serialno=%s&TEST=1&showdata=1",m_strcoersn[nsn]);
			if (!pMainWnd->m_ctrxml.GetHtmlSource(strURL,strXMLFile))
			{
				MessageBox("从无纸化上下载数据错误");
				return;
			}
			
			if (!pMainWnd->m_ctrxml.GetParamInfoFromeSPEC(strXMLFile,&m_stTestInfoSPEC[nsn]))
			{
				MessageBox("从模板中解析数据错误");
				return;
			}
			
			m_strspecnameini[nsn].Format("%s-%s.ini",m_stTestInfoSPEC[nsn].strSpecNo,m_stTestInfoSPEC[nsn].strPN);
			if (!Getinifiledata(m_strspecnameini[nsn])) 
			{
				
				return;
			}
			m_stTestInfoSPEC[nsn].dblFSR=m_dblFSR;
			m_stTestInfoSPEC[nsn].dblShift=m_dblShift;
			
			
		}
	}
	map<double,int>ml;
	map<double,int>::iterator ml_Iter;
	pair<map<double,int>::iterator,bool> Insert_Pair;
	int nchecksum=0;
	for (int npn=0;npn<5;npn++) 
	{
		ZeroMemory(m_dblmarkeISO,sizeof(m_dblmarkeISO));
		ml.clear();
		nchecksum=0;
		if (!m_strspecname[npn].IsEmpty())
		{
            strMsg.Format("%s可使用的SN如下:",m_strspecname[npn]);
			loginfospec(strMsg);
			
			strspecinifile.Format("%s.ini",m_strspecname[npn]);
			if (!Getinifiledata(strspecinifile)) 
			{				
				return;
			}
			double dbltemp=0;
			for (int n=0;n<20;n++) 
			{
				if (m_strcoersn[n].IsEmpty()) 
				{
					continue;
				}
				dbltemp=n/1000;
				if (CheckPara(n)) 
				{
					nchecksum++;
					Insert_Pair=ml.insert(pair<double,int>(m_dblmarkeISO[n],n));
					if (Insert_Pair.second==true)
					{
					}
					else
					{
						Insert_Pair=ml.insert(pair<double,int>(m_dblmarkeISO[n]+dbltemp,n));
					}
				}
			}
			//对比完成，分析对比结果
			int nchoose=0;
			ml_Iter=ml.end();
			if (nchecksum==0) 
			{
			}
			else
			{
				
				ml_Iter--;
				for (;ml_Iter!=ml.begin();ml_Iter--)
				{
					strMsg.Format("SN:%s",m_strcoersn[ml_Iter->second]);
					loginfospec(strMsg);
					m_stTestInfoSPEC[ml_Iter->second].dblFSR=0;
					m_strcoersn[ml_Iter->second]="";
					nchoose++;
					if (nchoose==atoi(m_strspecnumb[npn]))
					{
						break;
					}
				}
				if (nchoose<atoi(m_strspecnumb[npn]))
				{
					ml_Iter=ml.begin();
					strMsg.Format("SN:%s",m_strcoersn[ml_Iter->second]);
					loginfospec(strMsg);
					m_stTestInfoSPEC[ml_Iter->second].dblFSR=0;
					m_strcoersn[ml_Iter->second].Empty();
				}
			}
		}
	}
	UpdateData(false);	
	
}
bool Specshoose::CheckPara(int nsn)
{
	if (fabs(m_stTestInfoSPEC[nsn].dblFSR-m_dblFSR)>0.01) 
	{
		return false;
	}
    if (fabs(m_stTestInfoSPEC[nsn].dblShift-m_dblShift)>0.01) 
	{
		return false;
	}
	
	for (int n=0;n<m_stTestInfoSPEC[nsn].nParamCount;n++)
	{
		for (int m=0;m<2;m++)
		{
			
			if (n<6) 
			{
				if (n==1)
				{
					if (m_stTestInfoSPEC[nsn].dblpara[m][n]<m_dblspecinipara[n]) 
					{
						return false;
					}
				}
				else if (n==4) 
				{
					if (fabs(m_stTestInfoSPEC[nsn].dblpara[m][n])>m_dblspecinipara[n]) 
					{
						return false;
					}
				}
				else
				{
					if (m_stTestInfoSPEC[nsn].dblpara[m][n]>m_dblspecinipara[n]) 
					{
						return false;
					}
				}
				
			}
			else if (n<15)
			{
				if (m_stTestInfoSPEC[nsn].dblpara[m][n]<m_dblspecinipara[n]) 
				{
					return false;
				}
			}
			else if (n<19) 
			{
				if (m_stTestInfoSPEC[nsn].dblpara[m][n]>m_dblspecinipara[n]) 
				{
					return false;
				}
			}
			else if (n<22)
			{
				if (m_stTestInfoSPEC[nsn].dblpara[m][n]<m_dblspecinipara[n]) 
				{
					return false;
				}
			}
			else
			{
				if (m_stTestInfoSPEC[nsn].dblpara[m][n]>m_dblspecinipara[n]) 
				{
					return false;
				}
			}	
		}
	}
	if (m_stTestInfoSPEC[nsn].dblpara[0][m_nISOIndex+5]>m_stTestInfoSPEC[nsn].dblpara[1][m_nISOIndex+5]) 
	{
		m_dblmarkeISO[nsn]=m_stTestInfoSPEC[nsn].dblpara[1][m_nISOIndex+5];
	}
	else
	{
		m_dblmarkeISO[nsn]=m_stTestInfoSPEC[nsn].dblpara[0][m_nISOIndex+5];
	}
    
	return TRUE;
}


bool Specshoose::Getinifiledata(CString strfilename)
{
	
	ZeroMemory(m_dblspecinipara,sizeof(m_dblspecinipara));
	m_dblFSR=0;
	m_dblShift=0;
	CString strTemp,strkey,strvalue;
	CString strdatapath;
	int error = -1;
	int nPara=0;
	strdatapath.Format("%s\\config\\spec\\%s",g_chrcfgpath,strfilename);
	error = GetPrivateProfileString("spec", "Input_FSR", "ERROR", strvalue.GetBuffer(MAX_PATH), MAX_PATH, strdatapath);
	if (error < 1)
	{
		MessageBox("读取Input_FSR文件出错!", "ERROR", MB_ICONERROR);
		return false ;
	}
	m_dblFSR=atof(strvalue);
	error = GetPrivateProfileString("spec", "Input_Shift", "ERROR", strvalue.GetBuffer(MAX_PATH), MAX_PATH, strdatapath);
	if (error < 1)
	{
		MessageBox("读取Input_Shift出错!", "ERROR", MB_ICONERROR);
		return false;
	}
	m_dblShift=atof(strvalue);
	error = GetPrivateProfileString("spec", "ISO_Index", "ERROR", strvalue.GetBuffer(MAX_PATH), MAX_PATH, strdatapath);
	if (error < 1)
	{
		MessageBox("读取ini文件Adj_ISO出错!", "ERROR", MB_ICONERROR);
		return false;
	}
	m_nISOIndex=atoi(strvalue);
	
	CString strtmepkey[6]={"MaxIL","MinIL","Ripple","PDL","Shift","Uniformity"};
	for (;nPara<6;nPara++)
	{
		error = GetPrivateProfileString("spec", strtmepkey[nPara], "ERROR", strvalue.GetBuffer(MAX_PATH), MAX_PATH, strdatapath);
		if (error < 1)
		{
			MessageBox("读取ini文件出错!", "ERROR", MB_ICONERROR);
			return false;
		}
		m_dblspecinipara[nPara]=atof(strvalue);
	}
	
	for (int n=0;n<6;n++,nPara++)
	{
		strkey.Format("Adj_ISO_%d",n+1);
		error = GetPrivateProfileString("spec", strkey, "ERROR", strvalue.GetBuffer(MAX_PATH), MAX_PATH, strdatapath);
		if (error < 1)
		{
			MessageBox("读取ini文件ISO-index出错!", "ERROR", MB_ICONERROR);
			return false;
		}
		m_dblspecinipara[nPara]=atof(strvalue);
	}
	int n = 0;
	for ( n=0;n<7;n++,nPara++)
	{
		strkey.Format("Half_clean_pass_bandwidth_%d",n+1);
		error = GetPrivateProfileString("spec", strkey, "ERROR", strvalue.GetBuffer(MAX_PATH), MAX_PATH, strdatapath);
		if (error < 1)
		{
			MessageBox("读取ini文件Half_clean_pass_bandwidth出错!", "ERROR", MB_ICONERROR);
			return false;
		}
		m_dblspecinipara[nPara]=atof(strvalue);
	}
    for ( n=0;n<7;n++,nPara++)
	{
		strkey.Format("Pass_bandwidth_%d",n+1);
		error = GetPrivateProfileString("spec", strkey, "ERROR", strvalue.GetBuffer(MAX_PATH), MAX_PATH, strdatapath);
		if (error < 1)
		{
			MessageBox("读取ini文件Pass_bandwidth出错!", "ERROR", MB_ICONERROR);
			return false;
		}
		m_dblspecinipara[nPara]=atof(strvalue);
	}
	return TRUE;
}
void Specshoose::loginfospec(CString strmsg)
{
    int     dx=0;
	CDC*    pDC;
	DWORD	dwLineIndex;
	FILE*	pLogFile = NULL;
	CString strList;
	CSize   sz;
	
	
	
	
	pDC			= m_ctrlShowMSG.GetDC();
	dwLineIndex = m_ctrlShowMSG.GetCount();
	
	if (dwLineIndex > 15)
	{
		m_ctrlShowMSG.SetTopIndex(dwLineIndex - 15);
	}
	//	m_ctrlShowMSG.AddString(strmsg);
	m_ctrlShowMSG.InsertString(dwLineIndex,strmsg);
	if (dwLineIndex>256)
	{
		m_ctrlShowMSG.ResetContent();
		
	}
	
	m_ctrlShowMSG.ReleaseDC(pDC);
	
	
}

