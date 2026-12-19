/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveNetworkProfile ov030_0223cadc_usa_SaveNetworkProfile
#define MI_CpuFill8 target_0209561c
#define MemCopyAsm target_020956d8
#define DWCi_BACKUPlConvMaskCidr target_022146d0
#define setting_write target_0223ced8
#define LoadNetworkProfile_data_0224ee94 target_0224ee94
#define FormatDecimalWidth_data_0224f13c target_0224f13c
#define memcmp target_020a8d1c
#define DWCi_BACKUPlConvMaskAddr target_02214714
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
extern "C" void SaveNetworkProfile() {
  u8 *base = target_022557a8, *edit = base + 0x400,
     *slot = base + edit[0xf4] * 256;
  *(Record *)slot = *(Record *)edit;
  if (edit[0xf5]) {
    MI_CpuFill8(slot + 0xc0, 0, 4);
    MI_CpuFill8(slot + 0xc4, 0, 4);
    slot[0xd0] = 0;
  } else {
    MemCopyAsm(edit + 0xc0, slot + 0xc0, 4);
    MemCopyAsm(edit + 0xc4, slot + 0xc4, 4);
    slot[0xd0] = DWCi_BACKUPlConvMaskCidr(edit + 0xf0);
  }
  if (edit[0xf6])
    MI_CpuFill8(slot + 0xc8, 0, 8);
  else
    MemCopyAsm(edit + 0xc8, slot + 0xc8, 8);
  setting_write(edit[0xf4]);
}
