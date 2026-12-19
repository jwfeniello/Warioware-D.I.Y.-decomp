/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define str_ALLOC_http_lowrecvbuf target_0224f4b8
#define str_ALLOC_http_lowsendbuf target_0224f4d0
#define MI_CpuFill8 target_0209561c
#define DWCi_Http_AllocBuffer target_02211d64
#define DWCi_Http_SetHostinfo target_02211ea4
#define DWCi_Http_WriteBasicHeader target_02211a28
/* NAMES END */
typedef unsigned char u8;
typedef char *(*Alloc)(const char *, unsigned);
struct Params {
  int words[7];
};
extern "C" char str_ALLOC_http_lowrecvbuf[], str_ALLOC_http_lowsendbuf[];
extern "C" void MI_CpuFill8(void *, int, unsigned);
extern "C" int DWCi_Http_AllocBuffer(void *, void *, int),
    DWCi_Http_SetHostinfo(void *, int), DWCi_Http_WriteBasicHeader(void *);
extern "C" int ov030_022111c0_usa_DWC_Http_Create(u8 *http, Params *params) {
  Alloc alloc = (Alloc)params->words[3];
  MI_CpuFill8(http, 0, 0x1c14);
  *(int *)(http + 0x1a30) = -1;
  *(int *)(http + 0x1a34) = -1;
  *(Params *)(http + 0x1004) = *params;
  if (!(*(void **)(http + 0x19cc) = alloc(str_ALLOC_http_lowrecvbuf, 0xb68))) {
    *(int *)(http + 0x1020) = 1;
    return 1;
  }
  if (!(*(void **)(http + 0x19d0) = alloc(str_ALLOC_http_lowsendbuf, 0x5ea))) {
    *(int *)(http + 0x1020) = 1;
    return 1;
  }
  if (!DWCi_Http_AllocBuffer(http, http + 0x1a08, *(int *)(http + 0x100c))) {
    *(int *)(http + 0x1020) = 1;
    return 1;
  }
  if (!DWCi_Http_SetHostinfo(http, params->words[0])) {
    *(int *)(http + 0x1020) = 1;
    return 1;
  }
  if (!(*(int *)(http + 0x1020) = DWCi_Http_WriteBasicHeader(http)))
    http[0x1000] = 255;
  return *(int *)(http + 0x1020);
}
