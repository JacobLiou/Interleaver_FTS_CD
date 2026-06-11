#include <windows.h>
#include <stdio.h>
#include <conio.h>
#include <time.h>
#include <stdlib.h>
#include <malloc.h>
#include ".\include\sws15100.h"
#include ".\include\swsConst.h"


#define ILMODE	1
#define PDLMODE	2

#define	MAX_POLARIZATIONS	5
#define BAND_ID_TO_CHAR_INI(b)	b==BAND_S?"S":b==BAND_C?"\0":b==BAND_L?"L":b==BAND_S_EXT?"Sx":b==BAND_CL_ONE?"CL":"\0"
#define BAND_MAXPOINTS_DEF(b)	b==BAND_S?26000:b==BAND_C?17500:b==BAND_L?28700:b==BAND_S_EXT?41000:b==BAND_CL_ONE?36000:17500

int		iStatus = 1,iMode=0;
char	a2cStatus[8][30] = 
{"Idle\0", "Busy\0","Overflow\0","Overflow & Busy\0",
"A/D Busy\0", "A/D & Data Busy\0","A/D & Overflow\0","All\0"};


unsigned short		auhActiveBand[MAX_BANDS];
unsigned short		auhPolarList[MAX_POLARIZATIONS];


void triggerOneTrace();
void saveBandSelection( int iBand );
void saveTpsSelection( int iTps );


