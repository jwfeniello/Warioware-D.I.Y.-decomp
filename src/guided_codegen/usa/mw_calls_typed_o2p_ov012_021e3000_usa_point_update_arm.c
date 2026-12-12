/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartControlSpriteAnimation ov012_021e3000_usa_point_update
#define SetSpriteAnimationIndex target_0200aa2c_a2
#define MoveWidgetToAbsolutePositionAlt target_0200f084_a5
#define RestartControlAnimation target_0200f274_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef int bool;

struct Data_SetSpriteAnimationIndex_arg0_field1c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_SetSpriteAnimationIndex_arg0_field24 {
    u8 padding_0[4];
    u16 field_4;
};
struct Data_SetSpriteAnimationIndex_arg0_field3c {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_SetSpriteAnimationIndex_arg0_field54_fieldc {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_SetSpriteAnimationIndex_arg0_field54 {
    u8 padding_0[12];
    struct Data_SetSpriteAnimationIndex_arg0_field54_fieldc * field_c;
};
struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[28];
    struct Data_SetSpriteAnimationIndex_arg0_field1c * field_1c;
    u8 padding_20[4];
    struct Data_SetSpriteAnimationIndex_arg0_field24 * field_24;
    u8 padding_28[4];
    u32 field_2c;
    u8 padding_30[12];
    struct Data_SetSpriteAnimationIndex_arg0_field3c * field_3c;
    u8 padding_40[16];
    u32 field_50;
    struct Data_SetSpriteAnimationIndex_arg0_field54 * field_54;
    u32 field_58;
    u8 padding_5c[28];
    s16 field_78;
};
struct Data_MoveWidgetToAbsolutePositionAlt_arg0 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[12];
    u32 field_24;
    u32 field_28;
    u8 padding_2c[8];
    u16 field_34;
    u8 padding_36[2];
    s16 field_38;
    s16 field_3a;
    u16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[7];
    u32 field_48;
};
struct Data_RestartControlAnimation_arg0 {
    u8 padding_0[36];
    u32 field_24;
    u32 field_28;
    u8 padding_2c[8];
    u16 field_34;
    u8 padding_36[2];
    u16 field_38;
    u16 field_3a;
    u16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[7];
    u32 field_48;
};
struct Data_func_ov012_021e3000_arg0_field18e20 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov012_021e3000_arg0_field1aa48 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov012_021e3000_arg0 {
    u8 padding_0[99124];
    u32 field_18334;
    u8 padding_18338[104];
    u32 field_183a0;
    u32 field_183a4;
    u8 padding_183a8[2472];
    s16 field_18d50;
    s16 field_18d52;
    u8 padding_18d54[32];
    s16 field_18d74;
    s16 field_18d76;
    u8 padding_18d78[12];
    u32 field_18d84;
    u8 padding_18d88[152];
    struct Data_func_ov012_021e3000_arg0_field18e20 * field_18e20;
    u8 padding_18e24[12];
    u32 field_18e30;
    u8 padding_18e34[72];
    s16 field_18e7c;
    u8 padding_18e7e[6906];
    s16 field_1a978;
    s16 field_1a97a;
    u8 padding_1a97c[32];
    s16 field_1a99c;
    s16 field_1a99e;
    u8 padding_1a9a0[12];
    u32 field_1a9ac;
    u8 padding_1a9b0[152];
    struct Data_func_ov012_021e3000_arg0_field1aa48 * field_1aa48;
    u8 padding_1aa4c[12];
    u32 field_1aa58;
    u8 padding_1aa5c[72];
    s16 field_1aaa4;
};
extern u8 target_021ecd00[];
extern void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
extern void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
extern void RestartControlAnimation(struct Data_RestartControlAnimation_arg0 *, u16);

void RestartControlSpriteAnimation(struct Data_func_ov012_021e3000_arg0 *arg0)

{
  int iVar1;
  
  SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *)(arg0->padding_18d88 + 0x7c),0xca);
  MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *)(arg0->padding_183a8 + 0x994),200,0x68,0x3c,'\x01');
  SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *)(arg0->padding_1a9b0 + 0x7c),0xca);
  MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *)(arg0->padding_18e7e + 0x1ae6),200,0x68,0x3c,'\x01');
  RestartControlAnimation((struct Data_RestartControlAnimation_arg0 *)(arg0->padding_0 + 0x182ec),0x3c);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021ecd00+0x210));
      point.y = ((*(s32 *)(target_021ecd00+0x214))) - 0x70;
      *(struct Point *)&(arg0->field_183a0) = point;
  }
  return;
}
