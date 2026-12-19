/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadNetworkProfile ov030_0223c9fc_usa_LoadNetworkProfile
#define LoadNetworkProfile_data_0224ee94 target_0224ee94
#define memcmp target_020a8d1c
#define DWCi_BACKUPlConvMaskAddr target_02214714
#define FormatDecimalWidth_data_0224f13c target_0224f13c
#define MI_CpuFill8 target_0209561c
#define MemCopyAsm target_020956d8
#define DWCi_BACKUPlConvMaskCidr target_022146d0
#define setting_write target_0223ced8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;
struct Record {
  u8 data[240];
};
extern "C" {
extern u8 *target_022557a8, LoadNetworkProfile_data_0224ee94[];
extern u64 FormatDecimalWidth_data_0224f13c[];
void MI_CpuFill8(void *, int, int);
void MemCopyAsm(void *, void *, int);
int memcmp(void *, void *, int);
void DWCi_BACKUPlConvMaskAddr(int, void *);
int DWCi_BACKUPlConvMaskCidr(void *);
void setting_write(int);
}
extern "C" void LoadNetworkProfile(int index) {
  u8 *base = target_022557a8, *slot = base + index * 256;
  *(Record *)(base + 0x400) = *(Record *)slot;
  base[0x4f4] = index;
  if (memcmp(slot + 0xc0, LoadNetworkProfile_data_0224ee94, 4))
    target_022557a8[0x4f5] = 0;
  else
    target_022557a8[0x4f5] = 1;
  if (memcmp(slot + 0xc8, LoadNetworkProfile_data_0224ee94, 4) ||
      memcmp(slot + 0xcc, LoadNetworkProfile_data_0224ee94, 4))
    target_022557a8[0x4f6] = 0;
  else
    target_022557a8[0x4f6] = 1;
  DWCi_BACKUPlConvMaskAddr(slot[0xd0], target_022557a8 + 0x4f0);
}
