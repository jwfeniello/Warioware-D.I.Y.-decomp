/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenNetworkTransfer ov030_0224ac38_usa_OpenNetworkTransfer
#define Gdb_Printf target_0224b108
#define str_sakeGetFileDownloadURL_failed target_02252384
#define str_DWC_GetGHTTPDataEx_failed_d target_022523a4
#define DWC_GetGHTTPDataEx target_02222b50
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern void *target_022568b0;
extern int target_022568c0[];
extern char str_sakeGetFileDownloadURL_failed[], str_DWC_GetGHTTPDataEx_failed_d[];
void target_0224b70c(), Gdb_Printf(int, char *, ...), target_0224bc04(int);
int target_0224b160(int *), target_02076704(void *, int, u8 *),
    target_0224b920(int, int),
    DWC_GetGHTTPDataEx(u8 *, u8 *, int, int, void (*)(), int);
}

extern "C" int OpenNetworkTransfer(int id, u8 *buffer,
                                                      int length, int arg,
                                                      int param) {
  u8 tmp[128];
  int result;
  if (target_0224b160(&result))
    return result;
  int *const state = target_022568c0;
  state[1] = arg;
  if (!target_02076704(target_022568b0, id, tmp)) {
    Gdb_Printf(498, str_sakeGetFileDownloadURL_failed);
    return target_0224b920(5, 14);
  }
  int handle = DWC_GetGHTTPDataEx(tmp, !buffer ? 0 : buffer + 2048, length, 0,
                               target_0224b70c, param);
  state[0] = handle;
  if (handle < 0) {
    Gdb_Printf(509, str_DWC_GetGHTTPDataEx_failed_d, handle);
    return 21;
  }
  target_0224bc04(5);
  return 0;
}
