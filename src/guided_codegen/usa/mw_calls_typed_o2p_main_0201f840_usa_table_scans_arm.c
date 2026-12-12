/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestChannelStateWithTouch main_0201f840_usa_table_scans
#define RequestChannelState target_0201ef74
#define MemCopyWrapper target_0201856c
#define GetTouchPanelStatus target_0209eabc
#define WM_StartScan target_0209f268
#define WM_GetDispersionScanPeriod target_0209ebfc
#define ReadChannelStateFlag target_0201ef4c
#define Wireless_HandleScanResult target_02020104
#define HasChannelEntries target_0201e46c
#define HasChannelRequest target_0201e4a8
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define SendWirelessCommand30 target_020a0a8c
#define GetChannelCurrentIndex target_0201e18c
#define SetChannelModeAndConfigure target_02019fe8
#define SetChannelActive target_0201a75c
#define MarkChannelPeerActive target_0201de24
#define ClearChannelPendingFlags target_0201eab0
#define ResetChannelEntry target_0201eb48
#define Wireless_HandleChannelEvent target_0201fc64
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
  return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) { return (u32)(((u64)a * b) >> 32); }
#define CLZ(value) __clz(value)

struct Data_SetChannelModeAndConfigure_arg0 {
  u8 padding_0[4];
  u8 field_4;
  u8 padding_5[3];
  u32 field_8;
};
struct Data_SetChannelActive_arg0 {
  u8 padding_0[4];
  u8 field_4;
  u8 padding_5[3];
  u32 field_8;
  u8 padding_c[412];
  u32 field_1a8;
  u8 padding_1ac[1792];
  u32 field_8ac;
  u8 padding_8b0[3176];
  u16 field_1518;
};
struct Data_MarkChannelPeerActive_arg0_field1750 {
  u8 padding_0[5400];
  u16 field_1518;
};
struct Data_MarkChannelPeerActive_arg0 {
  u8 padding_0[5968];
  struct Data_MarkChannelPeerActive_arg0_field1750 *field_1750;
};
struct Data_GetChannelCurrentIndex_arg0 {
  u8 padding_0[6088];
  u8 field_17c8;
};
struct Data_HasChannelEntries_arg0 {
  u8 padding_0[9084];
  u32 field_237c;
  u8 padding_2380[60];
  u8 field_23bc;
};
struct Data_HasChannelRequest_arg0 {
  u8 padding_0[9160];
  u32 field_23c8;
};
struct Data_ClearChannelPendingFlags_arg0 {
  u8 padding_0[9155];
  u8 field_23c3;
  u8 field_23c4;
  u8 field_23c5;
  u8 field_23c6;
};
struct Data_ResetChannelEntry_arg0_field1750 {
  u8 padding_0[4];
  u8 field_4;
  u8 padding_5[19];
  u32 field_18;
  u8 padding_1c[4];
  u32 field_20;
  u32 field_24;
  u8 padding_28[384];
  u32 field_1a8;
  u8 padding_1ac[1792];
  u32 field_8ac;
  u32 field_8b0;
  u8 padding_8b4[104];
  u32 field_91c;
  u32 field_920;
  u32 field_924;
  u32 field_928;
  u8 padding_92c[12];
  u32 field_938;
  u8 padding_93c[48];
  u32 field_96c;
  u32 field_970;
  u32 field_974;
  u32 field_978;
  u8 padding_97c[12];
  u32 field_988;
  u8 padding_98c[2952];
  u8 field_1514;
  u8 field_1515;
  u8 field_1516;
  u8 padding_1517[1];
  u16 field_1518;
  u8 field_151a;
  u8 padding_151b[1];
  u8 field_151c;
  u8 padding_151d[275];
  u32 field_1630;
  u8 padding_1634[224];
  u32 field_1714;
};
struct Data_ResetChannelEntry_arg0_field1a5c {
  u32 field_0;
  u16 field_4;
  u8 padding_6[2];
  u32 field_8;
  u16 field_c;
  u16 field_e;
  u16 field_10;
  u16 field_12;
  u16 field_14;
  u8 padding_16[2];
  u16 field_18;
  u8 padding_1a[24];
  u16 field_32;
  u16 field_34;
  u16 field_36;
};
struct Data_ResetChannelEntry_arg0 {
  u8 padding_0[5968];
  struct Data_ResetChannelEntry_arg0_field1750 *field_1750;
  u8 padding_1754[116];
  u8 field_17c8;
  u8 field_17c9;
  u8 padding_17ca[658];
  struct Data_ResetChannelEntry_arg0_field1a5c *field_1a5c;
  u8 field_1a60;
  u8 field_1a61;
  u8 field_1a62;
  u8 padding_1a63[225];
  u8 field_1b44;
  u8 field_1b45;
  u8 field_1b46;
  u8 field_1b47;
  u16 field_1b48;
  u16 field_1b4a;
  u8 field_1b4c;
  u8 padding_1b4d[323];
  u8 field_1c90;
  u8 field_1c91;
  u8 field_1c92;
  u8 padding_1c93[1839];
  u8 field_23c2;
};
struct Data_func_0201ebe0_arg0 {
  u8 padding_0[9084];
  u32 field_237c;
  u8 padding_2380[60];
  u8 field_23bc;
  u8 padding_23bd[2];
  u8 field_23bf;
  u8 padding_23c0[8];
  u32 field_23c8;
};
struct Data_func_0201edc4_arg0 {
  u8 padding_0[9160];
  u32 field_23c8;
  u32 field_23cc;
};
struct Data_func_0201ee1c_arg0_field1750 {
  u8 padding_0[4];
  u8 field_4;
  u8 padding_5[5675];
  u32 field_1630;
  u8 padding_1634[224];
  u32 field_1714;
};
struct Data_func_0201ee1c_arg0_field1a5c {
  u32 field_0;
  u16 field_4;
  u8 padding_6[2];
  u32 field_8;
  u16 field_c;
  u16 field_e;
  u16 field_10;
  u16 field_12;
  u16 field_14;
  u8 padding_16[2];
  u16 field_18;
  u8 padding_1a[24];
  u16 field_32;
  u16 field_34;
  u16 field_36;
};
struct Data_func_0201ee1c_arg0 {
  u8 padding_0[5968];
  struct Data_func_0201ee1c_arg0_field1750 *field_1750;
  u8 padding_1754[116];
  u8 field_17c8;
  u8 field_17c9;
  u8 padding_17ca[658];
  struct Data_func_0201ee1c_arg0_field1a5c *field_1a5c;
  u8 field_1a60;
  u8 field_1a61;
  u8 field_1a62;
  u8 padding_1a63[225];
  u8 field_1b44;
  u8 field_1b45;
  u8 field_1b46;
  u8 field_1b47;
  u16 field_1b48;
  u16 field_1b4a;
  u8 field_1b4c;
  u8 padding_1b4d[323];
  u8 field_1c90;
  u8 field_1c91;
  u8 field_1c92;
  u8 padding_1c93[1765];
  u32 field_2378;
  u32 field_237c;
  u8 padding_2380[56];
  u32 field_23b8;
  u8 field_23bc;
  u8 field_23bd;
  u8 field_23be;
  u8 padding_23bf[3];
  u8 field_23c2;
  u8 field_23c3;
  u8 field_23c4;
  u8 field_23c5;
  u8 field_23c6;
};
struct Data_ReadChannelStateFlag_arg0 {
  u8 padding_0[9153];
  u8 field_23c1;
};
struct Data_RequestChannelState_arg0 {
  u8 padding_0[9160];
  u32 field_23c8;
  u32 field_23cc;
};
struct Data_func_0201f020_arg0 {
  u8 padding_0[6088];
  u8 field_17c8;
  u8 field_17c9;
};
struct Data_func_0201f048_arg0_field1750 {
  u8 padding_0[4];
  u8 field_4;
  u8 padding_5[3];
  u32 field_8;
  u8 padding_c[412];
  u32 field_1a8;
  u8 padding_1ac[1792];
  u32 field_8ac;
  u8 padding_8b0[3176];
  u16 field_1518;
};
struct Data_func_0201f048_arg0 {
  u8 padding_0[5968];
  struct Data_func_0201f048_arg0_field1750 *field_1750;
  u8 padding_1754[116];
  u8 field_17c8;
  u8 padding_17c9[664];
  u8 field_1a61;
  u8 padding_1a62[2401];
  u8 field_23c3;
};
struct Data_func_0201f3d4_arg0 {
  u8 padding_0[9160];
  u32 field_23c8;
  u32 field_23cc;
};
struct Data_RequestChannelStateWithTouch_arg0_field1c74 {
  u32 field_0;
  u16 field_4;
  u16 field_6;
  u8 field_8;
  u8 field_9;
  u8 field_a;
  u8 field_b;
  u8 field_c;
  u8 field_d;
};
struct Data_RequestChannelStateWithTouch_arg0 {
  u8 padding_0[7216];
  u32 field_1c30;
  u8 padding_1c34[64];
  struct Data_RequestChannelStateWithTouch_arg0_field1c74 *field_1c74;
  u8 padding_1c78[1865];
  u8 field_23c1;
  u8 padding_23c2[6];
  u32 field_23c8;
  u32 field_23cc;
};
struct Data_WM_StartScan_arg1 {
  u32 field_0;
  u16 field_4;
  u16 field_6;
  u8 field_8;
  u8 field_9;
  u8 field_a;
  u8 field_b;
  u8 field_c;
  u8 field_d;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 HasChannelEntries(struct Data_HasChannelEntries_arg0 *);
s32 HasChannelRequest(struct Data_HasChannelRequest_arg0 *);
s32 DisableIrq(void);
s32 SetIrqDisableBit(s32);
s32 GetTouchPanelStatus(void);
s32 WM_StartScan(M2C_UNK *, struct Data_WM_StartScan_arg1 *);
s32 SendWirelessCommand30(void *, s16, s16, s16, u16);
u16 WM_GetDispersionScanPeriod(void);
u8 GetChannelCurrentIndex(struct Data_GetChannelCurrentIndex_arg0 *);
u8 ReadChannelStateFlag(struct Data_ReadChannelStateFlag_arg0 *);
void MemCopyWrapper(s32);
void SetChannelModeAndConfigure(struct Data_SetChannelModeAndConfigure_arg0 *, u8);
void SetChannelActive(struct Data_SetChannelActive_arg0 *, u8, s32);
void MarkChannelPeerActive(struct Data_MarkChannelPeerActive_arg0 *, u32);
void ClearChannelPendingFlags(struct Data_ClearChannelPendingFlags_arg0 *, s32);
void ResetChannelEntry(struct Data_ResetChannelEntry_arg0 *);
void RequestChannelState(struct Data_RequestChannelState_arg0 *, s32);
void Wireless_HandleChannelEvent(void *);
void Wireless_HandleScanResult(void *);

s32 RequestChannelStateWithTouch(struct Data_RequestChannelStateWithTouch_arg0 *arg0) {
  s32 temp_r0;
  struct Data_RequestChannelStateWithTouch_arg0_field1c74 *temp_lr;
  struct Data_RequestChannelStateWithTouch_arg0_field1c74 *temp_lr_2;
  struct Data_RequestChannelStateWithTouch_arg0_field1c74 *temp_r5;

  if (ReadChannelStateFlag((struct Data_ReadChannelStateFlag_arg0 *)arg0) != 0) {
    MemCopyWrapper(0x1F47);
  }
  temp_r0 = GetTouchPanelStatus();
  if (temp_r0 == 0x8000) {
    MemCopyWrapper(0x1F55);
    RequestChannelState((struct Data_RequestChannelState_arg0 *)arg0, 1);
    return 2;
  }
  if (temp_r0 == 0) {
    RequestChannelState((struct Data_RequestChannelState_arg0 *)arg0, 1);
    return 2;
  }
  {
    do {
      temp_lr = arg0->field_1c74;
      temp_lr->field_4 += 1;
      temp_lr_2 = arg0->field_1c74;
      if ((u32)temp_lr_2->field_4 > 0x10U) {
        temp_lr_2->field_4 = 1;
      }
      temp_r5 = arg0->field_1c74;
    } while (!(temp_r0 & (1 << (temp_r5->field_4 - 1))));
    temp_r5->field_6 = WM_GetDispersionScanPeriod();
    arg0->field_1c74->field_0 = arg0->field_1c30;
    arg0->field_23c1 = 1;
    if (WM_StartScan((s32 *)Wireless_HandleScanResult,
                        (struct Data_WM_StartScan_arg1 *)arg0->field_1c74) ==
        2) {
      return 1;
    }
    arg0->field_23c1 = 0;
    RequestChannelState((struct Data_RequestChannelState_arg0 *)arg0, 5);
    return 2;
  }
}
