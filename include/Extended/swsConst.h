#ifndef SWSCONST_H
#define SWSCONST_H

#if defined(__cplusplus)
extern "C"
{
#endif



#ifndef max
	#define max(a,b)            (((a) > (b)) ? (a) : (b))
#endif

#ifndef min
	#define min(a,b)            (((a) < (b)) ? (a) : (b))
#endif



typedef struct
{
	int iBandSelection;
	int iTPS;

}SWS_CONFIG;


/*Polarization type*/
#define	S0	0
#define	S1	1
#define	S2	2
#define S3	3
#define S4	4


#define TPS0	0
#define TPS1	1
#define TPS2	2
#define TPS3	3
#define TPS4	4
#define TPS5	5

/*Switch settings*/
#define SWITCH_NONE	0
#define SWITCH_RX	1
#define SWITCH_TX	2

#define MAX_SKIP_SCANS	12
#define MAX_SKIP_BAND	6

/*Band type*/
#define	BAND_S			0
#define	BAND_C			1
#define	BAND_L			2
#define	BAND_S_EXT		3
#define BAND_CL_ONE		4
#define MAX_BANDS		5
#define	BAND_CL			5
#define	BAND_CS			6
#define	BAND_CS_EXT		7
#define	BAND_CLS		8
#define BAND_CLS_EXT	9
#define BAND_END_MARKER	10


#ifndef MAX_CHANNELS
#define MAX_CHANNELS			128
#endif

//XScale Units
#define	UNITS_NM				0
#define UNITS_GHZ				1
//Yscale Units
#define UNITS_DB				0
#define UNITS_PERCENT			1


#ifndef PI
	#define PI	3.14159265359
#endif

#define	NM_GHZ_FACTOR			299792458

/*Bandwidth and center wavelength reference*/
#define	FROM_PEAK				0
#define FROM_BASE				1

//Constants for analysis and Xtalk reference
#define REF_CW					0
#define REF_ITU					1
#define	REF_CUSTOM				2	

#define STARTPOINT				5
#define PDLBADVALUE				-1
#define	ILBADVALUE				-120
#define	POWERLOWLIMIT			1E-12
#define LEVELZERO				1E-30
#define	BANDSIZE				10
#define PDLSIZE					4	
#define	MIN_PDLMODE				0x1
#define	MAX_PDLMODE				0x2
#define AVE_PDLMODE				0x4
#define	PDL_PDLMODE				0x8
#define MEM_PDLMODE				0x10
#define MAX_ID_LEN				9
#define MAX_SN_LEN				17
#define MAX_REV_LEN				9
#define MAX_DESC_LEN			41
#define	MAX_PEAK_REF			0
#define	MIN_PEAK_REF			1
#define	POLARIZATION_OFF		0
#define	POLARIZATION_ON			1
#define CAL_HARDCODED_VALUES	2
#define DV_HARDCODED_VALUE		3
#define MAX_TRIGGER_COUNTS		6
#define MAXPOINTS				MAX_DATA	
#define	MAXMODULES				MAX_CHANNELS+1	
#define CM_ID					0
#define	N0						1.4681		
#define	CW						1.55E3		
#define	D 						1.72E-08	
#define	dW						0.001
#define	UPPER_LEVEL				5.0
#define	ALFA_CM_LEVEL			-30.0
#define	CAL_CM_LEVEL			-30.0
#define	ALFA_LEVEL				-40.0	
#define	CAL_LEVEL				-40.0

/* ERROR CONSTANTS DEFINITIONS */
#define SUCCESS					0
#define INDEX_UNDER_ZERO		-1
#define INDEX_OVER_TRACESIZE	-2
#define	MEM_ALLOC_FAILED		-3
#define M0L_CALCUL_ERROR		-4
#define	NO_COLLECTED_DATA		-5
#define	POW_CAL_ERROR			-6
#define WAVE_CAL_ERROR			-7
#define	SET_PCAL_ERROR			-8
#define GET_PCAL_ERROR			-9
#define	SET_M0L_ERROR			-10
#define GET_M0L_ERROR			-11
#define NOT_ENOUGH_POINTS		-12
#define CHANNEL_NO_DATA			-13
#define PEAK_NOT_FOUND			-14
#define INTERPOLATION_ERROR		-15
#define	INVALID_DATA_VALUE		-16
#define INVALID_ZERO_LOSS		-17
#define REQUEST_SCAN_ERROR		-18
#define REQUEST_AVERAGE_ERROR	-19
#define REQUEST_OWBINFO_ERROR	-20
#define RESET_COUNTER_TIMEOUT	-21
#define TRIGGER_TRACE_TIMEOUT	-22
#define WRITE_CACHE_ERROR		-23
#define READ_CACHE_ERROR		-24
#define DATA_PROCESS_ERROR		-25
#define INVALID_ZEROLOSS_DATA	-26
#define BLINK_LED_ERROR			-27
#define WRITE_LED_ERROR			-28
#define INVALID_INPUT_DATA		-29
#define INVALID_IL_TRACE		-30
#define ACQUIRE_PDL_TIMEOUT		-31
#define INVALID_PDL_ACQUISITION	-32
#define POLARIZATION_FLAG_OFF	-33
#define DV_TOO_MUCH_LIGHT		-34
#define	SET_SWITCH_BAND_ERROR	-35
#define INVALID_BAND_DATA		-36
#define	INIT_OWB_ERROR			-37
#define	INVALID_POLAR_VALUE		-38





#if defined(__cplusplus)
}
#endif

#endif //for SWSCONST_H