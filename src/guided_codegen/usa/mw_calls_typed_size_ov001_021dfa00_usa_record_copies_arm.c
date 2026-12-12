/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneTilesWithAnimation ov001_021dfa00_usa_record_copies
#define CopyTilesWithDefault target_01ff87cc
#define LoadTileResourceAt target_02008fac
#define SetAnimationCallback target_0200ee5c
#define ArrangeSoundPreviewBank target_021e037c
#define FreeSceneResources_021e0f54 target_021e0f54
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFile_02007a6c target_02007a6c
#define LoadTwoResources target_0200136c
#define ResetMenuSoundState target_02005f8c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define DrawBackgroundMessage target_021dfd54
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

struct Data_CopyTilesWithDefault_arg0 {
  u8 padding_0[8];
  u32 field_8;
};
struct Data_func_02003b50_arg0 {
  u32 field_0;
  u32 field_4;
  u32 field_8;
  u32 field_c;
  u32 field_10;
  u32 field_14;
  u32 field_18;
  u32 field_1c;
  u32 field_20;
  u32 field_24;
  u32 field_28;
  u32 field_2c;
  u32 field_30;
  u32 field_34;
  u32 field_38;
  u32 field_3c;
  u32 field_40;
  u32 field_44;
  u32 field_48;
  u32 field_4c;
  u32 field_50;
  u32 field_54;
  u32 field_58;
  u32 field_5c;
  u32 field_60;
  u32 field_64;
  u32 field_68;
  u32 field_6c;
  u32 field_70;
  u32 field_74;
  u32 field_78;
  u32 field_7c;
  u32 field_80;
  u32 field_84;
  u32 field_88;
  u32 field_8c;
  u32 field_90;
  u32 field_94;
  u32 field_98;
  u32 field_9c;
  u32 field_a0;
  u32 field_a4;
  u32 field_a8;
  u32 field_ac;
  u32 field_b0;
  u32 field_b4;
  u32 field_b8;
  u32 field_bc;
  u32 field_c0;
  u32 field_c4;
  u32 field_c8;
  u32 field_cc;
  u32 field_d0;
  u32 field_d4;
  u32 field_d8;
  u32 field_dc;
  u32 field_e0;
  u32 field_e4;
  u32 field_e8;
  u32 field_ec;
  u32 field_f0;
  u32 field_f4;
  u8 field_f8;
  u8 padding_f9[3];
  u32 field_fc;
  u8 field_100;
  u8 padding_101[3];
  u32 field_104;
  u8 field_108;
  u8 padding_109[3];
  u32 field_10c;
  u8 field_110;
  u8 padding_111[3];
  u32 field_114;
  u32 field_118;
  u32 field_11c;
  u32 field_120;
  u32 field_124;
  u32 field_128;
  u32 field_12c;
  u32 field_130;
  u32 field_134;
  u32 field_138;
  u32 field_13c;
  u32 field_140;
  u32 field_144;
  u32 field_148;
  u32 field_14c;
  u32 field_150;
  u32 field_154;
  u32 field_158;
  u32 field_15c;
  u32 field_160;
  u32 field_164;
  u32 field_168;
  u32 field_16c;
  u32 field_170;
  u32 field_174;
  u32 field_178;
  u32 field_17c;
  u32 field_180;
  u32 field_184;
  u32 field_188;
  u32 field_18c;
  u32 field_190;
  u32 field_194;
  u32 field_198;
  u32 field_19c;
  u32 field_1a0;
  u32 field_1a4;
  u32 field_1a8;
  u32 field_1ac;
  u32 field_1b0;
  u32 field_1b4;
  u32 field_1b8;
  u32 field_1bc;
  u32 field_1c0;
  u32 field_1c4;
  u32 field_1c8;
  u32 field_1cc;
  u32 field_1d0;
  u8 padding_1d4[8];
  u32 field_1dc;
  u32 field_1e0;
  u32 field_1e4;
  u32 field_1e8;
  u32 field_1ec;
  u32 field_1f0;
  u32 field_1f4;
  u32 field_1f8;
  u32 field_1fc;
  u32 field_200;
  u32 field_204;
  u32 field_208;
  u32 field_20c;
  u32 field_210;
  u32 field_214;
  u32 field_218;
  u32 field_21c;
  u8 field_220;
  u8 padding_221[3];
  u32 field_224;
  u8 field_228;
  u8 padding_229[3];
  u32 field_22c;
  u8 field_230;
  u8 padding_231[3];
  u32 field_234;
  u8 field_238;
  u8 padding_239[3];
  u32 field_23c;
  u32 field_240;
  u32 field_244;
  u32 field_248;
  u32 field_24c;
  u32 field_250;
  u32 field_254;
  u8 field_258;
  u8 field_259;
  u8 padding_25a[2];
  u32 field_25c;
  u32 field_260;
  u32 field_264;
};
struct Data_ResetMenuSoundState_arg0 {
  u8 padding_0[872658];
  u8 field_d50d2;
};
struct Data_LoadPaletteFile_02007a6c_arg0 {
  u8 padding_0[4];
  u32 field_4;
};
struct Data_func_02008ddc_arg0 {
  u8 padding_0[14];
  u16 field_e;
};
struct Data_LoadTileResourceAt_arg2 {
  u8 padding_0[4];
  u32 field_4;
  u16 field_8;
};
struct Data_LoadScreenTilemap_arg0 {
  u8 padding_0[4];
  u32 field_4;
  u8 padding_8[6];
  u16 field_e;
};
struct Data_SetSpriteAnimationIndex_arg0 {
  u8 padding_0[28];
  u32 field_1c;
  u8 padding_20[12];
  u32 field_2c;
  u8 padding_30[72];
  s16 field_78;
};
struct Data_SetAnimationCallback_arg0 {
  u8 padding_0[172];
  u32 field_ac;
  u32 field_b0;
  u32 field_b4;
  u32 field_b8;
};
struct Data_MoveWidgetToAbsolutePositionAlt_arg0 {
  u8 padding_0[20];
  u16 field_14;
  u16 field_16;
};
struct Data_SetEntryAnimation_arg0 {
  u8 padding_0[4];
  u32 field_4;
  u8 padding_8[358];
  s16 field_16e;
};
struct Data_ShowControlWithParams_arg0 {
  u8 padding_0[12];
  u32 field_c;
  u8 padding_10[188];
  u32 field_cc;
  u32 field_d0;
  u32 field_d4;
  u8 field_d8;
};
struct Data_func_ov001_021df634_arg0 {
  u8 padding_0[17540];
  u8 field_4484;
  u8 padding_4485[3];
  u32 field_4488;
  u8 padding_448c[12];
  u32 field_4498;
  u32 field_449c;
  u32 field_44a0;
};
struct Data_func_ov001_021df634_arg1 {
  u8 padding_0[20];
  s16 field_14;
  s16 field_16;
  u8 padding_18[68];
  u32 field_5c;
  u32 field_60;
  u8 padding_64[88];
  u8 field_bc;
};
struct Data_func_ov001_021df868_arg0 {
  u8 padding_0[16632];
  u32 field_40f8;
  u32 field_40fc;
  u8 padding_4100[80];
  u32 field_4150;
  u32 field_4154;
  u8 padding_4158[828];
  u32 field_4494;
};
struct Data_func_ov001_021dfa00_arg0 {
  u8 padding_0[17540];
  u8 field_4484;
  u8 padding_4485[3];
  u32 field_4488;
  u8 padding_448c[12];
  u32 field_4498;
  u32 field_449c;
  u32 field_44a0;
};
struct Data_func_ov001_021dfa00_arg1 {
  u8 padding_0[92];
  u32 field_5c;
  u32 field_60;
};
struct Data_func_ov001_021dfce8_arg0 {
  u8 padding_0[17560];
  u32 field_4498;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct {
  u32 word[2];
} Copy2;
typedef struct {
  u32 word[3];
} Copy3;
typedef struct {
  u32 word[4];
} Copy4;
typedef struct {
  u32 word[5];
} Copy5;
typedef struct {
  u32 word[6];
} Copy6;
typedef struct {
  u32 word[7];
} Copy7;
typedef struct {
  u32 word[8];
} Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a5840;
extern M2C_UNK target_021e035c;
extern M2C_UNK ArrangeSoundPreviewBank;
extern M2C_UNK target_021e0580;
extern M2C_UNK target_021e0650;
extern M2C_UNK target_021e0664;
extern M2C_UNK target_021e0678;
extern s32 target_021a2b88;
extern s32 FreeSceneResources_021e0f54;
extern struct Data_func_02003b50_arg0 target_020c94f4;
extern struct Data_ResetMenuSoundState_arg0 target_020ca010;
extern struct Data_func_02008ddc_arg0 target_021a0b34;
extern struct Data_LoadScreenTilemap_arg0 target_021a0b48;
s32 GetSpriteShapeSizeIndex();
u32 LoadPaletteFile_02007a6c();
void CopyTilesWithDefault();
void LoadTwoResources();
void ResetMenuSoundState();
void LoadCharacterGraphicsFile();
void LoadTileResourceAt();
void LoadScreenTilemap();
void SetSpriteAnimationIndex();
void SetAnimationCallback();
void MoveWidgetToAbsolutePositionAlt();
void SetEntryAnimation();
void ShowControlWithParams();
void ActivateButtonAndPlaySound();
void DrawBackgroundMessage();

void LoadSceneTilesWithAnimation(
    struct Data_func_ov001_021dfa00_arg0 *arg0,
    struct Data_func_ov001_021dfa00_arg1 *arg1) {
  Copy2 local_0_2;

