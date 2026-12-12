/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawFrameEditorObjectName ov017_021fe188_usa_shared_context
#define GetObjectNameString target_02031018
#define GetObjectAnimationByte16 target_02031458
#define GetMessageString target_0200c3cc
#define DrawSpriteText_020376c4 target_020376c4
#define IsObjectSlotUsed target_02030964
#define ObjectRulesReferenceValue target_02030b3c
#define GetObjectAnimationByte15 target_020310a4
#define CountObjectAnimations target_02031408
#define IsGlobalMode2Or4_021ff77c target_021ff77c
#define GetObjectAnimationCapacity target_02031200
#define GetObjectFrameTileCount target_0203127c
#define GetFreeObjectTileCount target_0203135c
#define _s32_div_f target_020b3f68
#define GetObjectAnimationByte target_02030fec
#define DestructGraphicsEditorPanel_021f6b84 target_021f6b84
#define DeletingDestructGraphicsEditorPanel_021f6fd0 target_021f6fd0
#define SetSpriteAnimationIndex target_0200aa2c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define ResetAnimationIfActive target_0200e460
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define SetEntryAnimation target_02011960
#define SetObjectAnimationControlsVisibility_021ff690 target_021ff690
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
  struct Data_SetSpriteAnimationIndex_arg0_field54_fieldc *field_c;
};
struct Data_SetSpriteAnimationIndex_arg0 {
  u8 padding_0[28];
  struct Data_SetSpriteAnimationIndex_arg0_field1c *field_1c;
  u8 padding_20[4];
  struct Data_SetSpriteAnimationIndex_arg0_field24 *field_24;
  u8 padding_28[4];
  u32 field_2c;
  u8 padding_30[12];
  struct Data_SetSpriteAnimationIndex_arg0_field3c *field_3c;
  u8 padding_40[16];
  u32 field_50;
  struct Data_SetSpriteAnimationIndex_arg0_field54 *field_54;
  u32 field_58;
  u8 padding_5c[28];
  s16 field_78;
};
struct Data_GetMessageString_result {
  u8 padding_0[1];
  s8 field_1;
  s8 field_2;
};
struct Data_StartWidgetMotion_arg0 {
  u8 padding_0[20];
  u16 field_14;
  u16 field_16;
  u8 padding_18[8];
  u32 field_20;
  u32 field_24;
  u32 field_28;
};
struct Data_UpdateAnimationTimer_arg0 {
  u32 field_0;
  u32 field_4;
  u8 padding_8[8];
  u16 field_10;
  u8 padding_12[6];
  u16 field_18;
  u8 padding_1a[2];
  u8 field_1c;
  u8 padding_1d[7];
  u32 field_24;
};
struct Data_ResetAnimationIfActive_arg0 {
  u8 padding_0[36];
  s32 field_24;
  u32 field_28;
  u8 field_2c;
  u8 padding_2d[1];
  u16 field_2e;
  u32 field_30;
  s16 field_34;
  u16 field_36;
  u16 field_38;
  u16 field_3a;
  s16 field_3c;
  u16 field_3e;
  u8 field_40;
  u8 padding_41[3];
  u16 *field_44;
  u32 field_48;
};
struct Data_SetWidgetPosition_arg0 {
  u8 padding_0[56];
  u16 field_38;
  u16 field_3a;
};
struct Data_SetControlVisibility_arg0 {
  u8 padding_0[32];
  u8 field_20;
  u8 field_21;
};
struct Data_MoveControlToControl_arg1 {
  u8 padding_0[20];
  s16 field_14;
  s16 field_16;
  u8 padding_18[32];
  s16 field_38;
  s16 field_3a;
};
struct Data_MoveControlToControl_arg0 {
  u8 padding_0[20];
  u16 field_14;
  u16 field_16;
  u8 padding_18[32];
  u16 field_38;
  u16 field_3a;
  u8 padding_3c[12];
  u32 field_48;
};
struct Data_SetEntryAnimation_arg0_fielde4 {
  u16 field_0;
  u8 padding_2[2];
  u32 field_4;
};
struct Data_SetEntryAnimation_arg0 {
  u8 padding_0[4];
  u32 field_4;
  u8 padding_8[220];
  struct Data_SetEntryAnimation_arg0_fielde4 *field_e4;
  u8 padding_e8[12];
  u32 field_f4;
  u8 padding_f8[72];
  s16 field_140;
  u8 padding_142[44];
  s16 field_16e;
};
struct Data_DrawSpriteText_020376c4_arg0 {
  u8 padding_0[200];
  u16 field_c8;
  u8 padding_ca[22];
  u16 *field_e0;
  u32 field_e4;
  u8 padding_e8[48];
  u32 field_118;
  u8 padding_11c[72];
  u16 field_164;
  u8 padding_166[6];
  s16 field_16c;
};
struct Data_func_ov017_021f6b84_arg0_field38 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_field19c {
  u8 padding_0[36];
  u32 field_24;
  u8 padding_28[32];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_field2678 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_field35b0 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_field6768 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_field7f40 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_field8a28 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_field8f50 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_field98c8 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_field9b10 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_field9ec8 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_fielda280 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_fielda918 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_fieldafb0 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_fieldc3b8 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_fieldf030 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_fieldf8b4 {
  u8 padding_0[36];
  u32 field_24;
  u8 padding_28[32];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0_fieldfbd8 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6b84_arg0 {
  u32 field_0;
  u8 padding_4[52];
  struct Data_func_ov017_021f6b84_arg0_field38 *field_38;
  u8 padding_3c[212];
  u32 field_110;
  u32 field_114;
  u8 padding_118[132];
  struct Data_func_ov017_021f6b84_arg0_field19c *field_19c;
  u8 padding_1a0[3388];
  u32 field_edc;
  u8 padding_ee0[5212];
  u32 field_233c;
  u32 field_2340;
  u8 padding_2344[32];
  u32 field_2364;
  u32 field_2368;
  u8 padding_236c[32];
  u32 field_238c;
  u32 field_2390;
  u8 padding_2394[308];
  u32 field_24c8;
  u32 field_24cc;
  u8 padding_24d0[8];
  u32 field_24d8;
  u32 field_24dc;
  u8 padding_24e0[192];
  u32 field_25a0;
  u32 field_25a4;
  u8 padding_25a8[32];
  u32 field_25c8;
  u32 field_25cc;
  u8 padding_25d0[32];
  u32 field_25f0;
  u32 field_25f4;
  u8 padding_25f8[12];
  u32 field_2604;
  u32 field_2608;
  u8 padding_260c[12];
  u32 field_2618;
  u32 field_261c;
  u8 padding_2620[12];
  u32 field_262c;
  u32 field_2630;
  u8 padding_2634[12];
  u32 field_2640;
  u32 field_2644;
  u8 padding_2648[12];
  u32 field_2654;
  u32 field_2658;
  u8 padding_265c[12];
  u32 *field_2668;
  u8 padding_266c[4];
  u32 *field_2670;
  u8 padding_2674[4];
  struct Data_func_ov017_021f6b84_arg0_field2678 *field_2678;
  u8 padding_267c[196];
  u32 field_2740;
  u32 field_2744;
  u8 padding_2748[3688];
  struct Data_func_ov017_021f6b84_arg0_field35b0 *field_35b0;
  u8 padding_35b4[196];
  u32 field_3678;
  u32 field_367c;
  u8 padding_3680[12520];
  struct Data_func_ov017_021f6b84_arg0_field6768 *field_6768;
  u8 padding_676c[196];
  u32 field_6830;
  u32 field_6834;
  u8 padding_6838[5896];
  struct Data_func_ov017_021f6b84_arg0_field7f40 *field_7f40;
  u8 padding_7f44[196];
  u32 field_8008;
  u32 field_800c;
  u8 padding_8010[2584];
  struct Data_func_ov017_021f6b84_arg0_field8a28 *field_8a28;
  u8 padding_8a2c[196];
  u32 field_8af0;
  u32 field_8af4;
  u8 padding_8af8[1112];
  struct Data_func_ov017_021f6b84_arg0_field8f50 *field_8f50;
  u8 padding_8f54[196];
  u32 field_9018;
  u32 field_901c;
  u8 padding_9020[2216];
  struct Data_func_ov017_021f6b84_arg0_field98c8 *field_98c8;
  u8 padding_98cc[196];
  u32 field_9990;
  u32 field_9994;
  u8 padding_9998[376];
  struct Data_func_ov017_021f6b84_arg0_field9b10 *field_9b10;
  u8 padding_9b14[196];
  u32 field_9bd8;
  u32 field_9bdc;
  u8 padding_9be0[744];
  struct Data_func_ov017_021f6b84_arg0_field9ec8 *field_9ec8;
  u8 padding_9ecc[196];
  u32 field_9f90;
  u32 field_9f94;
  u8 padding_9f98[744];
  struct Data_func_ov017_021f6b84_arg0_fielda280 *field_a280;
  u8 padding_a284[196];
  u32 field_a348;
  u32 field_a34c;
  u8 padding_a350[1480];
  struct Data_func_ov017_021f6b84_arg0_fielda918 *field_a918;
  u8 padding_a91c[196];
  u32 field_a9e0;
  u32 field_a9e4;
  u8 padding_a9e8[1480];
  struct Data_func_ov017_021f6b84_arg0_fieldafb0 *field_afb0;
  u8 padding_afb4[196];
  u32 field_b078;
  u32 field_b07c;
  u8 padding_b080[4920];
  struct Data_func_ov017_021f6b84_arg0_fieldc3b8 *field_c3b8;
  u8 padding_c3bc[196];
  u32 field_c480;
  u32 field_c484;
  u8 padding_c488[11176];
  struct Data_func_ov017_021f6b84_arg0_fieldf030 *field_f030;
  u8 padding_f034[196];
  u32 field_f0f8;
  u32 field_f0fc;
  u8 padding_f100[744];
  u32 field_f3e8;
  u8 padding_f3ec[1072];
  u32 field_f81c;
  u32 field_f820;
  u8 padding_f824[116];
  u32 *field_f898;
  u8 padding_f89c[24];
  struct Data_func_ov017_021f6b84_arg0_fieldf8b4 *field_f8b4;
  u8 padding_f8b8[228];
  u32 field_f99c;
  u32 field_f9a0;
  u8 padding_f9a4[536];
  u32 field_fbbc;
  u8 padding_fbc0[24];
  struct Data_func_ov017_021f6b84_arg0_fieldfbd8 *field_fbd8;
  u8 padding_fbdc[212];
  u32 field_fcb0;
  u32 field_fcb4;
  u8 padding_fcb8[8];
  u32 field_fcc0;
  u32 field_fcc4;
  u8 padding_fcc8[32];
  u32 field_fce8;
  u32 field_fcec;
  u8 padding_fcf0[46400];
  u32 field_1b230;
};
struct Data_func_ov017_021f6fd0_arg0_field38 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_field19c {
  u8 padding_0[36];
  u32 field_24;
  u8 padding_28[32];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_field2678 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_field35b0 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_field6768 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_field7f40 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_field8a28 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_field8f50 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_field98c8 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_field9b10 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_field9ec8 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_fielda280 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_fielda918 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_fieldafb0 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_fieldc3b8 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_fieldf030 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_fieldf8b4 {
  u8 padding_0[36];
  u32 field_24;
  u8 padding_28[32];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0_fieldfbd8 {
  u8 padding_0[72];
  u32 field_48;
};
struct Data_func_ov017_021f6fd0_arg0 {
  u32 field_0;
  u8 padding_4[52];
  struct Data_func_ov017_021f6fd0_arg0_field38 *field_38;
  u8 padding_3c[212];
  u32 field_110;
  u32 field_114;
  u8 padding_118[132];
  struct Data_func_ov017_021f6fd0_arg0_field19c *field_19c;
  u8 padding_1a0[3388];
  u32 field_edc;
  u8 padding_ee0[5212];
  u32 field_233c;
  u32 field_2340;
  u8 padding_2344[32];
  u32 field_2364;
  u32 field_2368;
  u8 padding_236c[32];
  u32 field_238c;
  u32 field_2390;
  u8 padding_2394[308];
  u32 field_24c8;
  u32 field_24cc;
  u8 padding_24d0[8];
  u32 field_24d8;
  u32 field_24dc;
  u8 padding_24e0[192];
  u32 field_25a0;
  u32 field_25a4;
  u8 padding_25a8[32];
  u32 field_25c8;
  u32 field_25cc;
  u8 padding_25d0[32];
  u32 field_25f0;
  u32 field_25f4;
  u8 padding_25f8[12];
  u32 field_2604;
  u32 field_2608;
  u8 padding_260c[12];
  u32 field_2618;
  u32 field_261c;
  u8 padding_2620[12];
  u32 field_262c;
  u32 field_2630;
  u8 padding_2634[12];
  u32 field_2640;
  u32 field_2644;
  u8 padding_2648[12];
  u32 field_2654;
  u32 field_2658;
  u8 padding_265c[12];
  u32 *field_2668;
  u8 padding_266c[4];
  u32 *field_2670;
  u8 padding_2674[4];
  struct Data_func_ov017_021f6fd0_arg0_field2678 *field_2678;
  u8 padding_267c[196];
  u32 field_2740;
  u32 field_2744;
  u8 padding_2748[3688];
  struct Data_func_ov017_021f6fd0_arg0_field35b0 *field_35b0;
  u8 padding_35b4[196];
  u32 field_3678;
  u32 field_367c;
  u8 padding_3680[12520];
  struct Data_func_ov017_021f6fd0_arg0_field6768 *field_6768;
  u8 padding_676c[196];
  u32 field_6830;
  u32 field_6834;
  u8 padding_6838[5896];
  struct Data_func_ov017_021f6fd0_arg0_field7f40 *field_7f40;
  u8 padding_7f44[196];
  u32 field_8008;
  u32 field_800c;
  u8 padding_8010[2584];
  struct Data_func_ov017_021f6fd0_arg0_field8a28 *field_8a28;
  u8 padding_8a2c[196];
  u32 field_8af0;
  u32 field_8af4;
  u8 padding_8af8[1112];
  struct Data_func_ov017_021f6fd0_arg0_field8f50 *field_8f50;
  u8 padding_8f54[196];
  u32 field_9018;
  u32 field_901c;
  u8 padding_9020[2216];
  struct Data_func_ov017_021f6fd0_arg0_field98c8 *field_98c8;
  u8 padding_98cc[196];
  u32 field_9990;
  u32 field_9994;
  u8 padding_9998[376];
  struct Data_func_ov017_021f6fd0_arg0_field9b10 *field_9b10;
  u8 padding_9b14[196];
  u32 field_9bd8;
  u32 field_9bdc;
  u8 padding_9be0[744];
  struct Data_func_ov017_021f6fd0_arg0_field9ec8 *field_9ec8;
  u8 padding_9ecc[196];
  u32 field_9f90;
  u32 field_9f94;
  u8 padding_9f98[744];
  struct Data_func_ov017_021f6fd0_arg0_fielda280 *field_a280;
  u8 padding_a284[196];
  u32 field_a348;
  u32 field_a34c;
  u8 padding_a350[1480];
  struct Data_func_ov017_021f6fd0_arg0_fielda918 *field_a918;
  u8 padding_a91c[196];
  u32 field_a9e0;
  u32 field_a9e4;
  u8 padding_a9e8[1480];
  struct Data_func_ov017_021f6fd0_arg0_fieldafb0 *field_afb0;
  u8 padding_afb4[196];
  u32 field_b078;
  u32 field_b07c;
  u8 padding_b080[4920];
  struct Data_func_ov017_021f6fd0_arg0_fieldc3b8 *field_c3b8;
  u8 padding_c3bc[196];
  u32 field_c480;
  u32 field_c484;
  u8 padding_c488[11176];
  struct Data_func_ov017_021f6fd0_arg0_fieldf030 *field_f030;
  u8 padding_f034[196];
  u32 field_f0f8;
  u32 field_f0fc;
  u8 padding_f100[744];
  u32 field_f3e8;
  u8 padding_f3ec[1072];
  u32 field_f81c;
  u32 field_f820;
  u8 padding_f824[116];
  u32 *field_f898;
  u8 padding_f89c[24];
  struct Data_func_ov017_021f6fd0_arg0_fieldf8b4 *field_f8b4;
  u8 padding_f8b8[228];
  u32 field_f99c;
  u32 field_f9a0;
  u8 padding_f9a4[536];
  u32 field_fbbc;
  u8 padding_fbc0[24];
  struct Data_func_ov017_021f6fd0_arg0_fieldfbd8 *field_fbd8;
  u8 padding_fbdc[212];
  u32 field_fcb0;
  u32 field_fcb4;
  u8 padding_fcb8[8];
  u32 field_fcc0;
  u32 field_fcc4;
  u8 padding_fcc8[32];
  u32 field_fce8;
  u32 field_fcec;
  u8 padding_fcf0[46400];
  u32 field_1b230;
};
struct Data_func_ov017_021fe188_arg0 {
  u8 padding_0[41432];
  u16 field_a1d8;
  u8 padding_a1da[22];
  u32 field_a1f0;
  u32 field_a1f4;
  u8 padding_a1f8[48];
  u32 field_a228;
  u8 padding_a22c[72];
  u16 field_a274;
  u8 padding_a276[6];
  s16 field_a27c;
  u8 padding_a27e[22866];
  u32 field_fbd0;
};
struct Data_func_ov017_021fe5a8_arg0 {
  u8 padding_0[10108];
  u8 field_277c;
  u8 padding_277d[367];
  u8 field_28ec;
  u8 padding_28ed[327];
  u32 field_2a34;
  u8 padding_2a38[24];
  u8 field_2a50;
  u8 field_2a51;
  u8 padding_2a52[10];
  u8 field_2a5c;
  u8 padding_2a5d[183];
  u32 field_2b14;
  u8 padding_2b18[12];
  u32 field_2b24;
  u8 padding_2b28[72];
  s16 field_2b70;
  u8 padding_2b72[44];
  s16 field_2b9e;
  u8 padding_2ba0[4];
  u32 field_2ba4;
  u8 padding_2ba8[24];
  u8 field_2bc0;
  u8 field_2bc1;
  u8 padding_2bc2[10];
  u8 field_2bcc;
  u8 padding_2bcd[183];
  u32 field_2c84;
  u8 padding_2c88[12];
  u32 field_2c94;
  u8 padding_2c98[72];
  s16 field_2ce0;
  u8 padding_2ce2[44];
  s16 field_2d0e;
  u8 padding_2d10[4];
  u32 field_2d14;
  u8 padding_2d18[24];
  u8 field_2d30;
  u8 field_2d31;
  u8 padding_2d32[10];
  u8 field_2d3c;
  u8 padding_2d3d[183];
  u32 field_2df4;
  u8 padding_2df8[12];
  u32 field_2e04;
  u8 padding_2e08[72];
  s16 field_2e50;
  u8 padding_2e52[44];
  s16 field_2e7e;
  u8 padding_2e80[32];
  u8 field_2ea0;
  u8 field_2ea1;
  u8 padding_2ea2[10];
  u8 field_2eac;
  u8 padding_2ead[327];
  u32 field_2ff4;
  u8 padding_2ff8[24];
  u8 field_3010;
  u8 field_3011;
  u8 padding_3012[10];
  u8 field_301c;
  u8 padding_301d[183];
  u32 field_30d4;
  u8 padding_30d8[12];
  u32 field_30e4;
  u8 padding_30e8[72];
  s16 field_3130;
  u8 padding_3132[44];
  s16 field_315e;
  u8 padding_3160[44];
  u8 field_318c;
  u8 padding_318d[367];
  u8 field_32fc;
  u8 padding_32fd[367];
  u8 field_346c;
  u8 padding_346d[51043];
  u32 field_fbd0;
};
struct Data_func_ov017_021fe8a8_arg0 {
  u8 padding_0[32228];
  u16 field_7de4;
  u16 field_7de6;
  u8 padding_7de8[8];
  u8 field_7df0;
  u8 field_7df1;
};
struct Data_func_ov017_021fe9f0_arg0 {
  u8 padding_0[50136];
  u8 field_c3d8;
  u8 field_c3d9;
};
struct Data_func_ov017_021fecd4_arg0 {
  u8 padding_0[10108];
  u8 field_277c;
  u8 padding_277d[367];
  u8 field_28ec;
  u8 padding_28ed[367];
  u8 field_2a5c;
  u8 padding_2a5d[367];
  u8 field_2bcc;
  u8 padding_2bcd[367];
  u8 field_2d3c;
  u8 padding_2d3d[367];
  u8 field_2eac;
  u8 padding_2ead[367];
  u8 field_301c;
  u8 padding_301d[355];
  u8 field_3180;
  u8 field_3181;
  u8 padding_3182[2];
  s32 field_3184;
  u8 padding_3188[4];
  u8 field_318c;
  u8 padding_318d[23];
  void *field_31a4;
  u32 field_31a8;
  u8 padding_31ac[336];
  u8 field_32fc;
  u8 padding_32fd[355];
  u8 field_3460;
  u8 field_3461;
  u8 padding_3462[2];
  s32 field_3464;
  u8 padding_3468[4];
  u8 field_346c;
  u8 padding_346d[23];
  void *field_3484;
  u32 field_3488;
};
struct Data_func_ov017_021feef0_arg0 {
  u8 padding_0[12644];
  u32 field_3164;
  u8 padding_3168[220];
  u32 field_3244;
  u8 padding_3248[12];
  u32 field_3254;
  u8 padding_3258[72];
  s16 field_32a0;
  u8 padding_32a2[44];
  s16 field_32ce;
  u8 padding_32d0[51452];
  u32 field_fbcc;
  u32 field_fbd0;
};
struct Data_func_ov017_021ff4e0_arg0_fieldba8c {
  u16 field_0;
  u8 padding_2[2];
  u32 field_4;
};
struct Data_func_ov017_021ff4e0_arg0_fieldc32c {
  u16 field_0;
  u8 padding_2[2];
  u32 field_4;
};
struct Data_func_ov017_021ff4e0_arg0 {
  u8 padding_0[44988];
  u32 field_afbc;
  u8 padding_afc0[16];
  u8 field_afd0;
  u8 field_afd1;
  u8 padding_afd2[22];
  u16 field_afe8;
  u16 field_afea;
  u8 padding_afec[2720];
  struct Data_func_ov017_021ff4e0_arg0_fieldba8c *field_ba8c;
  u8 padding_ba90[12];
  u32 field_ba9c;
  u8 padding_baa0[72];
  s16 field_bae8;
  u8 padding_baea[2114];
  struct Data_func_ov017_021ff4e0_arg0_fieldc32c *field_c32c;
  u8 padding_c330[12];
  u32 field_c33c;
  u8 padding_c340[72];
  s16 field_c388;
  u8 padding_c38a[14398];
  u8 field_fbc8;
  u8 padding_fbc9[7];
  u32 field_fbd0;
  u32 field_fbd4;
};
struct Data_func_ov017_021ff690_arg0 {
  u8 padding_0[10832];
  u8 field_2a50;
  u8 field_2a51;
  u8 padding_2a52[366];
  u8 field_2bc0;
  u8 field_2bc1;
  u8 padding_2bc2[366];
  u8 field_2d30;
  u8 field_2d31;
  u8 padding_2d32[366];
  u8 field_2ea0;
  u8 field_2ea1;
  u8 padding_2ea2[366];
  u8 field_3010;
  u8 field_3011;
  u8 padding_3012[52158];
  u32 field_fbd0;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_022010ac;
extern M2C_UNK target_022010b8;
extern M2C_UNK target_02205524;
extern s32 target_021a2760;
extern s32 target_021a2ba0;
extern s32 target_021a2ba4;
extern s32 target_021a2c64;
extern s32 target_021cb850;
s32 IsObjectSlotUsed(s32, s32);
s32 ObjectRulesReferenceValue(s32, s32, s32);
s32 GetObjectNameString(s32, s32, s32);
s32 GetObjectAnimationByte15(s32, s32, s32);
s32 CountObjectAnimations(s32, s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 IsGlobalMode2Or4_021ff77c(void);
struct Data_GetMessageString_result *GetMessageString(M2C_UNK *, s32);
u16 GetObjectAnimationCapacity(s32, s32, s32);
u16 GetObjectFrameTileCount(s32, s32);
u16 GetFreeObjectTileCount(s32);
u8 *_s32_div_f(s32, s32);
u8 GetObjectAnimationByte(s32, s32);
void *DestructGraphicsEditorPanel_021f6b84(struct Data_func_ov017_021f6b84_arg0 *);
void *DeletingDestructGraphicsEditorPanel_021f6fd0(struct Data_func_ov017_021f6fd0_arg0 *);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void StartWidgetMotion(struct Data_StartWidgetMotion_arg0 *, u8, u8, s32, s32, s32,
                     s32);
void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
void ResetAnimationIfActive(struct Data_ResetAnimationIfActive_arg0 *);
void SetWidgetPosition(struct Data_SetWidgetPosition_arg0 *, s16, s16);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void MoveControlToControl(struct Data_MoveControlToControl_arg0 *,
                     struct Data_MoveControlToControl_arg1 *);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
void DrawSpriteText_020376c4(struct Data_DrawSpriteText_020376c4_arg0 *, M2C_UNK *, s32);
void SetObjectAnimationControlsVisibility_021ff690(struct Data_func_ov017_021ff690_arg0 *);

void DrawFrameEditorObjectName(
    struct Data_func_ov017_021fe188_arg0 *arg0) {
  s32 *context = &target_021cb850;

  s32 var_r0;

  if (GetObjectAnimationByte16((*context), target_021a2ba4, (s32)arg0->field_fbd0) !=
      0) {
    var_r0 =
        GetObjectNameString((*context), target_021a2ba4, (s32)arg0->field_fbd0);
  } else {
    var_r0 = (s32)GetMessageString(&target_021a2760, 0x24);
  }
  DrawSpriteText_020376c4(
      (struct Data_DrawSpriteText_020376c4_arg0 *)(&arg0->padding_0[0x110] + 0xA000),
      (s32 *)var_r0, 0xE);
}
