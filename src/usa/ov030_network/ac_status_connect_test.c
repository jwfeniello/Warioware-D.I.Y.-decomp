#include "wwdiy/dwc_core.h"

/* Functions of this file are called by address: the check against the
 * retail code needs it. */
#define Call_makeShopWepKey target_0220eebc
#define Call_DWCi_AC_SetError target_0220ca8c
#define Call_DWCi_AC_GetResult target_0220d918
#define Call_GetIrregularError target_0220d9ac

typedef struct WcmNotice {     /* what the wireless manager tells */
    s16 kind;
    s16 result;
    AcBeacon *beacon;
    s32 reason;
} WcmNotice;

extern int SOC_Startup();
extern int MIi_CpuCopy32();
extern int MI_CpuCopy8();
extern int DGT_Hash1Reset();
extern int MATH_MD5Update();
extern int DGT_Hash1GetDigest_R();
extern int memcmp();
extern void *DWCi_AC_GetMemPtr();
extern int DWCi_AC_GetPhase();
extern int Call_DWCi_AC_SetError();
extern int DWCi_AC_GetError();
extern int DWCi_AC_SetApType();
extern int DWCi_AC_GetBeacon();
extern int DWCi_AC_CloseNetwork();
extern int Call_DWCi_AC_GetResult();
extern int GetProgramaError();
extern u32 Call_GetIrregularError();
extern int GetNotFoundAP();
extern int GetNotFoundInet();
extern int MakeSOCConfig();
extern int decodeSSID();
extern int Call_makeShopWepKey();
extern int DWC_Netcheck_Create();
extern int gSoclGlobals;    /* of the socket library; 4 before SOC_Startup */
extern char str_NDWCSHAP[];
extern volatile u32 gCustomNas;

/* What auto-connect is at: 0 not started, 1 searching, 2 connecting,
 * 3 testing the connection, 4 ending a failed try, 5 connected, or the
 * negative error code. */
int DWC_AC_GetStatus(void)
{
  unsigned int phase;

  phase = DWCi_AC_GetPhase();
  if ( phase <= AC_PHASE_START )
    return 0;
  if ( phase < AC_PHASE_CONNECT_START )
    return 1;
  if ( phase == AC_PHASE_CONNECT_RETRY )
    return 4;
  if ( phase < AC_PHASE_TEST_START )
    return 2;
  if ( phase == AC_PHASE_TEST_RETRY )
    return 4;
  if ( phase < AC_PHASE_COMPLETE )
    return 3;
  if ( phase == AC_PHASE_COMPLETE )
    return 5;
  if ( phase == AC_PHASE_ERROR )
    return 4;
  return Call_DWCi_AC_GetResult();
}

/* Puts a connection setting in one of the three places. */
int DWCi_AC_InsertApInfo(int index, const void *setting)
{
  AcSearchWork *search;

  search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
  return MIi_CpuCopy32(setting, &search->settings[index], 0xf0);
}

/* Allocates one of the blocks with the caller's allocator; 0 if it exists. */
int DWCi_AC_Alloc(int block, int size)
{
  AcControl *control;
  int allocated;

  control = DWCi_AC_GetMemPtr(AC_MEM_CONTROL);
  allocated = control->allocated;
  if ( (allocated & block) != 0 )
    return 0;
  control->allocated = allocated | block;
  return (int)control->alloc(block, size);
}

/* Notes an error and the phase it came in. */
int DWCi_AC_SetError(int error)
{
  AcControl *control;
  int phase;

  control = DWCi_AC_GetMemPtr(AC_MEM_CONTROL);
  control->error = error;
  phase = DWCi_AC_GetPhase();
  control->phaseAtError = phase;
  return phase;
}

/* Turns the second SSID of a setting (3-5) into the setting (0-2); also
 * makes 3 of the USB connector and 4 of a shop's access point. */
unsigned int DWCi_ConvConnectAPType(unsigned int type)
{
  if ( type > AC_TARGET_USER3 )
    return (unsigned char)(type - 3);
  return type;
}

/* The wireless manager's callback: a refused connection or a beacon. */
int DWCi_AC_CallBackWCM(WcmNotice *notice)
{
  int result;                  /* the AcSearchWork */
  int kind;

  result = (int)DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
  kind = notice->kind;
  if ( kind == 5 )
  {
    if ( notice->result != 0 )
    {
      switch ( notice->reason )
      {
        case 13:
          ((AcSearchWork *)result)->failureReason = AC_FAILURE_AUTH_ALG;
          break;
        case 15:
          ((AcSearchWork *)result)->failureReason = AC_FAILURE_CHALLENGE;
          break;
        case 17:
          ((AcSearchWork *)result)->failureReason = AC_FAILURE_FULL;
          break;
        default:
          ((AcSearchWork *)result)->failureReason = AC_FAILURE_OTHER;
          break;
      }
    }
  }
  else if ( kind == 7 )
  {
    return DWCi_AC_GetBeacon(notice->beacon);
  }
  return result;
}

