/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_Destroy ov030_02211974_usa_ghidra
#define DWCi_Http_FreeBuffer target_02211dbc
#define str_FREE_http_lowrecvbuf target_0224f530
#define str_FREE_http_lowsendbuf target_0224f548
#define MI_CpuFill8 target_0209561c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
typedef int code();
extern u8 str_FREE_http_lowrecvbuf[];
extern u8 str_FREE_http_lowsendbuf[];
extern void MI_CpuFill8();
extern void DWCi_Http_FreeBuffer();
extern void target_022124d8();

void DWC_Http_Destroy(undefined *arg0)

{
  code *pcVar1;
  
  pcVar1 = *(code **)(arg0 + 0x1014);
  if (arg0 == (undefined *)0x0) {
    return;
  }
  target_022124d8(arg0,arg0 + 0x1a38,0x20);
  DWCi_Http_FreeBuffer(arg0,arg0 + 0x1a08);
  DWCi_Http_FreeBuffer(arg0,arg0 + 0x19f8);
  if (*(int *)(arg0 + 0x19cc) != 0) {
    (*pcVar1)(((u32)str_FREE_http_lowrecvbuf),*(int *)(arg0 + 0x19cc),0);
    *(undefined4 *)(arg0 + 0x19cc) = 0;
  }
  if (*(int *)(arg0 + 0x19d0) != 0) {
    (*pcVar1)(((u32)str_FREE_http_lowsendbuf),*(int *)(arg0 + 0x19d0),0);
    *(undefined4 *)(arg0 + 0x19d0) = 0;
  }
  MI_CpuFill8((uint)arg0,0,0x1c14);
  return;
}

