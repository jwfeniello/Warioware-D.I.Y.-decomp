/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitScriptPointScene main_0204d808_usa_scene_point
#define SetThreeChildrenAndFlag target_0204f4ac
#define LoadBgPaletteSlot target_020085c0
#define FillTilemapRange target_02008e20
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadScreenTilemap target_02009380
#define LoadTwoResources target_0200136c
#define LoadBackgroundDefault target_02007f08
#define LoadCharacterGraphicsFile target_020088e0
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ResetBackgroundLayers target_02009b20
#define LoadSceneCharResource target_0200aff0
#define SetControlVisibility target_0200ea20
#define AttachSpriteWidgetToVector target_020114b0
#define SetWidgetListVisibility target_020116a4
#define SetSpriteAnimParams target_020118bc
#define InitializeScenePromptControls target_02035678
#define ShutdownSceneResources_0204e794 target_0204e794
#define BindSceneScriptControls target_0204ed34
#define SetSpriteParam08 target_0204f530
#define SetSpriteParam0C target_0204f558
#define GetArrayElement16 target_02088374
#define SumAnimFrameDurations target_0204f2b4
#define GetSlotValue3Alt target_0204f4e0
#define PlaySoundEffect target_02005ba4
#define RestartControlAnimation target_0200f274
#define SetSceneEntryChildVisibility target_0204f500
#define ApplySpriteEntryParams target_0204f580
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
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