/* The authentication option for WCM_ConnectAsync. */
int GetAuthMode(AcSearchWork *search)
{
  if ( search->sharedKey == 1 )
    return 0xc0000;
  else
    return 0x80000;
}

/* Closes the network after an error; returns the next phase. */
int DWCi_AC_Error(void)
{
  AcControl *control;

  control = DWCi_AC_GetMemPtr(AC_MEM_CONTROL);
  if ( DWCi_AC_CloseNetwork(&control->phaseAtError) == 1 )
    return AC_PHASE_FAILED;
  else
    return AC_PHASE_ERROR;
}

/* The error code of a connection that failed, by the kind of error. */
int DWCi_AC_GetResult(void)
{
  AcControl *control;
  int error;

  control = DWCi_AC_GetMemPtr(AC_MEM_CONTROL);
  error = DWCi_AC_GetError();
  if ( error < AC_ERROR_IRREGULAR )
    return GetProgramaError();
  if ( error < AC_ERROR_NO_AP )
    return Call_GetIrregularError();
  if ( error == AC_ERROR_NO_AP )
    return GetNotFoundAP(control);
  return GetNotFoundInet(control);
}

u32 GetIrregularError(void)
{
    return -6;
}

/* Connection test, first step: starts the socket library. */
int ConnectTestStart(AcSearchWork *search)
{
  AcControl *control;
  AcSocConfig *config;

  control = DWCi_AC_GetMemPtr(AC_MEM_CONTROL);
  config = DWCi_AC_GetMemPtr(AC_MEM_SOC_CONFIG);
  MakeSOCConfig(control, search, config);
  gSoclGlobals = 4;
  if ( SOC_Startup(config) == 0 )
    return AC_PHASE_TEST_ADDRESS;
  Call_DWCi_AC_SetError(AC_ERROR_SOC_START);
  return AC_PHASE_ERROR;
}

/* Connection test: starts the HTTP check of the internet connection. */
int ConnectTestCreate(void)
{
  AcNetcheckParam *param;

  param = DWCi_AC_GetMemPtr(AC_MEM_NETCHECK);
  if ( DWC_Netcheck_Create(param) == 0 )
    return AC_PHASE_TEST_PROCESS;
  Call_DWCi_AC_SetError(AC_ERROR_NETCHECK_CREATE);
  return AC_PHASE_ERROR;
}

/* Connection test passed: notes the kind of access point. */
int ConnectTestEnd(AcSearchWork *search)
{
  DWCi_AC_SetApType(search->connectType);
  return AC_PHASE_COMPLETE;
}

/* The WEP key that a shop access point's SSID stands for. */
int DWCi_AC_GetNintendoShopWepKey(const u8 *ssid, u8 *key)
{
  u8 decoded[24];

  decodeSSID(ssid, decoded);
  return Call_makeShopWepKey(decoded, key);
}

/* The 10 characters after "NDWCSHAP" in a decoded shop SSID. */
int DWCi_AC_GetPostalCode(const u8 *ssid, u8 *code)
{
  int differ;
  u8 decoded[8];
  u8 postalCode[16];           /* goes on from decoded[] */

  decodeSSID(ssid, decoded);
  differ = memcmp(decoded, str_NDWCSHAP, 8);
  if ( differ == 0 )
    return MI_CpuCopy8(postalCode, code, 10);
  return differ;
}

/* A shop's WEP key: 13 bytes out of the MD5 digest of the decoded SSID. */
int makeShopWepKey(const u8 *decoded, u8 *key)
{
  u8 digest[3];
  u8 digestFrom3[17];          /* goes on from digest[] */
  u8 context[88];

  DGT_Hash1Reset(context);
  MATH_MD5Update(context, decoded, 24);
  DGT_Hash1GetDigest_R(digest, context);
  return MI_CpuCopy8(digestFrom3, key, 13);
}

u32 WDS_GetWorkAreaSize(void)
{
    return 0x1da0;
}

/* Whether a hotspot's 10-byte id is made of printable characters. */
int WDS_IsValidSpotInfo(const u8 *spotInfo)
{
  int i;
  unsigned int c;

  for ( i = 0; i < 10; ++i )
  {
    c = spotInfo[i];
    if ( c < 0x20 || c > 0x7E )
      return 0;
  }
  return 1;
}

/* The authentication server's address to use instead of the usual one. */
void DWC_Auth_SetCustomNas(u32 url)
{
    gCustomNas = url;
}

u32 DWCi_Auth_GetCustomNas(void)
{
    u32 url = gCustomNas;
    return url;
}
