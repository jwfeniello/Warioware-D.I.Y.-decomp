/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;
typedef u8 *(*Alloc)(const char *, int);
struct Params {
  int words[18];
};
struct Global {
  int state, flag;
  u8 *work;
};
extern "C" Global target_02252744;
extern "C" char target_0224f29c[];
extern "C" void MemFill32_0209561c(void *, int, int), target_0220feac();
extern "C" int target_02210150(int);
extern "C" int ov030_0220fd88_usa_DWC_Auth_Create(Params *params, void *arg) {
  Alloc alloc = (Alloc)params->words[16];
  if (target_02252744.work)
    return 2;
  if (!(target_02252744.work = alloc(target_0224f29c, 0x13f4)))
    return 2;
  MemFill32_0209561c(target_02252744.work, 0, 0x13f4);
  *(void **)(target_02252744.work + 0x1314) = arg;
  target_02252744.state = 0;
  MemFill32_0209561c(target_02252744.work + 0x1008, 0, 0x1c4);
  *(int *)(target_02252744.work + 0x1008) = 0x4e84;
  *(Params *)(target_02252744.work + 0x11cc) = *params;
  *(short *)(target_02252744.work + 0x11fe) = 0;
  target_02252744.work[0x120b] = 0;
  *(int *)(target_02252744.work + 0x1004) = target_02210150(1);
  if (*(int *)(target_02252744.work + 0x1004))
    return *(int *)(target_02252744.work + 0x1004);
  target_02252744.flag = 0;
  target_0220feac();
  return 0;
}
