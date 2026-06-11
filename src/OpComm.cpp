// Copyright @2005, Oplink Communication,inc
// OpComm.cpp: implementation of the COpComm class.
// Revision 1.0 05-17-2005
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "OpComm.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

COpComm::COpComm()
{
	m_hCommPort = INVALID_HANDLE_VALUE;
}

COpComm::~COpComm()
{
	ClosePort();
}

BOOL COpComm::OpenPort(LPTSTR strPortName, DWORD dwBaudRate, 
					   BYTE bByteSize, BYTE bParity, BYTE bStopBit)
{
	BOOL			bPortReady = FALSE;
	DCB				PortDCB;
	COMMTIMEOUTS	PortTimeOuts;

	//	If the port was previously open, close it first
	ClosePort();

	//	Open the port and do new settings
	m_hCommPort = CreateFile(strPortName, 
							 GENERIC_READ | GENERIC_WRITE, 
							 0, 
							 NULL,
							 OPEN_EXISTING, 
							 0, 
							 NULL);
	if(m_hCommPort == INVALID_HANDLE_VALUE)
		return bPortReady;

	bPortReady = GetCommState(m_hCommPort, &PortDCB);
	if(!bPortReady)
		return bPortReady;

	PortDCB.BaudRate = dwBaudRate;
	PortDCB.ByteSize = bByteSize;
	PortDCB.fParity  = FALSE;   //Disable parity checking 
	PortDCB.StopBits = bStopBit;
	PortDCB.fAbortOnError = TRUE;

	bPortReady = SetCommState(m_hCommPort, &PortDCB);
	if(!bPortReady)
		return bPortReady;

	bPortReady = GetCommTimeouts(m_hCommPort, &PortTimeOuts);
	if(!bPortReady)
		return bPortReady;

	PortTimeOuts.ReadIntervalTimeout = 50;
	PortTimeOuts.ReadTotalTimeoutConstant = 50;
	PortTimeOuts.ReadTotalTimeoutMultiplier = 10;
	PortTimeOuts.WriteTotalTimeoutConstant = 50;
	PortTimeOuts.WriteTotalTimeoutMultiplier = 10;

	bPortReady = SetCommTimeouts(m_hCommPort, &PortTimeOuts);
	if(!bPortReady)
		return bPortReady;

	bPortReady = SetupComm(m_hCommPort, 1024, 1024);
	if(!bPortReady)
		return bPortReady;

	bPortReady = PurgeComm(m_hCommPort, PURGE_TXCLEAR | PURGE_RXCLEAR);

	return bPortReady;
}

VOID COpComm::ClosePort()
{
	if(m_hCommPort != INVALID_HANDLE_VALUE)
	{
		CloseHandle(m_hCommPort);
		m_hCommPort = INVALID_HANDLE_VALUE;
	}
}

BOOL COpComm::WriteBuffer(unsigned char* pOutBuffer, DWORD dwBufferSize)
{
	DWORD dwBytesWritten;

	if(m_hCommPort == INVALID_HANDLE_VALUE)
		return FALSE;

	// Clear the TX and RX buffer Error information
	if (!PurgeComm(m_hCommPort, PURGE_TXCLEAR | PURGE_RXCLEAR))
	{
		return FALSE;
	}

	WriteFile(m_hCommPort, pOutBuffer, dwBufferSize, &dwBytesWritten, NULL);
	if(dwBytesWritten != dwBufferSize)
		return FALSE;

	return TRUE;
}

BOOL COpComm::ReadBuffer(unsigned char* pInBuffer, DWORD dwBufferSize)
{
	DWORD dwBytesRead;

	if(m_hCommPort == INVALID_HANDLE_VALUE)
		return FALSE;

	ReadFile(m_hCommPort, pInBuffer, dwBufferSize, &dwBytesRead, NULL);

	// if the received buffer is empty, return FALSE
	if(dwBytesRead == 0)
		return FALSE;

	// if received data length  is not equal with the want data length
//	if(dwBytesRead != dwBufferSize)
//		return FALSE;

	return TRUE;
}