struct Data_DestructSceneBase_arg0 {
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
struct Data_FillTilemapRange_arg0 {
    u8 padding_0[8];
    u16 field_8;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_AttachChildToVector_02010eb0_arg0 {
    u8 padding_0[204];
    u32 field_cc;
    u32 field_d0;
};
struct Data_SetSpriteAnimParams_arg0 {
    u8 padding_0[224];
    u32 field_e0;
    u32 field_e4;
};
struct Data_InitializeScenePromptControls_arg0 {
    u8 padding_0[272];
    u32 field_110;
    u32 field_114;
    u32 field_118;
    u32 field_11c;
    u8 padding_120[157];
    u8 field_1bd;
    u8 padding_1be[54];
    u32 field_1f4;
    u8 padding_1f8[124];
    u32 field_274;
    u8 padding_278[352];
    u16 field_3d8;
    u8 padding_3da[10];
    u32 field_3e4;
    u8 padding_3e8[352];
    u16 field_548;
    u8 padding_54a[10];
    u32 field_554;
    u8 padding_558[352];
    u16 field_6b8;
    u8 padding_6ba[10];
    u32 field_6c4;
    u8 padding_6c8[352];
    u16 field_828;
    u8 padding_82a[10];
    u32 field_834;
    u8 padding_838[364];
    u32 field_9a4;
    u8 padding_9a8[352];
    u16 field_b08;
    u8 padding_b0a[10];
    u32 field_b14;
    u8 padding_b18[352];
    u16 field_c78;
    u8 padding_c7a[42];
    u8 field_ca4;
    u8 padding_ca5[59];
    u32 field_ce0;
    u32 field_ce4;
};
struct Data_InitScriptPointScene_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[9260];
    u32 field_24c8;
    u32 field_24cc;
    u32 field_24d0;
    u32 field_24d4;
    u8 padding_24d8[108];
    u32 field_2544;
    u8 padding_2548[36944];
    u16 field_b598;
    u16 field_b59a;
    u8 padding_b59c[64];
    u32 field_b5dc;
    u8 padding_b5e0[1717];
    u8 field_bc95;
    u8 padding_bc96[54];
    u32 field_bccc;
};
struct Data_ShutdownSceneResources_0204e794_arg0 {
    u8 padding_0[56];
    u32 field_38;
    u8 padding_3c[9356];
    u32 field_24c8;
};
struct Data_func_0204eca4_arg1 {
    u8 padding_0[180];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_0204eca4_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[49088];
    u32 field_c05c;
};
struct Data_func_0204f410_arg0 {
    u8 padding_0[49244];
    u32 field_c05c;
};
struct Data_func_0204f474_arg0 {
    u32 field_0;
    u8 field_4;
    u8 padding_5[3];
    u32 field_8;
    u32 field_c;
};
struct Data_SetThreeChildrenAndFlag_arg0 {
    u8 padding_0[16];
    u32 field_10;
    u32 field_14;
    u32 field_18;
};
struct Data_ApplySpriteEntryParams_arg0 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_GetArrayElement16_arg0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020b86a8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c28d0;
extern M2C_UNK target_020c29cc;
extern s32 target_020b8718;
extern s32 target_020c2ce8;
extern s32 target_020c2cf0;
extern s32 target_020c2cfc;
extern s32 target_020c2d08;
extern s32 target_020c2d18;
extern s32 target_020c2d28;
extern s32 target_020c2d34;
extern s32 target_020c2d40;
extern s32 target_020c2d4c;
extern s32 target_021a0a6c;
extern s32 target_021a0ad0;
extern struct Data_DestructSceneBase_arg0 target_020c94f4;
extern struct Data_FillTilemapRange_arg0 target_021a0ae4;
extern struct Data_FillTilemapRange_arg0 target_021a0af8;
extern struct Data_FillTilemapRange_arg0 target_021a0b0c;
extern struct Data_FillTilemapRange_arg0 target_021a0b20;
extern struct Data_FillTilemapRange_arg0 target_021a0b34;
s32 SetSpriteParam08(void *, s32);
s32 SetSpriteParam0C(void *, s32);
s32 GetArrayElement16(struct Data_GetArrayElement16_arg0 *, u32);
u16 SumAnimFrameDurations(void);
u32 * LoadAndRegisterPaletteFile(void *, M2C_UNK *, s32);
u32 * LoadAndRegisterTextureFile(void *, M2C_UNK *, s32);
void * GetSlotValue3Alt(void *, s32);
void LoadTwoResources(M2C_UNK *);
void DestructSceneBase(struct Data_DestructSceneBase_arg0 *);
void ApplyDisplaySettings(void *);
void PlaySoundEffect(void *, s32);
void LoadBackgroundDefault(M2C_UNK *, s32, M2C_UNK *, s32);
void LoadBgPaletteSlot(s32, s32);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void FillTilemapRange(struct Data_FillTilemapRange_arg0 *, u16);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void ResetBackgroundLayers(M2C_UNK *);
void LoadSceneCharResource(s32, M2C_UNK *, s32, s32);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void RestartControlAnimation(void *, u16);
void AttachChildToVector_02010eb0(struct Data_AttachChildToVector_02010eb0_arg0 *, void *);
void AttachSpriteWidgetToVector(void *, void *, M2C_UNK *, s32, void *, s32, s32, s32);
void SetWidgetListVisibility(void *, s32);
void SetSpriteAnimParams(struct Data_SetSpriteAnimParams_arg0 *, s32, s32, s32);
void InitializeScenePromptControls(struct Data_InitializeScenePromptControls_arg0 *);
void ShutdownSceneResources_0204e794(struct Data_ShutdownSceneResources_0204e794_arg0 *);
void BindSceneScriptControls(void *);
void SetThreeChildrenAndFlag(struct Data_SetThreeChildrenAndFlag_arg0 *, s8, void *, void *, void *);
void SetSceneEntryChildVisibility(void *, s32, s32);
void ApplySpriteEntryParams(struct Data_ApplySpriteEntryParams_arg0 *);

void InitScriptPointScene(struct Data_InitScriptPointScene_arg0 *arg0) {
    struct Data_InitScriptPointScene_arg0 *var_r0;
    struct Data_InitScriptPointScene_arg0 *var_r2;
    struct Data_InitScriptPointScene_arg0 *var_r3;
    struct Data_InitScriptPointScene_arg0 *var_r3_2;

    ShutdownSceneResources_0204e794((struct Data_ShutdownSceneResources_0204e794_arg0 *) arg0);
    InitializeScenePromptControls((struct Data_InitializeScenePromptControls_arg0 *) arg0);
    DestructSceneBase(&target_020c94f4);
    target_020c94f4.field_130 = 0;
    target_020c94f4.field_138 = 0x13;
    target_020c94f4.field_18c = 3;
    target_020c94f4.field_190 = 2;
    target_020c94f4.field_4 = 0;
    target_020c94f4.field_10 = 0x1B;
    target_020c94f4.field_30 = 3;
    ApplyDisplaySettings(&target_020c94f4);
    LoadTwoResources(&target_020c2ce8);
    LoadBackgroundDefault(&target_021a0a6c, 0x34, &target_020c2cf0, 0);
    LoadBackgroundDefault(&target_021a0a6c, 0x38, &target_020c2cfc, 0);
    LoadCharacterGraphicsFile(0x34, &target_020c2d08, 0, 1);
    LoadCharacterGraphicsFile(0x35, &target_020c2d08, 0, 1);
    LoadSceneCharResource(0x30, &target_020c2d18, 0, 1);
    ResetBackgroundLayers(&target_021a0ad0);
    M2C_FIELD(&target_021a0ad0, s8 *, 0x10) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x24) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x38) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x4C) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x60) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x74) = 1;
    FillTilemapRange((struct Data_FillTilemapRange_arg0 *) &target_021a0ad0, 0U);
    FillTilemapRange(&target_021a0ae4, 0U);
    FillTilemapRange(&target_021a0af8, 0U);
    FillTilemapRange(&target_021a0b0c, 0U);
    FillTilemapRange(&target_021a0b20, 0U);
    FillTilemapRange(&target_021a0b34, 0U);
    LoadScreenTilemap(&target_021a0ad0, M2C_FIELD(&target_020b86a8, s32 **, 0), 0, 0);
    LoadScreenTilemap(&target_021a0b20, M2C_FIELD(&target_020b86a8, s32 **, 8), 0, 0);
    arg0->field_24c8 = (u32) LoadAndRegisterPaletteFile(&arg0->padding_9c[0x434] + 0x2000, &target_020c2d28, 0);
    arg0->field_24cc = (u32) LoadAndRegisterTextureFile(&arg0->padding_9c[0x38] + 0x2400, &target_020c2d34, 0);
    LoadTwoResources(&target_020c2d40);
    LoadScreenTilemap(&arg0->padding_9c[0x3C] + 0x2400, &target_020c2d4c, 0, 0);
    LoadBgPaletteSlot(0x14, 0);
    LoadBgPaletteSlot(0x15, 0);
    LoadBgPaletteSlot(0x16, 0);
    LoadBgPaletteSlot(0x17, 0);
    LoadBgPaletteSlot(0x24, 0);
    LoadBgPaletteSlot(0x25, 0);
    LoadBgPaletteSlot(0x26, 0);
    LoadBgPaletteSlot(0x27, 0);
    LoadBgPaletteSlot(0x27, 1);
    volatile struct { int x; int y; } point;
    int x = M2C_FIELD(&target_020c28d0, u32 *, 0x58);
    int y = M2C_FIELD(&target_020c28d0, s32 *, 0x5C) - 0x70;
    var_r2 = arg0;
    point.x = x;
    point.y = y;
    arg0->field_94 = x;
    arg0->field_98 = y;
    if (arg0 != NULL) {
        var_r2 = (struct Data_InitScriptPointScene_arg0 *) &arg0->padding_0[0x38];
    }
    AttachSpriteWidgetToVector(&arg0->padding_9c[0x50] + 0x2400, &arg0->padding_9c[0x128] + 0x2400, &target_020b8718, 0x64, var_r2, (s32) arg0->field_24d0, (s32) arg0->field_24d4, 0);
    var_r3 = arg0;
    if (arg0 != NULL) {
        var_r3 = (struct Data_InitScriptPointScene_arg0 *) &arg0->padding_0[0x38];
    }
    arg0->field_2544 = (u32) var_r3;
    SetWidgetListVisibility(&arg0->padding_9c[0x50] + 0x2400, 0);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_0[0x60] + 0xC000), 0, &arg0->padding_9c[0x128] + 0x2400, &arg0->padding_9c[0x178] + 0x2800, &arg0->padding_9c[0x198] + 0x3C00);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_0[0x7C] + 0xC000), 1, &arg0->padding_9c[0x298] + 0x2400, &arg0->padding_9c[0x2E8] + 0x2800, &arg0->padding_9c[0x308] + 0x3C00);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) ((u8 *)&arg0->field_98 + 0xC000), 2, &arg0->padding_9c[8] + 0x2800, &arg0->padding_9c[0x58] + 0x2C00, &arg0->padding_9c[0x78] + 0x4000);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x18] + 0xC000), 3, NULL, &arg0->padding_9c[0x1C8] + 0x2C00, &arg0->padding_9c[0x1E8] + 0x4000);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x34] + 0xC000), 4, NULL, &arg0->padding_9c[0x338] + 0x2C00, &arg0->padding_9c[0xA8] + 0x3000);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x50] + 0xC000), 5, NULL, &arg0->padding_9c[0x218] + 0x3000, &arg0->padding_0[0x24] + 0x3400);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x6C] + 0xC000), 6, NULL, &arg0->padding_9c[0xF8] + 0x3400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x88] + 0xC000), 7, NULL, &arg0->padding_9c[0x268] + 0x3400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0xA4] + 0xC000), 8, NULL, &arg0->padding_0[0x74] + 0x3800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0xC0] + 0xC000), 9, NULL, &arg0->padding_9c[0x148] + 0x3800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0xDC] + 0xC000), 0xA, NULL, &arg0->padding_9c[0x2B8] + 0x3800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0xF8] + 0xC000), 0xB, NULL, &arg0->padding_9c[0x28] + 0x3C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x114] + 0xC000), 0xC, NULL, NULL, &arg0->padding_9c[0x358] + 0x4000);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x130] + 0xC000), 0xD, NULL, NULL, &arg0->padding_9c[0xC8] + 0x4400);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x14C] + 0xC000), 0xE, NULL, NULL, &arg0->padding_9c[0x238] + 0x4400);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x168] + 0xC000), 0xF, NULL, NULL, &arg0->padding_0[0x44] + 0x4800);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x184] + 0xC000), 0x10, NULL, NULL, &arg0->padding_9c[0x118] + 0x4800);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x1A0] + 0xC000), 0x11, NULL, &arg0->padding_9c[0x288] + 0x4800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x1BC] + 0xC000), 0x12, NULL, (u8 *)&arg0->field_94 + 0x4C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x1D8] + 0xC000), 0x13, NULL, &arg0->padding_9c[0x168] + 0x4C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x1F4] + 0xC000), 0x14, NULL, &arg0->padding_9c[0x2D8] + 0x4C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x210] + 0xC000), 0x15, NULL, &arg0->padding_9c[0x48] + 0x5000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x22C] + 0xC000), 0x16, NULL, &arg0->padding_9c[0x1B8] + 0x5000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x248] + 0xC000), 0x17, NULL, &arg0->padding_9c[0x328] + 0x5000, NULL);
    SetThreeChildrenAndFlag(((void *)arg0) + 0xC300, 0x18, NULL, &arg0->padding_9c[0x98] + 0x5400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x280] + 0xC000), 0x19, NULL, &arg0->padding_9c[0x208] + 0x5400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x29C] + 0xC000), 0x1A, NULL, &arg0->padding_0[0x14] + 0x5800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x2B8] + 0xC000), 0x1B, NULL, &arg0->padding_9c[0xE8] + 0x5800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x2D4] + 0xC000), 0x1C, NULL, &arg0->padding_9c[0x258] + 0x5800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x2F0] + 0xC000), 0x1D, NULL, &arg0->padding_0[0x64] + 0x5C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x30C] + 0xC000), 0x1E, NULL, &arg0->padding_9c[0x138] + 0x5C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x328] + 0xC000), 0x1F, NULL, &arg0->padding_9c[0x2A8] + 0x5C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x344] + 0xC000), 0x20, NULL, &arg0->padding_9c[0x18] + 0x6000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x360] + 0xC000), 0x21, NULL, &arg0->padding_9c[0x188] + 0x6000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_0[0x18] + 0xC400), 0x22, NULL, &arg0->padding_9c[0x2F8] + 0x6000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_0[0x34] + 0xC400), 0x23, NULL, &arg0->padding_9c[0x68] + 0x6400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x3B4] + 0xC000), 0x24, NULL, &arg0->padding_9c[0x1D8] + 0x6400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_0[0x6C] + 0xC400), 0x25, NULL, &arg0->padding_9c[0x348] + 0x6400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_0[0x88] + 0xC400), 0x26, NULL, &arg0->padding_9c[0xB8] + 0x6800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[8] + 0xC400), 0x27, NULL, &arg0->padding_9c[0x228] + 0x6800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x424] + 0xC000), 0x28, NULL, &arg0->padding_0[0x34] + 0x6C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x40] + 0xC400), 0x29, NULL, &arg0->padding_9c[0x108] + 0x6C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x5C] + 0xC400), 0x2A, NULL, &arg0->padding_9c[0x278] + 0x6C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x78] + 0xC400), 0x2B, NULL, &arg0->padding_0[0x84] + 0x7000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x494] + 0xC000), 0x2C, NULL, &arg0->padding_9c[0x158] + 0x7000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0xB0] + 0xC400), 0x2D, NULL, &arg0->padding_9c[0x2C8] + 0x7000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0xCC] + 0xC400), 0x2E, NULL, &arg0->padding_9c[0x38] + 0x7400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0xE8] + 0xC400), 0x2F, NULL, &arg0->padding_9c[0x1A8] + 0x7400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x504] + 0xC000), 0x30, NULL, &arg0->padding_9c[0x318] + 0x7400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x120] + 0xC400), 0x31, NULL, &arg0->padding_9c[0x88] + 0x7800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x13C] + 0xC400), 0x32, NULL, &arg0->padding_9c[0x1F8] + 0x7800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x158] + 0xC400), 0x33, NULL, &arg0->padding_0[4] + 0x7C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x574] + 0xC000), 0x34, NULL, &arg0->padding_9c[0xD8] + 0x7C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x190] + 0xC400), 0x35, NULL, &arg0->padding_9c[0x248] + 0x7C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x1AC] + 0xC400), 0x36, NULL, &arg0->padding_0[0x54] + 0x8000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x1C8] + 0xC400), 0x37, NULL, &arg0->padding_9c[0x128] + 0x8000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x5E4] + 0xC000), 0x38, NULL, &arg0->padding_9c[0x298] + 0x8000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x200] + 0xC400), 0x39, NULL, &arg0->padding_9c[8] + 0x8400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x21C] + 0xC400), 0x3A, NULL, &arg0->padding_9c[0x178] + 0x8400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x238] + 0xC400), 0x3B, NULL, &arg0->padding_9c[0x2E8] + 0x8400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x654] + 0xC000), 0x3C, NULL, &arg0->padding_9c[0x58] + 0x8800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x270] + 0xC400), 0x3D, NULL, &arg0->padding_9c[0x1C8] + 0x8800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x28C] + 0xC400), 0x3E, NULL, &arg0->padding_9c[0x338] + 0x8800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x2A8] + 0xC400), 0x3F, NULL, &arg0->padding_9c[0xA8] + 0x8C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x6C4] + 0xC000), 0x40, NULL, &arg0->padding_9c[0x218] + 0x8C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x2E0] + 0xC400), 0x41, NULL, &arg0->padding_0[0x24] + 0x9000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x2FC] + 0xC400), 0x42, NULL, &arg0->padding_9c[0xF8] + 0x9000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x318] + 0xC400), 0x43, NULL, &arg0->padding_9c[0x268] + 0x9000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x734] + 0xC000), 0x44, NULL, &arg0->padding_0[0x74] + 0x9400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x350] + 0xC400), 0x45, NULL, &arg0->padding_9c[0x148] + 0x9400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_0[8] + 0xC800), 0x46, NULL, &arg0->padding_9c[0x2B8] + 0x9400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_0[0x24] + 0xC800), 0x47, NULL, &arg0->padding_9c[0x28] + 0x9800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x7A4] + 0xC000), 0x48, NULL, &arg0->padding_9c[0x198] + 0x9800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_0[0x5C] + 0xC800), 0x49, NULL, &arg0->padding_9c[0x308] + 0x9800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_0[0x78] + 0xC800), 0x4A, NULL, &arg0->padding_9c[0x78] + 0x9C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) ((u8 *)&arg0->field_94 + 0xC800), 0x4B, NULL, &arg0->padding_9c[0x1E8] + 0x9C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x814] + 0xC000), 0x4C, NULL, &arg0->padding_9c[0x358] + 0x9C00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x30] + 0xC800), 0x4D, NULL, &arg0->padding_9c[0xC8] + 0xA000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x4C] + 0xC800), 0x4E, NULL, &arg0->padding_9c[0x238] + 0xA000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x68] + 0xC800), 0x4F, NULL, &arg0->padding_0[0x44] + 0xA400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x884] + 0xC000), 0x50, NULL, &arg0->padding_9c[0x118] + 0xA400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0xA0] + 0xC800), 0x51, NULL, &arg0->padding_9c[0x288] + 0xA400, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0xBC] + 0xC800), 0x52, NULL, (u8 *)&arg0->field_94 + 0xA800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0xD8] + 0xC800), 0x53, NULL, &arg0->padding_9c[0x168] + 0xA800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x8F4] + 0xC000), 0x54, NULL, &arg0->padding_9c[0x2D8] + 0xA800, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x110] + 0xC800), 0x55, NULL, &arg0->padding_9c[0x48] + 0xAC00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x12C] + 0xC800), 0x56, NULL, &arg0->padding_9c[0x1B8] + 0xAC00, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x148] + 0xC800), 0x57, NULL, &arg0->padding_9c[0x328] + 0xAC00, NULL);
    SetThreeChildrenAndFlag(((void *)arg0) + 0xCA00, 0x58, NULL, &arg0->padding_9c[0x98] + 0xB000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x180] + 0xC800), 0x59, NULL, &arg0->padding_9c[0x208] + 0xB000, NULL);
    SetThreeChildrenAndFlag((struct Data_SetThreeChildrenAndFlag_arg0 *) (&arg0->padding_9c[0x19C] + 0xC800), 0x5A, NULL, &arg0->padding_0[0x14] + 0xB400, NULL);
    SetSpriteAnimParams((struct Data_SetSpriteAnimParams_arg0 *) (&arg0->padding_9c[0xE8] + 0xB400), (s32) arg0->field_24d0, (s32) arg0->field_24d4, 0);
    arg0->field_b598 = 0x80;
    arg0->field_b59a = 0x74;
    var_r3_2 = arg0;
    if (arg0 != NULL) {
        var_r3_2 = (struct Data_InitScriptPointScene_arg0 *) &arg0->padding_0[0x38];
    }
    arg0->field_b5dc = (u32) var_r3_2;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_9c[0xE8] + 0xB400), 0);
    var_r0 = arg0;
    if (arg0 != NULL) {
        var_r0 = (struct Data_InitScriptPointScene_arg0 *) &arg0->padding_0[0x38];
    }
    arg0->field_bccc = (u32) var_r0;
    arg0->field_bc95 = (arg0->field_bc95 & ~1) | 1;
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->padding_0[0x38], &arg0->padding_9c[0x50] + 0x2400);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->padding_0[0x38], &arg0->padding_9c[0x100]);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->padding_0[0x38], &arg0->padding_9c[0xE8] + 0xB400);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->padding_0[0x38], &arg0->padding_9c[0x240] + 0xC00);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->padding_0[0x38], &arg0->padding_0[0x84] + 0xB800);
    AttachChildToVector_02010eb0((struct Data_AttachChildToVector_02010eb0_arg0 *) &arg0->padding_0[0x38], &arg0->padding_0[0x74] + 0xBC00);
    BindSceneScriptControls(arg0);
}
