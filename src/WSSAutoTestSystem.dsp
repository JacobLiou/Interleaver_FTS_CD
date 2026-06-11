# Microsoft Developer Studio Project File - Name="WSSAutoTestSystem" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=WSSAutoTestSystem - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "WSSAutoTestSystem.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "WSSAutoTestSystem.mak" CFG="WSSAutoTestSystem - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "WSSAutoTestSystem - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "WSSAutoTestSystem - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "WSSAutoTestSystem - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /FR /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x804 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x804 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 Gpib-32.obj /nologo /subsystem:windows /machine:I386 /out:"../bin/WSSAutoTestSystem_release.exe"

!ELSEIF  "$(CFG)" == "WSSAutoTestSystem - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /FR /YX"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x804 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x804 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 Gpib-32.obj /nologo /subsystem:windows /debug /machine:I386 /out:"../bin/WSSAutoTestSystem.exe" /pdbtype:sept

!ENDIF 

# Begin Target

# Name "WSSAutoTestSystem - Win32 Release"
# Name "WSSAutoTestSystem - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\AccessSQLCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\BasicClass.cpp
# End Source File
# Begin Source File

SOURCE=.\CD_Test.cpp
# End Source File
# Begin Source File

SOURCE=.\ColorListBox.cpp
# End Source File
# Begin Source File

SOURCE=.\ColorText_Static.cpp
# End Source File
# Begin Source File

SOURCE=.\DataHandleDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\DataManage.cpp
# End Source File
# Begin Source File

SOURCE=.\DefStatic.cpp
# End Source File
# Begin Source File

SOURCE=.\excel.cpp
# End Source File
# Begin Source File

SOURCE=.\font.cpp
# End Source File
# Begin Source File

SOURCE=.\GraphDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\InputSN.cpp
# End Source File
# Begin Source File

SOURCE=.\Login.cpp
# End Source File
# Begin Source File

SOURCE=.\LogInfoDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\MainFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\mylist.cpp
# End Source File
# Begin Source File

SOURCE=.\MyMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\MyPropertySheet.cpp
# End Source File
# Begin Source File

SOURCE=.\ntgraph.cpp
# End Source File
# Begin Source File

SOURCE=.\op8169.cpp
# End Source File
# Begin Source File

SOURCE=.\OpComm.cpp
# End Source File
# Begin Source File

SOURCE=.\OpCommModBus.cpp
# End Source File
# Begin Source File

SOURCE=.\picture.cpp
# End Source File
# Begin Source File

SOURCE=.\ProgStatusBar.cpp
# End Source File
# Begin Source File

SOURCE=.\QuickEdit.cpp
# End Source File
# Begin Source File

SOURCE=.\QuickList.cpp
# End Source File
# Begin Source File

SOURCE=.\specchoose.cpp
# End Source File
# Begin Source File

SOURCE=.\Specshoose.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# End Source File
# Begin Source File

SOURCE=.\SWSDriver.cpp
# End Source File
# Begin Source File

SOURCE=.\SWSOperDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\SWSScanDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\TestItemView.cpp
# End Source File
# Begin Source File

SOURCE=.\TestStepDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\TreeInfoView.cpp
# End Source File
# Begin Source File

SOURCE=.\WSSAutoTestSystem.cpp
# End Source File
# Begin Source File

SOURCE=.\WSSAutoTestSystem.rc
# End Source File
# Begin Source File

SOURCE=.\WSSAutoTestSystemDoc.cpp
# End Source File
# Begin Source File

SOURCE=.\WSSAutoTestSystemView.cpp
# End Source File
# Begin Source File

SOURCE=.\XMLControl.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\AccessSQLCtrl.h
# End Source File
# Begin Source File

SOURCE=.\BasicClass.h
# End Source File
# Begin Source File

SOURCE=.\CD_Test.h
# End Source File
# Begin Source File

SOURCE=.\ColorListBox.h
# End Source File
# Begin Source File

SOURCE=.\ColorText_Static.h
# End Source File
# Begin Source File

SOURCE=.\DataHandleDlg.h
# End Source File
# Begin Source File

SOURCE=.\DataManage.h
# End Source File
# Begin Source File

SOURCE=.\DefStatic.h
# End Source File
# Begin Source File

SOURCE=..\include\excel.h
# End Source File
# Begin Source File

SOURCE=.\font.h
# End Source File
# Begin Source File

SOURCE=.\GraphDlg.h
# End Source File
# Begin Source File

SOURCE=.\InputSN.h
# End Source File
# Begin Source File

SOURCE=.\Login.h
# End Source File
# Begin Source File

SOURCE=.\LogInfoDlg.h
# End Source File
# Begin Source File

SOURCE=.\MainFrm.h
# End Source File
# Begin Source File

SOURCE=.\mylist.h
# End Source File
# Begin Source File

SOURCE=.\MyMenu.h
# End Source File
# Begin Source File