void main()
{
	double			*dpPowData = NULL,
					*dpLamData = NULL,
					dPowPeak,
					dLamPeak,
					dBandwidth,
					dCenLam,
					dCenPow,
					*dpLam=NULL,
					*dpMin=NULL,
					*dpMax=NULL,
					*dpAve=NULL,
					*dpPdl=NULL,
					*dpLamMlr=NULL,
					*dpM00=NULL,
					*dpM01=NULL,
					*dpM02=NULL,
					*dpM03=NULL;					
	unsigned short 	auhChannels[MAX_CHANNELS],
					uhPeakIndex,
					uhNominalSize,
					uhBaseAddress;
	unsigned short	uhNumChannels = 0;
	long			lDataSize,
					lReturn;
	int				iErr,
					i,
					iKey,
					iBand,
					iTps;
	unsigned short	uhBand,
					uhPolar;
	char			acIniKey[80],
					acCachePath[MAX_PATH];
	SWS_CONFIG		tdsSwsConfig;



	//select a single band for init SWS
	do
	{
		puts("\n\nPlease select a single band to init SWS? (0 to 4)");
		puts("\t0\tBand S\n\t1\tBand C\n\t2\tBand L\n\t3\tBand S extended\n\t4\tBand CL one\n");
		puts("Please choose one of the above selection or hit Escape to close the program!\n");	
		iKey = getch();
		iBand = iKey - '0';
		if ( iKey == 27 ) 
			return;
	}while (iBand < BAND_S || iBand >= MAX_BANDS );

	
	//read INI file to init SWS
	uhBaseAddress = (unsigned short)GetPrivateProfileInt("Digital IO card", "BaseIO_Address", 0x240, "SWS15100.INI");
	GetCurrentDirectory( MAX_PATH, acCachePath );	
	sprintf(acIniKey, "MaxPoints%s", BAND_ID_TO_CHAR_INI(iBand));
	uhNominalSize =  (unsigned short)GetPrivateProfileInt("Data", acIniKey, BAND_MAXPOINTS_DEF(iBand), "SWS15100.INI");

	//init SWS system
	iErr = initSWS( uhBaseAddress, uhNominalSize, acCachePath );
	if ( iErr < 0 )
	{
		printf("\7\ninitSWS()\tError #%d",iErr);
		puts("\n\nHit Any Key To Close The Console...");
		getch();
		return;
	}


	do	
	{	//if required select a new band(s) to work with
		puts("\n\nDo you want a new band selection or not? (Y/N)\n");	
		if (toupper((char)getch()) == 'N' )
		{
			break;
		}		
		puts("\n\nPlease select a single band to continue? (0 to 4)");
		puts("\t0\tBand S\n\t1\tBand C\n\t2\tBand L\n\t3\tBand S extended\n\t4\tBand CL one\n");
		puts("\n\nOr select two bands? (5 to 9)");
		puts("\t5\tBand C+L\n\t6\tBand C+S\n\t7\tBand C+SX\n\t8\tBand CL+S\n\t9\tBand CL+SX\n");
		puts("Please choose one of the above selection or hit Escape to close the program!\n");	
		iKey = getch();
		iBand = iKey - '0';
		if ( iKey == 27 ) 
			return;
	}while (iBand < BAND_S || iBand >= BAND_END_MARKER );

	//set band selection
	saveBandSelection(iBand);

	//select the Tps mode
	do
	{
		puts("\n\nPlease select the TPS mode. For PDL mode you hav eto choose TPS1 mode? (0-5)");
		puts("\t0\tTPS0\n\t1\tTPS1\n\t2\tTPS2\n\t3\tTPS3\n\t4\tTPS4\n\t5\tTPS5\n");
		puts("Please choose one of the above selection or hit Escape to close the program!\n");	
		iKey = getch();
		iTps = iKey - '0';
		if ( iKey == 27 ) 
			return;
	}while ( iTps < TPS0 || iTps > TPS5 );
	//set Tps mode selected
	saveTpsSelection( iTps );
	
	//set band and TPS configuration settings
	tdsSwsConfig.iTPS = iTps;
	tdsSwsConfig.iBandSelection = iBand;
	setConfiguration( &tdsSwsConfig ); 

	//get the active channel list
	uhNumChannels = getChannelList(auhChannels);
	//The user has to choose his units
	setUnits( UNITS_NM, UNITS_DB); //Other units are UNITS_GHZ and UNITS_PERCENT
	//set the polarization control ON to detect all polarizations sent by the transmitter
	setPolarizationControl(1);
	
	//To do dark voltage measurements
	puts("\n\nDo you want to do a dark voltage measurement? (Y/N)\n");
	if (toupper(getch()) == 'Y')
	{
		for ( i = 0 ; i < uhNumChannels; i++ )
		{
			printf("\n\nDo you want to continue with dark voltage? (Y/N)\n" );
			if (toupper((char)getch()) == 'N' )
			{
				break;
			}			
			printf("\n\nDo you want to do a dark voltage measurement on channel %d? "
				"\n(Y/N)  or (C) to cancel dark voltage measurement!\n", auhChannels[i]);
			iKey = toupper(getch());
			if (iKey == 'C' )
				break;
			else if (iKey != 'Y' ) 
				continue;
			printf("\n\nCAP channel number %d and hit any key to acquire a trace!",auhChannels[i]);
			getch();				
			triggerOneTrace();	//trigger a new trace
			iErr = getDarkVoltage(auhChannels[i]);
			if (iErr < 0)
			{
				printf("\7\ngetDarkVoltage()\tError #%d on channel %d\n",iErr,auhChannels[i]);
			}
			else
			{
				printf("\nSUCCEDED dark voltage measurement on channel %d\n",auhChannels[i]);
			}
		}
	}

	do 
	{	//choose the mode
		puts("\n\nWhat mode do you want to work? (I/P)\n\tI\tInsertion Loss (IL) mode\n\tP\tPolarization Dependent Loss (PDL) mode\n");
		puts("Please choose one of the above selection or hit Escape key to quit the program!\n");
		iKey = toupper(getch());
		if (iKey == 'I' || iKey == 'P') 
			break ;
	}while ( iKey != 27 );
	if ( iKey == 27 ) return;


	//find the selected mode
	if (iKey == 'I')
	{
		iMode = ILMODE;
	}
	else 
	{
		iMode = PDLMODE;
	}

	if ( iMode ==ILMODE )
	{	//do the zero-loss for IL mode measurements if not done yet
		puts("\n\nDo you want to do a zero-loss measurements in IL mode? (Y/N)");
		if (toupper(getch()) == 'Y')
		{
			for ( i = 0 ; i < uhNumChannels; i++ )
			{	//first do zero loss on all active channels if not done yet
				if ( i > 0 )
				{
					printf("\n\nDo you want to continue with zero loss measurements? (Y/N)\n" );
					if (toupper((char)getch()) == 'N' )
					{
						break;
					}
				}
				printf("\n\nDo you want to get zero loss data for channel %d? (Y/N)\n", auhChannels[i]);
				if (toupper((char)getch()) == 'N' )
				{
					continue;
				}				
				printf("\n\nConnect channel number %d and hit any key to acquire zero loss!",auhChannels[i]);
				getch();
				printf("\n\nPlease wait to acquire zero loss extended for channel %d .........", auhChannels[i]);
				iErr = getReferenceEx( auhChannels[i] );
				if ( iErr < 0 )
				{
					printf("\7\ngetReferenceEx()\tError #%d",iErr);
					puts("\n\nHit Any Key To Close The Console...");
					getch();
					return;
				}
				else
				{
					printf("\nSUCCEDED zero loss measurement on channel %d\n",auhChannels[i]);
				}
			}
		}

	}
	else if (iMode == PDLMODE)
	{	//PDL mode works only in TPS1 mode ( S1, S2, S3, S4 ) with the PDL controller box
		if ( iTps != TPS1 )
		{	//force configuration settings for PDL mode here if not set previously
			tdsSwsConfig.iTPS = TPS1;
			tdsSwsConfig.iBandSelection = -1; //keep previous selection for band selection or select a new band here
			setConfiguration( &tdsSwsConfig ); 
		} 
		
		// do zero-loss for PDL mode if not done yet
		puts("\n\nDo you want to do a zero-loss measurements in PDL mode? (Y/N)");
		if (toupper(getch()) == 'Y')
		{	//For PDL measurement acquire zero loss for all channels to be measured
			for ( i = 0 ; i < uhNumChannels; i++ )
			{	//do zero loss on all active channels if not done yet
				if ( i > 0 )
				{
					printf("\n\nDo you want to continue with zero loss measurements? (Y/N)\n" );
					if (toupper((char)getch()) == 'N' )
					{
						break;
					}
				}
				printf("\n\nDo you want to get PDL data for channel %d? (Y/N)\n", auhChannels[i]);
				if (toupper((char)getch()) == 'N' )
				{
					continue;
				}
				printf("\n\nConnect channel number %d and hit any key to acquire all 4 zero loss for PDL !",auhChannels[i]);
				getch();
				printf("\n\nPlease wait to acquire zero loss extended for channel %d .........", auhChannels[i]);
				iErr = getReferenceEx( auhChannels[i] );
				if ( iErr < 0 )
				{
					printf("\7\ngetReferenceEx()\tError #%d",iErr);
					puts("\n\nHit Any Key To Close The Console...");
					getch();
					return;
				}
				else
				{
					printf("\nSUCCEDED zero loss measurement on channel %d\n",auhChannels[i]);
				}
			} //end of for ( i = 0 ; i < uhNumChannels; i++ )
		} //end of if (toupper(getch()) == 'Y')
	}//end of else if (iMode == PDLMODE)

	//Loop until quit by pressing Esc key.
	while( !_kbhit() )
	{
		if (iMode == ILMODE)
		{
			//here all channels from the active channels list are used
			printf("\n\nConnect your active channel number to acquire Insertion Loss on it!");
			getch();
			printf("\n\nPlease wait to acquire insertion loss extended for all %d channels of your list .........", uhNumChannels );
			iErr = doILTraces( auhChannels, uhNumChannels);	 //do IL traces for all bands and polarizations
			if (iErr < 0)
			{
				printf("\7\ndoILTraces()\tError # %d", iErr);
				printf("\n\nHit any key to close the application!");
				getch();
				return;
			}
			else
			{
				printf("\ndoILTraces() SUCCEDED on all %d channels of the list......\n", uhNumChannels );
			}
			//read IL traces
			for ( i = 0 ; i < uhNumChannels; i++ )
			{	
				if ( i > 0 )
				{
					printf("\n\nDo you want to continue to get IL data? (Y/N)\n" );
					if (toupper((char)getch()) == 'N' )
					{
						break;
					}
				}
				printf("\n\nDo you want to read IL data for channel %d? (Y/N)\n", auhChannels[i]);
				if (toupper((char)getch()) == 'N' )
				{
					continue;
				}
				//for all selected bands
				for ( uhBand = BAND_S; uhBand < MAX_BANDS; uhBand++ )
				{
					if ( auhActiveBand[uhBand] == 0 )
					{
						continue; //this band not required
					}
					//for all selected polarizations
					for ( uhPolar = S0; uhPolar < MAX_POLARIZATIONS; uhPolar++ )
					{
						if ( auhPolarList[uhPolar] == 0 )
						{
							continue; //this polarization not required
						}											
						//size of data
						lDataSize = getILDataSize( auhChannels[i], uhBand, uhPolar );
						if (lDataSize <= 0) 
						{
							printf("\7\ngetILDataSize()\tInvalid Data Size %d\n",lDataSize);
							printf("\n\nHit any key to close the application!");
							getch();
							return;
						}
						else
						{
							printf("\ngetILDataSize()\tIL Data Size = %d\n",lDataSize);
						}
						dpLamData = (double *)malloc(lDataSize*sizeof(double));
						dpPowData = (double *)malloc(lDataSize*sizeof(double));
						if ( !dpLamData || !dpPowData )
						{
							printf("\7\nOut of Memory\n");		
							goto FREE_MEMORY;

						}
						//get IL trace extended
						lReturn = getILTraceEx( auhChannels[i], uhBand, uhPolar, lDataSize, dpLamData, dpPowData );
						if (lReturn < 0)
						{
							printf("\7\ngetILTraceEx() on channel %d\tError #%d",auhChannels[i], lReturn);
						}
						else
						{
							printf("\ngetILTraceEx() succeded on channel %d for polarization S%d\n",auhChannels[i], uhPolar);
						}

						//analysis functions for MINIMUM PEAKS of IL trace
						iErr = getPeakPower( dpLamData,dpPowData, (unsigned short)lDataSize,(unsigned short)MAX_PEAK_REF, &uhPeakIndex, &dPowPeak, &dLamPeak);
						if (iErr < 0)
						{
							printf("\7\ngetPeakPower()\tError #%d",iErr);
						}
						else
						{
							printf("\nThe Peak Power acquired on channel %d is %.3lf at wavelength %.3lf\n", auhChannels[i], dPowPeak, dLamPeak);
						}

						iErr = getBandwidth( dpLamData,dpPowData,(unsigned short)lDataSize,(unsigned short)MAX_PEAK_REF, 3, FALSE, &dBandwidth);
						if (iErr < 0)	//set baseref parameter as true for minimim peaks and false for maximum peaks
						{
							printf("\7\ngetBandwidth()\tError #%d",iErr);
						}
						else
						{
							printf("\nThe bandwidth on channel %d is %.3lf\n",auhChannels[i],dBandwidth);
						}
						iErr = getCenterWave( dpLamData,dpPowData, (unsigned short)lDataSize, (unsigned short)MAX_PEAK_REF, 3, FALSE, &dCenLam, &dCenPow);
						if (iErr < 0)	
						{	//set baseref parameter as true for minimim peaks and false for maximum peaks
							printf("\7\ngetCenterWave()\tError #%d",iErr);
						}
						else
						{
							printf("\nThe center wave on channel %d is %.3lf\n", auhChannels[i], dCenLam);
						}
					} //end of for ( kPolar = S0; kPolar < MAX_POLARIZATIONS; kPolar++ )
				}//end of for ( jBand = BAND_S; jBand < MAX_BANDS; jBand++ )
			} //end of for ( i = 0 ; i < iNumChannels; i++ )
		}//end of if (iMode == ILMODE)
		else if ( iMode == PDLMODE)
		{	//here all the channels from the active channels list are used
			printf("\n\nConnect all channels and hit any key to to acquire IL for PDL!");
			getch();				
			printf("\n\nPlease wait to acquire insertion loss extended for all %d channels of your list .........", uhNumChannels );
			iErr = doILTraces( auhChannels, uhNumChannels);
			if (iErr < 0)
			{
				printf("\7\ndoILTraces()\tError # %d", iErr);
				printf("\n\nHit any key to close the application!");
				getch();
				return;
			}
			else
			{
				printf("\ndoILTraces() SUCCEDED on all %d channels of the list......\n", uhNumChannels );
			}
			//processing PDL for all IL traces acquired above
			printf("\nprocessing PDL for all IL traces of the user list.......\n");
			iErr = processPDLEx(auhChannels, uhNumChannels );
			if ( iErr < 0 )
			{
				printf("\nError in processPDLEx() function. Error Number %d .",iErr);
				goto FREE_MEMORY;
			}
			else
			{
				printf("\nprocessPDLEx() SUCCEDED on all %d channels of the list......\n", uhNumChannels );
			}
			
			//read PDL traces
			for ( i = 0 ; i < uhNumChannels; i++ )			
			{	//for all selected bands
				if ( i > 0 )
				{
					printf("\n\nDo you want to continue to get PDL data? (Y/N)\n" );
					if (toupper((char)getch()) == 'N' )
					{
						break;
					}
				}
				printf("\n\nDo you want to get PDL data for channel %d? (Y/N)\n", auhChannels[i]);
				if (toupper((char)getch()) == 'N' )
				{
					continue;
				}
				for ( uhBand = BAND_S; uhBand < MAX_BANDS; uhBand++ )
				{
					if ( auhActiveBand[uhBand] == 0 )
					{
						continue; //this band not required
					}								
					//size of PDL data
					lDataSize = getPDLDataSize( auhChannels[i], uhBand);
					if (lDataSize <= 0) 
					{
						printf("\7\ngetPDLDataSize()\tInvalid Data Size %d\n",lDataSize);
						printf("\n\nHit any key to close the application!");
						getch();
						return;
					}
					else
					{
						printf("\ngetPDLDataSize()\tData Size = %d\n",lDataSize);
					}
					//allocate space for PDL data
					dpLam = (double*)malloc(lDataSize*sizeof(double));
					dpMin = (double*)malloc(lDataSize*sizeof(double));
					dpMax = (double*)malloc(lDataSize*sizeof(double));
					dpAve = (double*)malloc(lDataSize*sizeof(double));
					dpPdl = (double*)malloc(lDataSize*sizeof(double));
					if (!dpLam || !dpMin || !dpMax || !dpAve || !dpPdl)
					{
						printf("\7\nOut of Memory\n");		
						goto FREE_MEMORY;
					}
					//get PDL trace extended
					lReturn = getPDLTraceEx( auhChannels[i], uhBand, lDataSize, dpLam, dpMin, dpMax, dpAve, dpPdl );
					if (lReturn < 0)
					{
						printf("\7\ngetPDLTraceEx() on channel %d\tError #%d",auhChannels[i], lReturn);
					}
					else
					{
						printf("\ngetPDLTraceEx() succeded on channel %d \n",auhChannels[i]);
					}
					//analysis only for dpMin array as example
					iErr = getPeakPower( dpLam,dpMin,(unsigned short)lDataSize,(unsigned short)MAX_PEAK_REF,&uhPeakIndex, &dPowPeak,&dLamPeak);
					if ( iErr < 0 )
					{
						printf("\7\ngetPeakPower()\tError #%d",iErr);
					}
					else
					{
						printf("\nThe Peak Power acquired on channel %d is %.3lf at wavelength %.3lf\n",auhChannels[i],dPowPeak,dLamPeak);
					}
					iErr = getBandwidth( dpLam,dpMin,(unsigned short)lDataSize,(unsigned short)MAX_PEAK_REF,3, FALSE, &dBandwidth);
					if (iErr < 0)	//set baseref parameter as true for minimim peaks and false for maximum peaks
					{
						printf("\7\ngetBandwidth()\tError #%d",iErr);
					}
					else
					{
						printf("\nThe bandwidth on channel %d is %.3lf\n",auhChannels[i],dBandwidth);
					}
					iErr = getCenterWave( dpLam,dpMin,(unsigned short)lDataSize,(unsigned short)MAX_PEAK_REF,3,FALSE, &dCenLam,&dCenPow);
					if (iErr < 0)	
					{	//set baseref parameter as true for minimim peaks and false for maximum peaks
						printf("\7\ngetCenterWave()\tError #%d",iErr);
					}
					else
					{
						printf("\nThe center wave on channel %d is %.3lf\n",auhChannels[i],dCenLam);
					}
				}//end of for ( jBand = BAND_S; jBand < MAX_BANDS; jBand++ )
			} //end of for ( i = 0 ; i < iNumChannels; i++ )

			//get Mueller matrix coefficients
			printf("\n\nDo you want to get Mueller coefficients? (Y/N)\n");
			if (toupper((char)getch()) == 'Y' )
			{	//for each channel
				for ( i = 0 ; i < uhNumChannels; i++ )			
				{	
					if ( i > 0 )
					{
						printf("\n\nDo you want to continue to retrieve Mueller data? (Y/N)\n" );
						if (toupper((char)getch()) == 'N' )
						{
							break;
						}
					}

					printf("\n\nDo you want to get Mueller coefficients for channel %d? (Y/N)\n", auhChannels[i]);
					if (toupper((char)getch()) == 'N' )
					{
						continue;
					}
					for ( uhBand = BAND_S; uhBand < MAX_BANDS; uhBand++ )
					{
						if ( auhActiveBand[uhBand] == 0 )
						{
							continue; //this band not required
						}								
						lDataSize = getMuellerDataSize( auhChannels[i], uhBand);	//same size as for PDL data
						if (lDataSize <= 0) 
						{
							printf("\7\ngetMuellerDataSize()\tInvalid Data Size %d\n",lDataSize);
							printf("\n\nHit any key to close the application!");
							getch();
							return;
						}
						else
						{
							printf("\ngetMuellerDataSize()\tData Size = %d\n",lDataSize);
						}
						dpLamMlr = (double*)malloc(lDataSize*sizeof(double));
						dpM00 = (double*)malloc(lDataSize*sizeof(double));
						dpM01 = (double*)malloc(lDataSize*sizeof(double));
						dpM02 = (double*)malloc(lDataSize*sizeof(double));
						dpM03 = (double*)malloc(lDataSize*sizeof(double));
						if ( !dpLamMlr || !dpM00 || !dpM01 || !dpM02 || !dpM03 )
						{
							printf("\7\nOut of Memory\n");		
							goto FREE_MEMORY;
						}
						//get Mueller data
						iErr = getMuellerTrace( auhChannels[i], uhBand, lDataSize, dpLamMlr, dpM00, dpM01, dpM02, dpM03 );
						if ( iErr < 0 )
						{
							printf("\nError in getMuellerTrace() function. Error Number %d and Channel Number %d.",iErr,auhChannels[i]);
							goto FREE_MEMORY;
						}
						else
						{
							printf("\ngetMuellerTrace() for channel %d done...\n",auhChannels[i]);
						}
					} //end of for ( uhBand = BAND_S; uhBand < MAX_BANDS; uhBand++ )
				} //end of for ( i = 0 ; i < uhNumChannels; i++ )	
			} //end of if (toupper((char)getch()) == 'Y' ) for Mueller matrix
		}//end of else if ( iMode == PDLMODE)
		puts("\n\nHit Escape Key To Close The Program or any other key to continue...");
		if (getch() == 27)
		{
			break;
		}
	}//end of 	while( !_kbhit() )

FREE_MEMORY:
	if (dpLam) free(dpLam);
	if (dpMin) free(dpMin);
	if (dpMax) free(dpMax);
	if (dpAve) free(dpAve);
	if (dpPdl) free(dpPdl);
	if (dpLamMlr) free(dpLamMlr);
	if (dpM00) free(dpM00);
	if (dpM01) free(dpM01);
	if (dpM02) free(dpM02);
	if (dpM03) free(dpM03);
	if (dpLamData) free(dpLamData);
	if (dpPowData) free(dpPowData);

	puts("\n\nHit Any Key To Close The Console...");
	getch();
	return;
} // end of main()


