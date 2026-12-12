/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowDescriptionBalloon ov019_021f8fe4_usa_loadtypes
#define SetControlVisibility target_0200ea20_a2
#define SetEntryAnimation target_02011960_a3
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef unsigned short ushort;
typedef int bool;
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov019_021f8fe4_arg0 {
    u8 padding_0[71900];
    u16 field_118dc;
    u16 field_118de;
    u8 padding_118e0[220];
    u32 field_119bc;
    u8 padding_119c0[580];
    u32 field_11c04;
};
extern u8 target_022089d0[];
extern void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);

void ShowDescriptionBalloon(struct Data_func_ov019_021f8fe4_arg0 *arg0,short arg1,short arg2,int arg3)

{
  s32 uVar1;
  
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_0 + 0x118c8),1);
  SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)(arg0->padding_0 + 0x118c8),0,arg3);
  uVar1 = arg1 + (*(int *)(&(*(u8 *)target_022089d0) + arg3 * 4) / 2);
  arg0->field_118dc = uVar1;
  arg0->field_118de = arg2;
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *)(arg0->padding_119c0 + 0x150),1);
  SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)(arg0->padding_119c0 + 0x150),0,arg3);
  *(ushort *)(arg0->padding_119c0 + 0x164) = uVar1;
  *(short *)(arg0->padding_119c0 + 0x166) = arg2 + -0xc0;
  arg0->field_119bc = 0;
  arg0->field_11c04 = 0;
  return;
}

