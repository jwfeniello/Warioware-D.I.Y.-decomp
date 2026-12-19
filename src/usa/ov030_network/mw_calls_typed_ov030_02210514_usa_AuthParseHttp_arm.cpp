/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Auth_ParseHttp ov030_02210514_usa_AuthParseHttp
#define str_FREE_bmwork target_0224f2ec
#define str_ALLOC_bmwork target_0224f2dc
#define DWC_Http_ParseResult target_0221214c
#define DWCi_Auth_FillResult target_022106ec
#define DWCi_AUTH_UpDateWiFiID target_02215780
#define DWCi_AUTH_RemakeWiFiID target_022157d0
#define DWCi_AUTH_MakeWiFiID target_0221573c
/* NAMES END */
typedef unsigned char u8;
typedef u8 *(*Alloc)(char *, unsigned);
typedef void (*Free)(char *, u8 *, int);
extern "C" {
extern u8 target_02252744[], target_02252750[];
extern char str_ALLOC_bmwork[], str_FREE_bmwork[];
int DWC_Http_ParseResult(void *, int);
int DWCi_Auth_FillResult();
int DWCi_AUTH_UpDateWiFiID(u8 *, u8 *);
void DWCi_AUTH_RemakeWiFiID(u8 *);
void DWCi_AUTH_MakeWiFiID(u8 *);
}
extern "C" int DWCi_Auth_ParseHttp() {
  Alloc alloc = *(Alloc *)((*(u8 **)(target_02252744 + 8)) + 0x120c);
  Free release = *(Free *)((*(u8 **)(target_02252744 + 8)) + 0x1210);
  if (DWC_Http_ParseResult(*(void **)((*(u8 **)(target_02252744 + 8)) + 0x1314),
                      0) != 1) {
    (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008)) = 0x4e84;
    return 14;
  }
  if (DWCi_Auth_FillResult())
    return 14;
  int code = (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008));
  if (code < 0x4e84) {
    if (code == 0x4e22) {
      u8 *work = alloc(str_ALLOC_bmwork, 0x71f);
      if (!work) {
        (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008)) = 0x4e84;
        return 2;
      }
      if (DWCi_AUTH_UpDateWiFiID(target_02252750,
                          (u8 *)(((unsigned)work + 31) & ~31u)) != 1) {
        release(str_FREE_bmwork, work, 0);
        (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008)) = 0x4e84;
        return 15;
      }
      release(str_FREE_bmwork, work, 0);
    }
    return 21;
  }
  switch (code) {
  case 0x4e88:
    DWCi_AUTH_RemakeWiFiID(target_02252750);
    (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008)) = 0x4e88;
    return 16;
  case 0x4e8c: {
    u8 *work = alloc(str_ALLOC_bmwork, 0x700);
    if (!work) {
      (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008)) = 0x4e8c;
      return 17;
    }
    DWCi_AUTH_MakeWiFiID((u8 *)(((unsigned)work + 31) & ~31u));
    release(str_FREE_bmwork, work, 0);
    (*(int *)((*(u8 **)(target_02252744 + 8)) + 0x1008)) = 0x4e8c;
    return 17;
  }
  default:
    return 18;
  }
}
