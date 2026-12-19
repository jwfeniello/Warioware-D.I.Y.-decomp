/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AccessPointCreate ov030_0220c300_usa_AccessPointCreate
#define FillWords_02095524 target_02095524
#define DWCi_BM_GetApInfo target_0221434c
/* NAMES END */
typedef unsigned char u8;
typedef u8 *(*Alloc)(int, int);
struct Params {
  Alloc alloc;
  void *release;
  u8 channel, system, mode, kind;
};
struct Flags {
  unsigned char mode : 4, kind : 2, high : 2;
};
extern "C" u8 *target_02252720[5];
extern "C" void FillWords_02095524(int, void *, int), DWCi_BM_GetApInfo(),
    target_0220c894();
extern "C" u8 *target_0220c7f0(int, int);
extern "C" int target_02084af0(void *, int);
extern "C" int AccessPointCreate(Params *p) {
  target_02252720[3] = p->alloc(1, 0x24);
  FillWords_02095524(0, target_02252720[3], 0x24);
  u8 *work = target_02252720[3];
  *(Alloc *)work = p->alloc;
  *(void **)(work + 4) = p->release;
  work[9] = 1;
  work[0x16] = 1;
  work[8] = 1;
  target_02252720[4] = target_0220c7f0(16, 0xd18);
  target_02252720[0] = target_0220c7f0(2, 0x2300);
  target_02252720[1] = target_0220c7f0(4, 0x58);
  target_02252720[2] = target_0220c7f0(8, 12);
  FillWords_02095524(0, target_02252720[4], 0xd18);
  FillWords_02095524(0, target_02252720[0], 0x2300);
  FillWords_02095524(0, target_02252720[1], 0x58);
  FillWords_02095524(0, target_02252720[2], 12);
  u8 *state = target_02252720[4];
  state[0xd0a] = p->channel;
  state[0xd0b] = (state[0xd0b] & ~3) | (p->system & 3);
  u8 *config = target_02252720[2];
  *(Alloc *)config = p->alloc;
  *(void **)(config + 4) = p->release;
  *(int *)(config + 8) = 0;
  ((Flags *)(state + 0xd0c))->mode = p->mode;
  ((Flags *)(state + 0xd0c))->kind = p->kind;
  DWCi_BM_GetApInfo();
  int res = target_02084af0(target_02252720[0], 0x2300);
  if (res == 1 || res > 4) {
    target_0220c894();
    return 0;
  }
  return 1;
}