void triggerOneTrace()
{
	int	isTrigger = FALSE;
	int iError = 0;

	do
	{
		if(!isTrigger)
		{
			printf("\nStatus=%s",a2cStatus[iStatus]);
			iError = triggerTrace();
			Sleep(3000);
			isTrigger = TRUE;
			if (iError < 0)
			{
				printf( "\7\ntriggerTrace()\tError #%d", iError );
			}
			else
			{
				printf( "\7\ntriggerTrace() done.\n" );
			}
		}
		Sleep(500);
		iStatus = getTraceStatus();
		printf("\nStatus=%d\t%s",iStatus,a2cStatus[iStatus]);
	}while (!isTraceDone());		
} //end of void triggerOneTrace()


void saveBandSelection( int iBand )
{
	memset(auhActiveBand, 0, sizeof(auhActiveBand));
	if ( iBand < MAX_BANDS )
	{
		auhActiveBand[iBand] = 1;
	}
	else
	{
		switch ( iBand )
		{
			case BAND_CL:
				auhActiveBand[BAND_C] = 1;
				auhActiveBand[BAND_L] = 1;
				break;

			case BAND_CS:
				auhActiveBand[BAND_C] = 1;
				auhActiveBand[BAND_S] = 1;
				break;

			case BAND_CS_EXT:
				auhActiveBand[BAND_C] = 1;
				auhActiveBand[BAND_S_EXT] = 1;
				break;

			case BAND_CLS:
				auhActiveBand[BAND_CL_ONE] = 1;
				auhActiveBand[BAND_S] = 1;
				break;

			case BAND_CLS_EXT:
				auhActiveBand[BAND_CL_ONE] = 1;
				auhActiveBand[BAND_S_EXT] = 1;
				break;

			default:
				break;
		}
	} //end of if ( iBand < MAX_BANDS )
} //end of void saveBandSelection( int iBand )



void saveTpsSelection( int iTps )
{
	memset( auhPolarList, 0, sizeof(auhPolarList));
	switch ( iTps )
	{
		case TPS0:
			auhPolarList[S0] = 1;
			break;
		
		case TPS1:
			auhPolarList[S1] = 1;
			auhPolarList[S2] = 1;
			auhPolarList[S3] = 1;
			auhPolarList[S4] = 1;
			break;

		case TPS2:
			auhPolarList[S2] = 1;
			auhPolarList[S3] = 1;
			auhPolarList[S4] = 1;
			break;

		case TPS3:
			auhPolarList[S1] = 1;
			auhPolarList[S3] = 1;
			break;

		case TPS4:
			auhPolarList[S1] = 1;
			auhPolarList[S4] = 1;
			break;

		case TPS5:
			auhPolarList[S2] = 1;
			auhPolarList[S3] = 1;
			break;

		default:
			break;
	} //end of 	switch ( iTps )
} //end of void saveTpsSelection( int iTps )