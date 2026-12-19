/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SvlParseHttp ov030_02213e14_usa_SvlParseHttp
#define DWCi_SetError target_02215b6c
#define RecoveredRoutine_02212444 target_02212444
#define DWC_Http_GetResult target_022123ec
#define StrToLongBase10 target_020ad0a4
#define str_Date_0224f99c target_0224f99c
#define str_httpresult_0224f9a4 target_0224f9a4
#define str_returncd_0224f9b0 target_0224f9b0
#define str_svchost target_0224f9bc
#define str_servicetoken target_0224f9c4
#define str_statusdata target_0224f9d4
#define DWC_Http_ParseResult target_0221214c
#define DWC_Auth_SetNasTimeDiff target_022137d8
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_022527f8;
extern int target_021de1a0;
extern char str_Date_0224f99c[], str_httpresult_0224f9a4[], str_returncd_0224f9b0[],
    str_svchost[], str_servicetoken[], str_statusdata[];
int DWC_Http_ParseResult(u8 *, int);
char *DWC_Http_GetResult(u8 *, char *);
void DWC_Auth_SetNasTimeDiff(char *);
int StrToLongBase10(char *);
void DWCi_SetError(int, int);
int RecoveredRoutine_02212444(u8 *, char *, void *, int);
}
extern "C" int SvlParseHttp() {
  u8 *s = target_022527f8;
  char field[4];
  if (!DWC_Http_ParseResult(s + 8, 0)) {
    DWCi_SetError(16, -25101);
    return 0;
  }
  char *v = DWC_Http_GetResult(s + 8, str_Date_0224f99c);
  if (v)
    DWC_Auth_SetNasTimeDiff(v);
  v = DWC_Http_GetResult(s + 8, str_httpresult_0224f9a4);
  if (!v) {
    DWCi_SetError(16, -25101);
    return 0;
  }
  int status = StrToLongBase10(v);
  if (target_021de1a0 == 34) {
    DWCi_SetError(16, -25101);
    return 0;
  }
  if (status != 200) {
    DWCi_SetError(16, -25000 - status);
    return 0;
  }
  if (RecoveredRoutine_02212444(s + 8, str_returncd_0224f9b0, field, 4) <= 0) {
    DWCi_SetError(16, -25101);
    return 0;
  }
  status = StrToLongBase10(field);
  if (target_021de1a0 == 34) {
    DWCi_SetError(16, -25101);
    return 0;
  }
  if (status >= 100) {
    DWCi_SetError(16, -24000 - status);
    return 0;
  }
  if (RecoveredRoutine_02212444(s + 8, str_svchost,
                      (*(u8 **)(target_022527f8 + 0x1c1c)) + 4, 64) < 0 ||
      RecoveredRoutine_02212444(s + 8, str_servicetoken,
                      (*(u8 **)(target_022527f8 + 0x1c1c)) + 0x45, 300) < 0 ||
      RecoveredRoutine_02212444(s + 8, str_statusdata, field, 1) < 0) {
    DWCi_SetError(16, -25101);
    return 0;
  }
  *(int *)(*(u8 **)(target_022527f8 + 0x1c1c)) = (signed char)field[0] == 'Y';
  return 1;
}
