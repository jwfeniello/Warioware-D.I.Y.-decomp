/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Auth_ParseHttp ov030_02210514_usa_AuthParseHttp
#define gDwcAuth target_02252744
#define str_FREE_bmwork target_0224f2ec
#define gAuthWifiInfo target_02252750
#define str_ALLOC_bmwork target_0224f2dc
#define DWC_Http_ParseResult target_0221214c
#define DWCi_Auth_FillResult target_022106ec
#define DWCi_AUTH_UpDateWiFiID target_02215780
#define DWCi_AUTH_RemakeWiFiID target_022157d0
#define DWCi_AUTH_MakeWiFiID target_0221573c
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
extern DwcAuth gDwcAuth;
extern DwcWifiInfo gAuthWifiInfo;
extern char str_ALLOC_bmwork[], str_FREE_bmwork[];
int DWC_Http_ParseResult(HttpWork *, int);
int DWCi_Auth_FillResult();
int DWCi_AUTH_UpDateWiFiID(DwcWifiInfo *, u8 *);
void DWCi_AUTH_RemakeWiFiID(DwcWifiInfo *);
void DWCi_AUTH_MakeWiFiID(u8 *);
}

/* The work for the settings memory must lie on a cache line. */
#define ALIGN_32(memory) ((u8 *)(((unsigned)(memory) + 31) & ~31u))

/* Reads the authentication server's answer. 20002 says that the new user id
 * was registered: it is stored. 20104 and 20108 ask for another user id.
 * Returns 21 for success, else an error. */
extern "C" int DWCi_Auth_ParseHttp() {
  DwcAlloc alloc = gDwcAuth.work->param.alloc;
  DwcFree release = gDwcAuth.work->param.release;
  if (DWC_Http_ParseResult(gDwcAuth.work->http, 0) != 1) {
    gDwcAuth.work->result.code = 20100;
    return 14;
  }
  if (DWCi_Auth_FillResult())
    return 14;
  int code = gDwcAuth.work->result.code;
  if (code < 20100) {
    if (code == 20002) {
      u8 *work = (u8 *)alloc(str_ALLOC_bmwork, 0x71f);
      if (!work) {
        gDwcAuth.work->result.code = 20100;
        return 2;
      }
      if (DWCi_AUTH_UpDateWiFiID(&gAuthWifiInfo, ALIGN_32(work)) != 1) {
        release(str_FREE_bmwork, work, 0);
        gDwcAuth.work->result.code = 20100;
        return 15;
      }
      release(str_FREE_bmwork, work, 0);
    }
    return 21;
  }
  switch (code) {
  case 20104:
    DWCi_AUTH_RemakeWiFiID(&gAuthWifiInfo);
    gDwcAuth.work->result.code = 20104;
    return 16;
  case 20108: {
    u8 *work = (u8 *)alloc(str_ALLOC_bmwork, 0x700);
    if (!work) {
      gDwcAuth.work->result.code = 20108;
      return 17;
    }
    DWCi_AUTH_MakeWiFiID(ALIGN_32(work));
    release(str_FREE_bmwork, work, 0);
    gDwcAuth.work->result.code = 20108;
    return 17;
  }
  default:
    return 18;
  }
}
