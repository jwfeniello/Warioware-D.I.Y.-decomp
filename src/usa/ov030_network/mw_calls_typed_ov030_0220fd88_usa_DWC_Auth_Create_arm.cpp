/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MI_CpuFill8 target_0209561c
#define str_ALLOC_DWCauth target_0224f29c
#define DWCi_Auth_StartThread target_0220feac
#define DWCi_Auth_Start target_02210150
/* NAMES END */
typedef unsigned char u8;
typedef u8 *(*Alloc)(const char *, int);
struct Params {
  int words[18];
};
struct Global {
  int state, flag;
  u8 *work;
};
extern "C" Global target_02252744;
extern "C" char str_ALLOC_DWCauth[];
extern "C" void MI_CpuFill8(void *, int, int), DWCi_Auth_StartThread();
extern "C" int DWCi_Auth_Start(int);
extern "C" int ov030_0220fd88_usa_DWC_Auth_Create(Params *params, void *arg) {
  Alloc alloc = (Alloc)params->words[16];
  if (target_02252744.work)
    return 2;
  if (!(target_02252744.work = alloc(str_ALLOC_DWCauth, 0x13f4)))
    return 2;
  MI_CpuFill8(target_02252744.work, 0, 0x13f4);
  *(void **)(target_02252744.work + 0x1314) = arg;
  target_02252744.state = 0;
  MI_CpuFill8(target_02252744.work + 0x1008, 0, 0x1c4);
  *(int *)(target_02252744.work + 0x1008) = 0x4e84;
  *(Params *)(target_02252744.work + 0x11cc) = *params;
  *(short *)(target_02252744.work + 0x11fe) = 0;
  target_02252744.work[0x120b] = 0;
  *(int *)(target_02252744.work + 0x1004) = DWCi_Auth_Start(1);
  if (*(int *)(target_02252744.work + 0x1004))
    return *(int *)(target_02252744.work + 0x1004);
  target_02252744.flag = 0;
  DWCi_Auth_StartThread();
  return 0;
}
