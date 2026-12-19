/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenNamedNetworkTransfer ov030_0224ad2c_usa_OpenNamedNetworkTransfer
#define Gdb_Printf target_0224b108
#define str_data_02252400 target_02252400
#define ghttpPostAddFileFromMemoryA target_0205a488
#define DWC_PostGHTTPData target_022228dc
#define GameDatabasePostCallback target_0224b5dc
#define DWC_GHTTPNewPost target_022228b8
#define str_sakeGetFileUploadURL_failed target_022523c4
#define str_DWC_GHTTPNewPost_failed target_022523e4
#define str_ghttpPostAddFileFromMemory_failed target_02252408
#define str_DWC_PostGHTTPData_failed_d target_0225242c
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

extern "C" {
int target_02076770(void *, u8 *),
    ghttpPostAddFileFromMemoryA(int, char *, int, int, char *, int),
    DWC_PostGHTTPData(u8 *, int *, void (*)(), int);
void GameDatabasePostCallback(), DWC_GHTTPNewPost(int *);
extern char str_sakeGetFileUploadURL_failed[], str_DWC_GHTTPNewPost_failed[], str_data_02252400[],
    str_ghttpPostAddFileFromMemory_failed[], str_DWC_PostGHTTPData_failed_d[];
}

extern "C" int
OpenNamedNetworkTransfer(int x, int y, char *name, int tag) {
  int result;
  u8 tmp[128];
  if (target_0224b160(&result))
    return result;
  int *const state = target_022568c0;
  state[2] = tag;
  if (!target_02076770(target_022568b0, tmp)) {
    Gdb_Printf(547, str_sakeGetFileUploadURL_failed);
    return target_0224b920(6, 14);
  }
  DWC_GHTTPNewPost(state);
  if (!state[0]) {
    Gdb_Printf(553, str_DWC_GHTTPNewPost_failed);
    return 21;
  }
  if (!ghttpPostAddFileFromMemoryA(state[0], name ? name : str_data_02252400, x, y,
                       name ? name : str_data_02252400, 0)) {
    Gdb_Printf(564, str_ghttpPostAddFileFromMemory_failed);
    return target_0224b920(6, 2);
  }
  int handle = DWC_PostGHTTPData(tmp, state, GameDatabasePostCallback, 0);
  state[1] = handle;
  if (handle < 0) {
    Gdb_Printf(571, str_DWC_PostGHTTPData_failed_d, handle);
    return 21;
  }
  target_0224bc04(6);
  return 0;
}
