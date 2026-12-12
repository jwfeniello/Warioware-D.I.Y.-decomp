/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferRecordEntryPreview ov005_022021d4_usa_ghidra_dwarf_records_proto_relocated
#define NormalizeTransferMode target_0220247c_a1
#define OpenRecordEntry target_0202bff0_a5
#define gSaveManager target_021a2d24
#define LayoutKeyboardTextControls target_020422a8_a2
#define SetTransferSelectionPreview target_02201e48_a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
struct Data_LayoutKeyboardTextControls_arg0 {
    u8 padding_0[456];
    u32 field_1c8;
    u8 padding_1cc[84];
    u32 field_220;
    u32 field_224;
    u8 padding_228[4];
    u32 field_22c;
    u32 field_230;
};
struct Data_func_ov005_02201e48_arg0 {
    u8 padding_0[9556];
    u32 field_2554;
    u8 padding_2558[133432];
    u32 field_22e90;
    u32 field_22e94;
    u8 padding_22e98[24441];
    u8 field_28e11;
    u8 padding_28e12[26];
    u32 field_28e2c;
    u8 padding_28e30[12];
    u32 field_28e3c;
};
struct Data_func_ov005_022021d4_arg0 {
    u8 padding_0[9553];
    u8 field_2551;
    u8 padding_2552[166];
    u32 field_25f8;
    u8 padding_25fc[157716];
    u8 field_28e10;
    u8 padding_28e11[1];
    u8 field_28e12;
    u8 padding_28e13[1];
    u32 field_28e14;
    u32 field_28e18;
    u32 field_28e1c;
    u32 field_28e20;
    u32 field_28e24;
    u32 field_28e28;
};
extern s32 OpenRecordEntry(u32 *, s32, s32, s32, s32);
extern s32 NormalizeTransferMode(s32);
extern u8 gSaveManager[];
extern u8 target_021a5d24[];
extern void LayoutKeyboardTextControls(struct Data_LayoutKeyboardTextControls_arg0 *, s32);
extern void SetTransferSelectionPreview(struct Data_func_ov005_02201e48_arg0 *, s32, s32, u32);

void OpenTransferRecordEntryPreview(struct Data_func_ov005_022021d4_arg0 *arg0,int arg1,int arg2,uint arg3)

{
  int iVar1;
  uint arg4;
  
  if (arg0->field_28e10 != '\0') {
    arg0->field_28e20 = arg1;
    arg0->field_28e24 = arg2;
    arg0->field_28e28 = arg0->field_28e1c;
    arg0->field_28e12 = '\0';
    return;
  }
  iVar1 = NormalizeTransferMode(arg1);
  LayoutKeyboardTextControls((struct Data_LayoutKeyboardTextControls_arg0 *)(arg0->padding_25fc + 0x205e0),iVar1);
  SetTransferSelectionPreview((struct Data_func_ov005_02201e48_arg0 *)arg0,1,0,arg3);
  arg0->field_28e14 = arg1;
  arg0->field_28e18 = arg2;
  arg0->field_28e1c = arg3;
  arg0->field_28e12 = '\0';
  arg4 = arg0->field_28e18;
  iVar1 = NormalizeTransferMode(arg0->field_28e14);
  iVar1 = OpenRecordEntry((uint *)((u32)gSaveManager),((u32)target_021a5d24),iVar1,0,arg4);
  if (iVar1 == 0) {
    return;
  }
  arg0->field_28e10 = '\x01';
  arg0->field_2551 = '\0';
  arg0->field_25f8 = 0x14;
  return;
}

