/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
#define WriteBasicHeader target_02211a28
/* NAMES END */
typedef unsigned char u8;
typedef char *(*Alloc)(const char *, unsigned);
typedef void (*Free)(const char *, void *, int);
struct Params {
  int words[7];
};
extern "C" char target_0224f4b8[], target_0224f4d0[];
extern "C" void MemFill32_0209561c(void *, int, unsigned);
extern "C" int target_02211d64(void *, void *, int),
    target_02211ea4(void *, int), WriteBasicHeader(void *);
extern "C" int ov030_022111c0_usa_DWC_Http_Create(u8 *http, Params *params) {
  Alloc alloc = (Alloc)params->words[3];
  MemFill32_0209561c(http, 0, 0x1c14);
  *(int *)(http + 0x1a30) = -1;
  *(int *)(http + 0x1a34) = -1;
  *(Params *)(http + 0x1004) = *params;
  if (!(*(void **)(http + 0x19cc) = alloc(target_0224f4b8, 0xb68))) {
    *(int *)(http + 0x1020) = 1;
    return 1;
  }
  if (!(*(void **)(http + 0x19d0) = alloc(target_0224f4d0, 0x5ea))) {
    *(int *)(http + 0x1020) = 1;
    return 1;
  }
  if (!target_02211d64(http, http + 0x1a08, *(int *)(http + 0x100c))) {
    *(int *)(http + 0x1020) = 1;
    return 1;
  }
  if (!target_02211ea4(http, params->words[0])) {
    *(int *)(http + 0x1020) = 1;
    return 1;
  }
  if (!(*(int *)(http + 0x1020) = WriteBasicHeader(http)))
    http[0x1000] = 255;
  return *(int *)(http + 0x1020);
}
