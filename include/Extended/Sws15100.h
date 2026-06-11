/*
**********************************************************************
*
*                    SWS1500 Swept Wavelength System
*                 Copyright (c) 1998-2001, JDS Uniphase Corp.
*                       All Rights Reserved.
*                          
*
*
***********************************************************************
*/

/*
**********************************************************************
*
*  MODULE:   SWS15100.h
*
*  PURPOSE:
*    Contains declarations for globally scoped names in the DLL.
*
***********************************************************************
*/
#ifndef SWS15100DLL_H
#define SWS15100DLL_H

#include	"swsconst.h"

#if defined(__cplusplus)
extern "C"
{
#endif

#ifndef DLLENTRY
#	define DLLENTRY __declspec(dllexport)
#endif

#ifndef DLLIMPORT
#	define DLLIMPORT __declspec(dllimport)
#endif

#ifndef RTLENTRY
#	define RTLENTRY  __stdcall
#endif

#ifndef TRUE
	#define TRUE	1
#endif
#ifndef FALSE
	#define FALSE	0
#endif



//enumerated type for cache files. This values are used 
//in WriteCacheData() and ReadCacheData()to map to the 
//right cache files and also to files header signatures strings 

//-------------------------------------------------------------------------
// export functions declarations
//-------------------------------------------------------------------------
DLLENTRY int RTLENTRY initSWS(unsigned short baseAddress, unsigned short nominalSize, char *cachePath);
DLLENTRY int RTLENTRY terminateSWS();
DLLENTRY int RTLENTRY getChannelList( unsigned short *actChanList);
DLLENTRY int RTLENTRY getOWBInfo( unsigned short chID, short *bPresent,char *acID,char *acSN,char *acREV,char *acDESC);
DLLENTRY int RTLENTRY triggerTrace();
DLLENTRY int RTLENTRY getTraceStatus();
DLLENTRY int RTLENTRY isTraceDone();
DLLENTRY int RTLENTRY getTraces( unsigned short *channelList, unsigned short numChannels);
DLLENTRY int RTLENTRY getTracePolarization( short * polar );
DLLENTRY int RTLENTRY getChannelPolarization( unsigned short chID, short * polar );
DLLENTRY int RTLENTRY getDataSize();
DLLENTRY int RTLENTRY getReference( unsigned short chID, short *ePolar);
DLLENTRY int RTLENTRY getDarkVoltage( unsigned short chID );
DLLENTRY int RTLENTRY getILTrace( unsigned short chID,double *pLamData, double *pPowData,unsigned short dataSize, short *ePolar);
DLLENTRY int RTLENTRY blinkLED( unsigned short chID, short OnOff);
DLLENTRY int RTLENTRY writeLED( unsigned short chID, char *atext);
DLLENTRY int RTLENTRY setPolarizationControl(short polarflag);
DLLENTRY int RTLENTRY getPolarizationControl();
DLLENTRY int RTLENTRY isZeroLossDone(unsigned short chID, short polar, char * timeStamp);
DLLENTRY int RTLENTRY isDarkVoltageDone(unsigned short chID,char * timeStamp);
DLLENTRY int RTLENTRY getPDLReferences(unsigned short chID);
DLLENTRY int RTLENTRY acquirePDL( unsigned short *chList, unsigned short uhNumChannels, short hStartPDL );
DLLENTRY int RTLENTRY processPDL( unsigned short * chList, unsigned short uhNumChannels );
DLLENTRY int RTLENTRY getPDLTrace(unsigned short chID,double *theLam, double *dpMin, double *dpMax, double *dpAve, double *dpPdl,unsigned short *uhDataSize);
DLLENTRY int RTLENTRY GetAverageZeroLossPower( unsigned short chID, short polar, double *dAvePower);
DLLENTRY int RTLENTRY GetAverageDarkVoltagePower( unsigned short chID, double *pdAvePower);
DLLENTRY int RTLENTRY getPeakPower( double *pLamData, double *pPowData, unsigned short dataSize, unsigned short refpeak,unsigned short *peakIndex, double *pPowPeak,double *pLamPeak);
DLLENTRY int RTLENTRY getLocalPeakPower( double *pLamData, double *pPowData, unsigned short dataSize,double dStartWave, double dStopWave,unsigned short refPeak,unsigned short *peakIndex, double *pPowPeak,double *pLamPeak);
DLLENTRY int RTLENTRY getBandwidth( double *pLamData,double *pPowData,unsigned short dataSize,unsigned short refpeak,double interLevel, unsigned short baseRef, double *pBandwidth);
DLLENTRY int RTLENTRY getLocalBandwidth( double *pLamData,double *pPowData,unsigned short dataSize,double dStartWave, double dStopWave,unsigned short refpeak,double interLevel, unsigned short baseRef, double *pBandwidth);
DLLENTRY int RTLENTRY getCenterWave( double *pLamData,double *pPowData,unsigned short dataSize,unsigned short refpeak, double interLevel,unsigned short baseRef, double *pCenLam,double *pCenPow);
DLLENTRY int RTLENTRY getLocalCenterWave( double *pdLamData,double *pdPowData,unsigned short uhDataSize,double dStartWave, double dStopWave,unsigned short uhRefPeak, double dInterLevel, unsigned short uhBaseRef,double *pdCenLam,double *pdCenPow);
DLLENTRY void RTLENTRY setUnits( unsigned short uhXunits, unsigned short uhYunits);
DLLENTRY void RTLENTRY getUnits( unsigned short *puhXunits, unsigned short *puhYunits);
DLLENTRY int RTLENTRY setBand( unsigned short uhBand);
DLLENTRY int RTLENTRY getPassBand( double *pdLamData,double *pdPowData,unsigned short uhDataSize,unsigned short uhRefPeak,unsigned short uhBaseRef,double dInterLevel, double dRefWave, double *pdPassBand);
DLLENTRY int RTLENTRY getLocalPassBand( double *pdLamData,double *pdPowData,unsigned short uhDataSize,double dStartWave,double dStopWave,unsigned short uhRefPeak,unsigned short uhBaseRef,double dInterLevel, double dRefWave, double *pdPassBand);
DLLENTRY int RTLENTRY getFlatness(double *pdLamData, double *pdPowData, unsigned short uhDataSize, double dStartWave, double dStopWave, double *pdPowFlatness);
DLLENTRY int RTLENTRY getITUSize(double dITUSpaceInGHz, double dStartWave, double dStopWave, unsigned short uhITUunits);
DLLENTRY int RTLENTRY getITU(double dITUSpaceInGHz, double dStartWave, double dStopWave,unsigned short uhITUunits, double *pdITUGrid);
DLLENTRY int RTLENTRY getCrossTalk(double *adLamData,double *adPowData,unsigned short uhDataSize, double dRefWave, unsigned short uhListSize, double *pdLamOutWaveList, double dBandWidth, double *pdInPowPeak,double *pdLeftOutPower, double *pdRightOutPower, double *pdTotalOutPower);
DLLENTRY int RTLENTRY getLocalCrossTalk(double *adLamData,double *adPowData,unsigned short uhDataSize, double dStartWave, double dStopWave, double dRefWave, unsigned short uhListSize, double *pdLamOutWaveList, double dBandWidth, double *pdInPowPeak,double *pdLeftOutPower, double *pdRightOutPower, double *pdTotalOutPower);
DLLENTRY int RTLENTRY setConfiguration( const SWS_CONFIG * ptdsSwsConfig  );
DLLENTRY int RTLENTRY getConfiguration( SWS_CONFIG * ptdsSwsConfig  );
DLLENTRY int RTLENTRY getReferenceEx( unsigned short uhChannel );
DLLENTRY int RTLENTRY doILTraces( unsigned short *puhChannelList, unsigned short uhNumChannels );
DLLENTRY long RTLENTRY getILDataSize( unsigned short uhChannel, unsigned short uhBand, unsigned short uhPolar );
DLLENTRY long RTLENTRY getILTraceEx( unsigned short uhChannel, unsigned short uhBand, unsigned short uhPolar,  long lDataSize, double *pdLamData, double *pdPowData);
DLLENTRY int RTLENTRY processPDLEx( unsigned short *puhChannelList, unsigned short uhNumChannels );
DLLENTRY long RTLENTRY getPDLDataSize( unsigned short uhChannel, unsigned short uhBand );
DLLENTRY long RTLENTRY getPDLTraceEx( unsigned short uhChannel, unsigned short uhBand, long lDataSize, double *pdLamData, double *pdMin, double *pdMax, double *pdAve, double *pdPdl );
DLLENTRY long RTLENTRY getMuellerDataSize( unsigned short uhChannel, unsigned short uhBand );
DLLENTRY long RTLENTRY getMuellerTrace(unsigned short uhChannel, unsigned short uhBand, long lDataSize, double * pdLambda, double *pdM00, double *pdM01, double *pdM02, double *pdM03 );
DLLENTRY int RTLENTRY getPeakPowerEx( double *pLamData, double *pPowData, long lDataSize, unsigned short refPeak, long* plPeakIndex, double* pdPowPeak,double* pdLamPeak);
DLLENTRY int RTLENTRY getLocalPeakPowerEx( double *pLamData, double *pPowData, long lDataSize,double dStartWave, double dStopWave,unsigned short refPeak, long* plPeakIndex, double* pdPowPeak, double* pdLamPeak);
DLLENTRY int RTLENTRY getBandwidthEx( double *pLamData,double *pPowData, long lDataSize, unsigned short refPeak, double interLevel, unsigned short baseRef, double *pdBandwidth);
DLLENTRY int RTLENTRY getLocalBandwidthEx( double *pdLamData, double *pdPowData, long lDataSize, double dStartWave, double dStopWave, unsigned short uhRefPeak, double dInterLevel, unsigned short uhBaseRef, double *pdBandwidth);
DLLENTRY int RTLENTRY getCenterWaveEx( double *pdLamData, double *pdPowData, long lDataSize, unsigned short uhRefPeak, double dInterLevel, unsigned short uhBaseRef,double *pdCenLam,double *pdCenPow);
DLLENTRY int RTLENTRY getLocalCenterWaveEx( double *pdLamData, double *pdPowData, long lDataSize, double dStartWave, double dStopWave, unsigned short uhRefPeak, double dInterLevel, unsigned short uhBaseRef, double *pdCenLam, double *pdCenPow);
DLLENTRY int RTLENTRY getPassBandEx( double *pdLamData, double *pdPowData, long lDataSize, unsigned short uhRefPeak, unsigned short uhBaseRef, double dInterLevel, double dRefWave, double *pdPassBand);
DLLENTRY int RTLENTRY getLocalPassBandEx( double *adLamData, double *adPowData, long lDataSize, double dStartWave, double dStopWave, unsigned short uhRefPeak, unsigned short uhBaseRef, double dInterLevel, double dRefWave, double *pdPassBand);
DLLENTRY int RTLENTRY getFlatnessEx(double *pdLamData, double *pdPowData, long lDataSize, double dStartWave, double dStopWave, double *pdPowFlatness);
DLLENTRY int RTLENTRY getCrossTalkEx(double *adLamData,double *adPowData, long lDataSize, double dRefWave, long lListSize, double *pdLamOutWaveList, double dBandWidth, double *pdInPowPeak,double *pdLeftOutPower, double *pdRightOutPower, double *pdTotalOutPower);
DLLENTRY int RTLENTRY getLocalCrossTalkEx(double *adLamData,double *adPowData, long lDataSize, double dStartWave, double dStopWave, double dRefWave, long lListSize, double *pdLamOutWaveList, double dBandWidth, double *pdInPowPeak,double *pdLeftOutPower, double *pdRightOutPower, double *pdTotalOutPower);

#if defined(__cplusplus)
}
#endif

#endif //SWS15100DLL_H