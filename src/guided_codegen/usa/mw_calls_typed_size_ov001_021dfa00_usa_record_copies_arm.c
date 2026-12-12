/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneTilesWithAnimation ov001_021dfa00_usa_record_copies
#define gScreens target_020c94f4
#define gNoCallback target_020bfc00
#define gSubBg1 target_021a0b34
#define QueueCanvasToVram target_01ff87cc
#define LoadTileResourceAt target_02008fac
#define SetAnimationCallback target_0200ee5c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))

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
struct Data_func_02008ddc_arg0 {
  u8 padding_0[14];
  u16 field_e;
};
struct Data_LoadTileResourceAt_arg2 {
  u8 padding_0[4];
  u32 field_4;
  u16 field_8;
};
struct Data_SetAnimationCallback_arg0 {
  u8 padding_0[172];
  u32 field_ac;
  u32 field_b0;
  u32 field_b4;
  u32 field_b8;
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
typedef struct {
  u32 word[2];
} Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_021e0580;
extern s32 target_021a2b88;
extern struct Data_func_02003b50_arg0 gScreens;
extern struct Data_func_02008ddc_arg0 gSubBg1;
void QueueCanvasToVram();
void LoadTileResourceAt();
void SetAnimationCallback();

void LoadSceneTilesWithAnimation(
    struct Data_func_ov001_021dfa00_arg0 *arg0,
    struct Data_func_ov001_021dfa00_arg1 *arg1) {
  Copy2 local_0_2;

  s32 var_r4;

  gScreens.field_1e4 += arg0->field_44a0;
  arg0->field_4488 += 1;
  if ((arg0->field_4484 == 0) && ((s32)gScreens.field_1e4 >= 0x100)) {
    if (arg0->field_4498 == -1U) {
      var_r4 = target_021a2b88;
    } else {
      var_r4 = (s32)arg0->field_449c;
    }
    QueueCanvasToVram(
        (struct Data_CopyTilesWithDefault_arg0 *)((var_r4 * 0x28) +
                                           (s32)(&arg0->padding_0[0xD8] +
                                                 0x2400)),
        0x25, 0);
    LoadTileResourceAt(
        &gSubBg1, 0,
        (struct Data_LoadTileResourceAt_arg2 *)((var_r4 * 0x14) +
                                           (s32)(&arg0->padding_0[0x5A0] +
                                                 0x2000)));
    arg0->field_4484 = 1;
    arg0->field_44a0 = 0x20;
  }
  if ((s32)gScreens.field_1e4 >= 0x200) {
    if (arg0->field_4498 == -1U) {
      gScreens.field_1e4 = 0;
      *(Copy2 *)&arg1->field_5c = M2C_FIELD(&gNoCallback, const Copy2 *, 0);
      arg0->field_4484 = 0;
      return;
    }
    arg0->field_4484 = 0;
    arg0->field_4488 = 0;
    gScreens.field_1e4 = 0;
    arg0->field_4498 = -1U;
    local_0_2 = M2C_FIELD(&target_021e0580, const Copy2 *, 0x40);
    local_0_2.word[1] -= 0x70;
    SetAnimationCallback(
        (struct Data_SetAnimationCallback_arg0 *)(&arg0->padding_0[0x32C] + 0x3C00), 0,
        local_0_2);
  }
}
