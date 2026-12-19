/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Svl_ParseHttp ov030_02213e14_usa_SvlParseHttp
#define DWCi_SetError target_02215b6c
#define gSvlWork target_022527f8
#define DWC_Http_GetBase64DecodedResult target_02212444
#define gErrno target_021de1a0
#define DWC_Http_GetResult target_022123ec
#define atoi target_020ad0a4
#define str_Date_0224f99c target_0224f99c
#define str_httpresult_0224f9a4 target_0224f9a4
#define str_returncd_0224f9b0 target_0224f9b0
#define str_svchost target_0224f9bc
#define str_servicetoken target_0224f9c4
#define str_statusdata target_0224f9d4
#define DWC_Http_ParseResult target_0221214c
#define DWC_Auth_SetNasTimeDiff target_022137d8
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
extern SvlWork *gSvlWork;
extern int gErrno;    /* errno; 34: out of range */
extern char str_Date_0224f99c[], str_httpresult_0224f9a4[], str_returncd_0224f9b0[],
    str_svchost[], str_servicetoken[], str_statusdata[];
int DWC_Http_ParseResult(HttpWork *, int);
char *DWC_Http_GetResult(HttpWork *, char *);
void DWC_Auth_SetNasTimeDiff(char *);
int atoi(char *);
void DWCi_SetError(int, int);
int DWC_Http_GetBase64DecodedResult(HttpWork *, char *, void *, int);
}

/* Reads the answer to a token request: the time, the return code (100 and
 * up: error), the service's host and the token. Returns 0 on an error. */
extern "C" int DWCi_Svl_ParseHttp() {
  SvlWork *work = gSvlWork;
  char field[4];
  if (!DWC_Http_ParseResult(&work->http, 0)) {
    DWCi_SetError(16, -25101);
    return 0;
  }
  char *value = DWC_Http_GetResult(&work->http, str_Date_0224f99c);
  if (value)
    DWC_Auth_SetNasTimeDiff(value);
  value = DWC_Http_GetResult(&work->http, str_httpresult_0224f9a4);
  if (!value) {
    DWCi_SetError(16, -25101);
    return 0;
  }
  int code = atoi(value);
  if (gErrno == 34) {
    DWCi_SetError(16, -25101);
    return 0;
  }
  if (code != 200) {
    DWCi_SetError(16, -25000 - code);
    return 0;
  }
  if (DWC_Http_GetBase64DecodedResult(&work->http, str_returncd_0224f9b0, field, 4) <= 0) {
    DWCi_SetError(16, -25101);
    return 0;
  }
  code = atoi(field);
  if (gErrno == 34) {
    DWCi_SetError(16, -25101);
    return 0;
  }
  if (code >= 100) {
    DWCi_SetError(16, -24000 - code);
    return 0;
  }
  if (DWC_Http_GetBase64DecodedResult(&work->http, str_svchost, gSvlWork->result->host, 64) < 0 ||
      DWC_Http_GetBase64DecodedResult(&work->http, str_servicetoken, gSvlWork->result->token, 300) < 0 ||
      DWC_Http_GetBase64DecodedResult(&work->http, str_statusdata, field, 1) < 0) {
    DWCi_SetError(16, -25101);
    return 0;
  }
  gSvlWork->result->available = (signed char)field[0] == 'Y';
  return 1;
}
