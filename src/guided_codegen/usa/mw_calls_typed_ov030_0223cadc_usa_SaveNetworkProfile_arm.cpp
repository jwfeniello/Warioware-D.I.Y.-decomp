/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveNetworkProfile ov030_0223cadc_usa_SaveNetworkProfile
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
#define memcmp target_020a8d1c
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
extern "C" void SaveNetworkProfile() {
  u8 *base = target_022557a8, *edit = base + 0x400,
     *slot = base + edit[0xf4] * 256;
  *(Record *)slot = *(Record *)edit;
  if (edit[0xf5]) {
    MemFill32_0209561c(slot + 0xc0, 0, 4);
    MemFill32_0209561c(slot + 0xc4, 0, 4);
    slot[0xd0] = 0;
  } else {
    MemCopyAsm(edit + 0xc0, slot + 0xc0, 4);
    MemCopyAsm(edit + 0xc4, slot + 0xc4, 4);
    slot[0xd0] = target_022146d0(edit + 0xf0);
  }
  if (edit[0xf6])
    MemFill32_0209561c(slot + 0xc8, 0, 8);
  else
    MemCopyAsm(edit + 0xc8, slot + 0xc8, 8);
  target_0223ced8(edit[0xf4]);
}
