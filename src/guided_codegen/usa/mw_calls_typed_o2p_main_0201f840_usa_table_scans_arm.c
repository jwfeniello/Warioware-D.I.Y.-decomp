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
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_ReadChannelStateFlag_arg0 {
  u8 padding_0[9153];
  u8 field_23c1;
};
struct Data_RequestChannelState_arg0 {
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

s32 GetTouchPanelStatus(void);
s32 WM_StartScan(M2C_UNK *, struct Data_WM_StartScan_arg1 *);
u16 WM_GetDispersionScanPeriod(void);
u8 ReadChannelStateFlag(struct Data_ReadChannelStateFlag_arg0 *);
void MemCopyWrapper(s32);
void RequestChannelState(struct Data_RequestChannelState_arg0 *, s32);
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
