/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadNetworkProfile ov030_0223c9fc_usa_LoadNetworkProfile
#define memcmp target_020a8d1c
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;
struct Record {
  u8 data[240];
};
extern "C" {
extern u8 *target_022557a8, target_0224ee94[];
extern u64 target_0224f13c[];
void MemFill32_0209561c(void *, int, int);
void MemCopyAsm(void *, void *, int);
int memcmp(void *, void *, int);
void target_02214714(int, void *);
int target_022146d0(void *);
void target_0223ced8(int);
}
extern "C" void LoadNetworkProfile(int index) {
  u8 *base = target_022557a8, *slot = base + index * 256;
  *(Record *)(base + 0x400) = *(Record *)slot;
  base[0x4f4] = index;
  if (memcmp(slot + 0xc0, target_0224ee94, 4))
    target_022557a8[0x4f5] = 0;
  else
    target_022557a8[0x4f5] = 1;
  if (memcmp(slot + 0xc8, target_0224ee94, 4) ||
      memcmp(slot + 0xcc, target_0224ee94, 4))
    target_022557a8[0x4f6] = 0;
  else
    target_022557a8[0x4f6] = 1;
  target_02214714(slot[0xd0], target_022557a8 + 0x4f0);
}