SOURCE=.\MyPropertySheet.h
# End Source File
# Begin Source File

SOURCE=.\ntgraph.h
# End Source File
# Begin Source File

SOURCE=.\op8169.h
# End Source File
# Begin Source File

SOURCE=.\OpComm.h
# End Source File
# Begin Source File

SOURCE=.\OpCommModBus.h
# End Source File
# Begin Source File

SOURCE=.\picture.h
# End Source File
# Begin Source File

SOURCE=.\ProgStatusBar.h
# End Source File
# Begin Source File

SOURCE=.\QuickEdit.h
# End Source File
# Begin Source File

SOURCE=.\QuickList.h
# End Source File
# Begin Source File

SOURCE=.\specchoose.h
# End Source File
# Begin Source File

SOURCE=.\Specshoose.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=.\SWSDriver.h
# End Source File
# Begin Source File

SOURCE=.\SWSOperDlg.h
# End Source File
# Begin Source File

SOURCE=.\SWSScanDlg.h
# End Source File
# Begin Source File

SOURCE=.\TestItemView.h
# End Source File
# Begin Source File

SOURCE=.\TestStepDlg.h
# End Source File
# Begin Source File

SOURCE=.\TreeInfoView.h
# End Source File
# Begin Source File

SOURCE=..\include\userdefined.h
# End Source File
# Begin Source File

SOURCE=.\WSSAutoTestSystem.h
# End Source File
# Begin Source File

SOURCE=.\WSSAutoTestSystemDoc.h
# End Source File
# Begin Source File

SOURCE=.\WSSAutoTestSystemView.h
# End Source File
# Begin Source File

SOURCE=.\XMLControl.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=".\res\!RABBIT G.ICO"
# End Source File
# Begin Source File

SOURCE=.\res\bmp00001.bmp
# End Source File
# Begin Source File

SOURCE=".\res\GR 046.ico"
# End Source File
# Begin Source File

SOURCE=.\res\icon1.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon10.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon11.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon12.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon18.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon19.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon20.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon6.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon7.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon8.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon9.ico
# End Source File
# Begin Source File

SOURCE=.\res\MMFSparse.ico
# End Source File
# Begin Source File

SOURCE=.\res\s.ico
# End Source File
# Begin Source File

SOURCE=.\res\SchedLab.ico
# End Source File
# Begin Source File

SOURCE=.\res\settings.ico
# End Source File
# Begin Source File

SOURCE=".\res\shell32.dll#274.ico"
# End Source File
# Begin Source File

SOURCE=.\res\ss.ico
# End Source File
# Begin Source File

SOURCE=.\res\TcpScan.ico
# End Source File
# Begin Source File

SOURCE=.\res\Toolbar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\toolbar1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\WSSAutoTestSystem.ico
# End Source File
# Begin Source File

SOURCE=.\res\WSSAutoTestSystem.rc2
# End Source File
# Begin Source File

SOURCE=.\res\WSSAutoTestSystemDoc.ico
# End Source File
# Begin Source File

SOURCE=".\res\登录.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\工具面横条.bmp"
# End Source File
# Begin Source File

SOURCE=".\res\视频界面横条.bmp"
# End Source File
# End Group
# Begin Source File

SOURCE=.\ReadMe.txt
# End Source File
# End Target
# End Project
# Section WSSAutoTestSystem : {D261C586-6F99-11D5-9509-00B0D016AD46}
# 	2:21:DefaultSinkHeaderFile:op8169.h
# 	2:16:DefaultSinkClass:COp8169
# End Section
# Section WSSAutoTestSystem : {BEF6E003-A874-101A-8BBA-00AA00300CAB}
# 	2:5:Class:COleFont
# 	2:10:HeaderFile:font.h
# 	2:8:ImplFile:font.cpp
# End Section
# Section WSSAutoTestSystem : {AC90A107-78E8-4ED8-995A-3AE8BB3044A7}
# 	2:5:Class:CNTGraph
# 	2:10:HeaderFile:ntgraph.h
# 	2:8:ImplFile:ntgraph.cpp
# End Section
# Section WSSAutoTestSystem : {7BF80981-BF32-101A-8BBB-00AA00300CAB}
# 	2:5:Class:CPicture
# 	2:10:HeaderFile:picture.h
# 	2:8:ImplFile:picture.cpp
# End Section
# Section WSSAutoTestSystem : {C9FE01C2-2746-479B-96AB-E0BE9931B018}
# 	2:21:DefaultSinkHeaderFile:ntgraph.h
# 	2:16:DefaultSinkClass:CNTGraph
# End Section
# Section WSSAutoTestSystem : {D261C584-6F99-11D5-9509-00B0D016AD46}
# 	2:5:Class:COp8169
# 	2:10:HeaderFile:op8169.h
# 	2:8:ImplFile:op8169.cpp
# End Section
