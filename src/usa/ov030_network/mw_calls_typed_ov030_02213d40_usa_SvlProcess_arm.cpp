/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SvlProcess ov030_02213d40_usa_SvlProcess
#define DWC_Http_Destroy target_02211974
#define OS_IsThreadTerminated target_02093410
#define SvlParseHttp target_02213e14
#define DWCi_SetError target_02215b6c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_022527f8;
int OS_IsThreadTerminated(u8 *);
int SvlParseHttp();
void DWC_Http_Destroy(u8 *);
void DWCi_SetError(int, int);
}
extern "C" int SvlProcess() {
  if (!target_022527f8)
    return 0;
  if (!*(int *)(target_022527f8 + 0x1bac))
    return 1;
  if (OS_IsThreadTerminated(target_022527f8 + 0x1b40) == 1) {
    int status = *(int *)(target_022527f8 + 0x1028);
    switch (status) {
    case 8:
      if (!SvlParseHttp()) {
        DWC_Http_Destroy(target_022527f8 + 8);
        return 4;
      }
      DWC_Http_Destroy(target_022527f8 + 8);
      return 3;
    case 7:
      DWC_Http_Destroy(target_022527f8 + 8);
      return 5;
    default:
      DWC_Http_Destroy(target_022527f8 + 8);
      DWCi_SetError(17, -24101);
      return 4;
    }
  }
  return 2;
}