  s32 var_r4;

  target_020c94f4.field_1e4 += arg0->field_44a0;
  arg0->field_4488 += 1;
  if ((arg0->field_4484 == 0) && ((s32)target_020c94f4.field_1e4 >= 0x100)) {
    if (arg0->field_4498 == -1U) {
      var_r4 = target_021a2b88;
    } else {
      var_r4 = (s32)arg0->field_449c;
    }
    CopyTilesWithDefault(
        (struct Data_CopyTilesWithDefault_arg0 *)((var_r4 * 0x28) +
                                           (s32)(&arg0->padding_0[0xD8] +
                                                 0x2400)),
        0x25, 0);
    LoadTileResourceAt(
        &target_021a0b34, 0,
        (struct Data_LoadTileResourceAt_arg2 *)((var_r4 * 0x14) +
                                           (s32)(&arg0->padding_0[0x5A0] +
                                                 0x2000)));
    arg0->field_4484 = 1;
    arg0->field_44a0 = 0x20;
  }
  if ((s32)target_020c94f4.field_1e4 >= 0x200) {
    if (arg0->field_4498 == -1U) {
      target_020c94f4.field_1e4 = 0;
      *(Copy2 *)&arg1->field_5c = M2C_FIELD(&target_020bfc00, const Copy2 *, 0);
      arg0->field_4484 = 0;
      return;
    }
    arg0->field_4484 = 0;
    arg0->field_4488 = 0;
    target_020c94f4.field_1e4 = 0;
    arg0->field_4498 = -1U;
    local_0_2 = M2C_FIELD(&target_021e0580, const Copy2 *, 0x40);
    local_0_2.word[1] -= 0x70;
    SetAnimationCallback(
        (struct Data_SetAnimationCallback_arg0 *)(&arg0->padding_0[0x32C] + 0x3C00), 0,
        local_0_2);
  }
}
