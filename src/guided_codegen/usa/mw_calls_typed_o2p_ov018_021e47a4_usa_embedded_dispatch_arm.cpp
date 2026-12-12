/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSoundEditorResources_021e47a4 ov018_021e47a4_usa_embedded_dispatch
#define FreeHeapLocked target_0200274c
#define ReleaseTileBuffer target_02008dec
#define FreeResourceSlot target_0200c390
#define SetDefaultParams target_02004f4c
#define OpenFileOrPanic target_02018384
#define DestroySceneWidgetResources target_02035ad4
#define RandomRangeInclusive_01ff8090 target_01ff8090
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define DynamicCast target_020b6384
#define _s32_div_f target_020b3f68
#define ToggleSoundSubPanel target_021e68f0
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define PushAnimationKeyframe target_0200d7bc
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define CopySoundTrackIcon target_021dee6c
#define SelectTrackInstrument target_021defe8
#define RefreshSongEditorTileStrip target_021dfe80
#define AnimateSoundSlotSelection target_021dff6c
#define UpdateTrackSelectorSprite target_021eadfc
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

struct Data_RandomRangeInclusive_01ff8090_arg0 {
    u32 field_0;
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 * field_18;
    u32 field_1c;
    u32 field_20;
};
struct Data_func_02004f40_arg0 {
    u8 padding_0[112];
    u32 field_70;
    u32 field_74;
};
struct Data_SetDefaultParams_arg0 {
    u8 padding_0[112];
    u32 field_70;
    u32 field_74;
};
struct Data_ReleaseTileBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
    u16 field_a;
    u16 field_c;
};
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
struct Data_StartWidgetMotionDefault_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[8];
    u32 field_20;
    u32 field_24;
    u32 field_28;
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
struct Data_PushAnimationKeyframe_arg0 {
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
struct Data_SetEntryAnimation_arg0_fielde4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[220];
    struct Data_SetEntryAnimation_arg0_fielde4 * field_e4;
    u8 padding_e8[12];
    u32 field_f4;
    u8 padding_f8[72];
    s16 field_140;
    u8 padding_142[44];
    s16 field_16e;
};
struct Data_OpenFileOrPanic_arg0 {
    u8 padding_0[44];
    u8 field_2c;
    u8 padding_2d[4103];
    u8 field_1034;
};
struct Data_SndPlayerSetTrackPan_arg0_field0 {
    u8 padding_0[60];
    u8 field_3c;
};
struct Data_NNS_SndPlayerSetTempoRatio_arg0_field0 {
    u8 padding_0[60];
    u8 field_3c;
};
struct Data_NNS_SndArcPlayerStartSeqArcEx_arg0_field0 {
    u8 padding_0[52];
    u16 field_34;
    u8 padding_36[2];
    u16 field_38;
    u16 field_3a;
    u8 field_3c;
};
struct Data_func_ov018_021deb10_arg0_field10bc {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021deb10_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 padding_21[191];
    u32 field_e0;
    u8 padding_e4[8];
    u16 field_ec;
    u8 padding_ee[2];
    s32 field_f0;
    s32 field_f4;
    s32 field_f8;
    s32 field_fc;
    u8 padding_100[20];
    u16 field_114;
    u8 padding_116[2];
    s32 field_118;
    s32 field_11c;
    s32 field_120;
    s32 field_124;
    u8 padding_128[632];
    u8 field_3a0;
    u8 field_3a1;
    u8 padding_3a2[2822];
    u8 field_ea8;
    u8 padding_ea9[323];
    u16 field_fec;
    u8 padding_fee[34];
    u16 field_1010;
    u8 padding_1012[170];
    struct Data_func_ov018_021deb10_arg0_field10bc * field_10bc;
    u8 padding_10c0[12];
    u32 field_10cc;
    u8 padding_10d0[72];
    s16 field_1118;
    u8 padding_111a[66];
    u16 field_115c;
    u16 field_115e;
    u8 padding_1160[32];
    u16 field_1180;
    u16 field_1182;
    u8 padding_1184[3272];
    u16 field_1e4c;
    u16 field_1e4e;
    u8 padding_1e50[40];
    u8 field_1e78;
    u8 padding_1e79[323];
    u16 field_1fbc;
    u16 field_1fbe;
    u8 padding_1fc0[32];
    u16 field_1fe0;
    u16 field_1fe2;
    u8 padding_1fe4[5848];
    u16 field_36bc;
    u16 field_36be;
    u8 padding_36c0[32];
    u16 field_36e0;
    u16 field_36e2;
    u8 padding_36e4[1080];
    u32 field_3b1c;
    u32 field_3b20;
    u8 padding_3b24[8];
    u16 field_3b2c;
    u8 padding_3b2e[6];
    u16 field_3b34;
    u8 padding_3b36[2];
    u8 field_3b38;
    u8 padding_3b39[7];
    u32 field_3b40;
    u8 padding_3b44[692];
    u8 field_3df8;
    u8 field_3df9;
    u8 padding_3dfa[3514];
    u16 field_4bb4;
    u16 field_4bb6;
    u8 padding_4bb8[40];
    u8 field_4be0;
    u8 padding_4be1[323];
    u16 field_4d24;
    u16 field_4d26;
    u8 padding_4d28[32];
    u16 field_4d48;
    u16 field_4d4a;
    u8 padding_4d4c[11736];
    u16 field_7b24;
    u16 field_7b26;
    u8 padding_7b28[32];
    u16 field_7b48;
    u16 field_7b4a;
    u8 padding_7b4c[1080];
    u32 field_7f84;
    u32 field_7f88;
    u8 padding_7f8c[8];
    u16 field_7f94;
    u8 padding_7f96[6];
    u16 field_7f9c;
    u8 padding_7f9e[2];
    u8 field_7fa0;
    u8 padding_7fa1[7];
    u32 field_7fa8;
    u8 padding_7fac[700];
    u32 field_8268;
    u32 field_826c;
    u32 field_8270;
    u8 field_8274;
    u8 padding_8275[3];
    u32 field_8278;
};
struct Data_func_ov018_021dee6c_arg0 {
    u8 padding_0[220];
    u32 field_dc;
    u32 field_e0;
    u32 field_e4;
    u8 padding_e8[4];
    u16 field_ec;
    u8 padding_ee[2];
    s32 field_f0;
    s32 field_f4;
    s32 field_f8;
    s32 field_fc;
    u8 padding_100[20];
    u16 field_114;
    u8 padding_116[2];
    s32 field_118;
    s32 field_11c;
    s32 field_120;
    s32 field_124;
    u8 padding_128[33088];
    u32 field_8268;
    u32 field_826c;
    u32 field_8270;
};
struct Data_func_ov018_021dee6c_arg1 {
    u8 padding_0[200];
    u16 field_c8;
    u8 padding_ca[22];
    u16 * field_e0;
    u32 field_e4;
    u8 padding_e8[48];
    u32 field_118;
    u8 padding_11c[72];
    u16 field_164;
};
struct Data_func_ov018_021defe8_arg0 {
    u8 padding_0[88];
    u32 field_58;
    u8 padding_5c[132];
    u32 field_e0;
    u8 padding_e4[8];
    u16 field_ec;
    u8 padding_ee[2];
    s32 field_f0;
    s32 field_f4;
    s32 field_f8;
    s32 field_fc;
    u8 padding_100[20];
    u16 field_114;
    u8 padding_116[2];
    s32 field_118;
    s32 field_11c;
    s32 field_120;
    s32 field_124;
    u8 padding_128[20];
    u16 field_13c;
    u8 padding_13e[2];
    s32 field_140;
    s32 field_144;
    s32 field_148;
    s32 field_14c;
    u8 padding_150[572];
    u32 field_38c;
    u8 padding_390[32472];
    u32 field_8268;
    u32 field_826c;
    u32 field_8270;
    u8 field_8274;
    u8 padding_8275[3];
    u32 field_8278;
    u32 field_827c;
    s32 field_8280;
};
struct Data_func_ov018_021defe8_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[164];
    u8 field_bc;
};
struct Data_func_ov018_021df614_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 padding_21[1445];
    s16 field_5c6;
    u8 padding_5c8[2244];
    u32 field_e8c;
    u32 field_e90;
    u8 padding_e94[8];
    u16 field_e9c;
    u8 padding_e9e[2];
    u16 field_ea0;
    u16 field_ea2;
    u16 field_ea4;
    u8 padding_ea6[2];
    u8 field_ea8;
    u8 padding_ea9[7];
    u32 field_eb0;
    u8 padding_eb4[10996];
    u8 field_39a8;
    u8 field_39a9;
    u8 padding_39aa[370];
    u32 field_3b1c;
    u32 field_3b20;
    u8 padding_3b24[8];
    u16 field_3b2c;
    u8 padding_3b2e[2];
    u16 field_3b30;
    u16 field_3b32;
    u16 field_3b34;
    u8 padding_3b36[2];
    u8 field_3b38;
    u8 padding_3b39[3];
    u32 field_3b3c;
    u32 field_3b40;
    u32 field_3b44;
    u8 padding_3b48[84];
    u32 field_3b9c;
    u32 field_3ba0;
    u8 padding_3ba4[17004];
    u8 field_7e10;
    u8 field_7e11;
    u8 padding_7e12[370];
    u32 field_7f84;
    u32 field_7f88;
    u8 padding_7f8c[8];
    u16 field_7f94;
    u8 padding_7f96[2];
    u16 field_7f98;
    u16 field_7f9a;
    u16 field_7f9c;
    u8 padding_7f9e[2];
    u8 field_7fa0;
    u8 padding_7fa1[3];
    u32 field_7fa4;
    u32 field_7fa8;
    u32 field_7fac;
    u8 padding_7fb0[84];
    u32 field_8004;
    u32 field_8008;
    u8 padding_800c[604];
    u32 field_8268;
    u32 field_826c;
    u32 field_8270;
    u8 padding_8274[1];
    u8 field_8275;
};
struct Data_func_ov018_021dfb44_arg0 {
    u8 padding_0[4076];
    u16 field_fec;
    u8 padding_fee[50];
    u32 field_1020;
    u8 padding_1024[290];
    s16 field_1146;
    u8 padding_1148[20];
    s16 field_115c;
    u8 padding_115e[34];
    s16 field_1180;
    u8 padding_1182[14];
    u32 field_1190;
    u8 padding_1194[28884];
    u32 field_8268;
    u32 field_826c;
    u32 field_8270;
    u8 field_8274;
    u8 field_8275;
};
struct Data_func_ov018_021dfb44_arg1 {
    u8 padding_0[164];
    u32 field_a4;
    u32 field_a8;
};
struct Data_func_ov018_021dfb8c_arg0 {
    u8 padding_0[88];
    u32 field_58;
    u8 padding_5c[816];
    u32 field_38c;
    u8 padding_390[32472];
    u32 field_8268;
    u32 field_826c;
    u32 field_8270;
    u8 field_8274;
    u8 field_8275;
    u8 padding_8276[2];
    u32 field_8278;
    u32 field_827c;
    s32 field_8280;
};
struct Data_func_ov018_021dfb8c_arg1 {
    u8 padding_0[164];
    u32 field_a4;
    u32 field_a8;
};
struct Data_func_ov018_021dfe80_arg0 {
    u8 padding_0[220];
    u32 field_dc;
    u32 field_e0;
    u32 field_e4;
    u8 padding_e8[4];
    u16 field_ec;
    u8 padding_ee[2];
    s32 field_f0;
    s32 field_f4;
    s32 field_f8;
    s32 field_fc;
    u8 padding_100[20];
    u16 field_114;
    u8 padding_116[2];
    s32 field_118;
    s32 field_11c;
    s32 field_120;
    s32 field_124;
    u8 padding_128[33096];
    u32 field_8270;
    u8 field_8274;
};
struct Data_func_ov018_021dff6c_arg1 {
    u8 padding_0[20];
    s16 field_14;
    u8 padding_16[166];
    u8 field_bc;
};
struct Data_func_ov018_021dff6c_arg0 {
    u8 padding_0[224];
    u32 field_e0;
    u8 padding_e4[8];
    u16 field_ec;
    u8 padding_ee[2];
    s32 field_f0;
    s32 field_f4;
    s32 field_f8;
    s32 field_fc;
    u8 padding_100[20];
    u16 field_114;
    u8 padding_116[2];
    s32 field_118;
    s32 field_11c;
    s32 field_120;
    s32 field_124;
    u8 padding_128[3780];
    u16 field_fec;
    u8 padding_fee[14];
    u32 field_ffc;
    u32 field_1000;
    u8 padding_1004[8];
    u16 field_100c;
    u8 padding_100e[2];
    u16 field_1010;
    u16 field_1012;
    u16 field_1014;
    u8 padding_1016[2];
    u8 field_1018;
    u8 padding_1019[7];
    u32 field_1020;
    u8 padding_1024[290];
    s16 field_1146;
    u8 padding_1148[20];
    s16 field_115c;
    u8 padding_115e[14];
    u32 field_116c;
    u32 field_1170;
    u8 padding_1174[8];
    u16 field_117c;
    u8 padding_117e[2];
    s16 field_1180;
    u16 field_1182;
    u16 field_1184;
    u8 padding_1186[2];
    u8 field_1188;
    u8 padding_1189[7];
    u32 field_1190;
    u8 padding_1194[28884];
    u32 field_8268;
    u32 field_826c;
    u32 field_8270;
    u8 field_8274;
};
struct Data_func_ov018_021e01e4_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[140];
    u32 field_eb8;
    u32 field_ebc;
    u8 padding_ec0[8];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[5384];
    u32 field_23d8;
    u8 padding_23dc[742];
    s16 field_26c2;
    u8 padding_26c4[3832];
    u8 field_35bc;
    u8 padding_35bd[11];
    u8 field_35c8;
    u8 padding_35c9[355];
    u8 field_372c;
    u8 padding_372d[11];
    u8 field_3738;
    u8 padding_3739[355];
    u8 field_389c;
    u8 padding_389d[11];
    u8 field_38a8;
    u8 padding_38a9[4835];
    u8 field_4b8c;
    u8 padding_4b8d[3];
    u32 field_4b90;
    u32 field_4b94;
    u8 field_4b98;
    u8 padding_4b99[7];
    u16 field_4ba0;
    u8 padding_4ba2[2];
    u16 field_4ba4;
    u16 field_4ba6;
    u16 field_4ba8;
    u8 padding_4baa[2];
    u8 field_4bac;
    u8 padding_4bad[7];
    u32 field_4bb4;
    u8 padding_4bb8[16];
    u32 field_4bc8;
    u32 field_4bcc;
    u8 padding_4bd0[272];
    u32 field_4ce0;
    u8 padding_4ce4[24];
    u8 field_4cfc;
    u8 field_4cfd;
    u8 padding_4cfe[2];
    u32 field_4d00;
    u32 field_4d04;
    u8 field_4d08;
    u8 padding_4d09[7];
    u16 field_4d10;
    u8 padding_4d12[2];
    u16 field_4d14;
    u16 field_4d16;
    u16 field_4d18;
    u8 padding_4d1a[2];
    u8 field_4d1c;
    u8 padding_4d1d[7];
    u32 field_4d24;
    u8 padding_4d28[290];
    s16 field_4e4a;
    u8 padding_4e4c[22];
    u16 field_4e62;
    u8 padding_4e64[12];
    u32 field_4e70;
    u32 field_4e74;
    u8 field_4e78;
    u8 padding_4e79[7];
    u16 field_4e80;
    u8 padding_4e82[2];
    u16 field_4e84;
    u16 field_4e86;
    u16 field_4e88;
    u8 padding_4e8a[2];
    u8 field_4e8c;
    u8 padding_4e8d[7];
    u32 field_4e94;
    u8 padding_4e98[325];
    u8 field_4fdd;
    u8 padding_4fde[194];
    u32 field_50a0;
    u8 padding_50a4[12];
    u32 field_50b0;
    u8 padding_50b4[72];
    s16 field_50fc;
    u8 padding_50fe[274];
    u32 field_5210;
    u8 padding_5214[12];
    u32 field_5220;
    u8 padding_5224[72];
    s16 field_526c;
    u8 padding_526e[156934];
    u32 field_2b774;
};
struct Data_func_ov018_021e272c_arg0 {
    u8 padding_0[9412];
    u8 field_24c4;
};
struct Data_func_ov018_021e47a4_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov018_021e47a4_arg0_field19c {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov018_021e47a4_arg0_fieldedc {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov018_021e47a4_arg0 {
    u8 padding_0[56];
    struct Data_func_ov018_021e47a4_arg0_field38 * field_38;
    u8 padding_3c[212];
    u32 field_110;
    u32 field_114;
    u8 padding_118[132];
    struct Data_func_ov018_021e47a4_arg0_field19c * field_19c;
    u8 padding_1a0[3388];
    struct Data_func_ov018_021e47a4_arg0_fieldedc * field_edc;
    u8 padding_ee0[412];
    u32 field_107c;
    u32 field_1080;
    u8 padding_1084[4796];
    u32 field_2340;
    u32 field_2344;
    u32 field_2348;
    u32 field_234c;
    u8 padding_2350[24];
    u32 field_2368;
    u32 field_236c;
    u32 field_2370;
    u32 field_2374;
    u8 padding_2378[24];
    u32 field_2390;
    u16 field_2394;
    u16 field_2396;
    u16 field_2398;
    u8 padding_239a[302];
    u32 field_24c8;
    u32 field_24cc;
    u8 padding_24d0[8];
    u32 field_24d8;
    u32 field_24dc;
    u8 padding_24e0[12];
    u32 field_24ec;
    u16 field_24f0;
    u16 field_24f2;
    u16 field_24f4;
    u8 padding_24f6[10];
    u32 field_2500;
    u16 field_2504;
    u16 field_2506;
    u16 field_2508;
    u8 padding_250a[10];
    u32 field_2514;
    u16 field_2518;
    u16 field_251a;
    u16 field_251c;
    u8 padding_251e[174734];
    u8 field_2cfac;
};
struct Data_func_ov018_021e68f0_arg0_field50a0 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021e68f0_arg0_field5210 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021e68f0_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[48];
    u32 field_e5c;
    u8 padding_e60[88];
    u32 field_eb8;
    u32 field_ebc;
    u8 padding_ec0[8];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[5384];
    u32 field_23d8;
    u8 padding_23dc[742];
    s16 field_26c2;
    u8 padding_26c4[3832];
    u8 field_35bc;
    u8 padding_35bd[11];
    u8 field_35c8;
    u8 padding_35c9[355];
    u8 field_372c;
    u8 padding_372d[11];
    u8 field_3738;
    u8 padding_3739[355];
    u8 field_389c;
    u8 padding_389d[11];
    u8 field_38a8;
    u8 padding_38a9[4835];
    u8 field_4b8c;
    u8 padding_4b8d[3];
    u32 field_4b90;
    u32 field_4b94;
    u8 field_4b98;
    u8 padding_4b99[7];
    u16 field_4ba0;
    u8 padding_4ba2[2];
    u16 field_4ba4;
    u16 field_4ba6;
    u16 field_4ba8;
    u8 padding_4baa[2];
    u8 field_4bac;
    u8 padding_4bad[7];
    u32 field_4bb4;
    u8 padding_4bb8[16];
    u32 field_4bc8;
    u32 field_4bcc;
    u8 padding_4bd0[272];
    u32 field_4ce0;
    u8 padding_4ce4[24];
    u8 field_4cfc;
    u8 field_4cfd;
    u8 padding_4cfe[2];
    u32 field_4d00;
    u32 field_4d04;
    u8 field_4d08;
    u8 padding_4d09[7];
    u16 field_4d10;
    u8 padding_4d12[2];
    u16 field_4d14;
    u16 field_4d16;
    u16 field_4d18;
    u8 padding_4d1a[2];
    u8 field_4d1c;
    u8 padding_4d1d[7];
    u32 field_4d24;
    u8 padding_4d28[152];
    u32 field_4dc0;
    u8 padding_4dc4[12];
    u32 field_4dd0;
    u8 padding_4dd4[72];
    s16 field_4e1c;
    u8 padding_4e1e[44];
    s16 field_4e4a;
    u8 padding_4e4c[22];
    u16 field_4e62;
    u8 padding_4e64[12];
    u32 field_4e70;
    u32 field_4e74;
    u8 field_4e78;
    u8 padding_4e79[7];
    u16 field_4e80;
    u8 padding_4e82[2];
    u16 field_4e84;
    u16 field_4e86;
    u16 field_4e88;
    u8 padding_4e8a[2];
    u8 field_4e8c;
    u8 padding_4e8d[7];
    u32 field_4e94;
    u8 padding_4e98[325];
    u8 field_4fdd;
    u8 padding_4fde[194];
    struct Data_func_ov018_021e68f0_arg0_field50a0 * field_50a0;
    u8 padding_50a4[12];
    u32 field_50b0;
    u8 padding_50b4[72];
    s16 field_50fc;
    u8 padding_50fe[274];
    struct Data_func_ov018_021e68f0_arg0_field5210 * field_5210;
    u8 padding_5214[12];
    u32 field_5220;
    u8 padding_5224[72];
    s16 field_526c;
    u8 padding_526e[156934];
    u32 field_2b774;
};
struct Data_func_ov018_021eadfc_arg0_field5210 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov018_021eadfc_arg0 {
    u8 padding_0[20066];
    u16 field_4e62;
    u8 padding_4e64[940];
    struct Data_func_ov018_021eadfc_arg0_field5210 * field_5210;
    u8 padding_5214[12];
    u32 field_5220;
    u8 padding_5224[72];
    s16 field_526c;
    u8 padding_526e[156934];
    u32 field_2b774;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021fb120;
extern M2C_UNK target_021fb128;
extern M2C_UNK target_02207820;
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2760;
extern struct Data_RandomRangeInclusive_01ff8090_arg0 target_01ffe200;
extern struct Data_func_02004f40_arg0 target_020c975c;
extern u32 target_021a2c48;
extern "C" s32 RandomRangeInclusive_01ff8090(struct Data_RandomRangeInclusive_01ff8090_arg0 *, s32, s32);
extern "C" s32 NNS_SndArcPlayerStartSeqArcEx(struct Data_NNS_SndArcPlayerStartSeqArcEx_arg0_field0 **, s32, s32, s32, s32, s32);
extern "C" s32 DynamicCast(u32 *, M2C_UNK *, M2C_UNK *, s32);
extern "C" u8 * _s32_div_f(s32, s32);
extern "C" void * ToggleSoundSubPanel(struct Data_func_ov018_021e68f0_arg0 *, u32 *);
extern "C" void FreeHeapLocked(void);
extern "C" void SetDefaultParams(struct Data_SetDefaultParams_arg0 *);
extern "C" void PlaySoundEffect(void *, s32);
extern "C" void ReleaseTileBuffer(struct Data_ReleaseTileBuffer_arg0 *);
extern "C" void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);
extern "C" void StartWidgetMotionDefault(struct Data_StartWidgetMotionDefault_arg0 *, u8, s32, s32, s32, s32);
extern "C" void StartWidgetMotion(struct Data_StartWidgetMotion_arg0 *, u8, u8, s32, s32, s32, s32);
extern "C" void PushAnimationKeyframe(struct Data_PushAnimationKeyframe_arg0 *, u16, s16, s16, s16, u8, u8, s16);
extern "C" void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern "C" void SetWidgetPosition(struct Data_SetWidgetPosition_arg0 *, s16, s16);
extern "C" void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
extern "C" void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
extern "C" void OpenFileOrPanic(struct Data_OpenFileOrPanic_arg0 *);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void NNS_SndPlayerSetVolume(u32 *, s8);
extern "C" void SndPlayerSetTrackPan(struct Data_SndPlayerSetTrackPan_arg0_field0 **, s32, s8);
extern "C" void NNS_SndPlayerSetTempoRatio(struct Data_NNS_SndPlayerSetTempoRatio_arg0_field0 **, u16);
extern "C" void CopySoundTrackIcon(struct Data_func_ov018_021dee6c_arg0 *, struct Data_func_ov018_021dee6c_arg1 *);
extern "C" void SelectTrackInstrument(struct Data_func_ov018_021defe8_arg0 *, struct Data_func_ov018_021defe8_arg1 *);
extern "C" void RefreshSongEditorTileStrip(struct Data_func_ov018_021dfe80_arg0 *);
extern "C" void AnimateSoundSlotSelection(struct Data_func_ov018_021dff6c_arg0 *, struct Data_func_ov018_021dff6c_arg1 *);
extern "C" void UpdateTrackSelectorSprite(struct Data_func_ov018_021eadfc_arg0 *);


struct CallTable9 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); };
extern "C" void ReleaseSoundEditorResources_021e47a4(struct Data_func_ov018_021e47a4_arg0 *arg0) {
    DestroySceneWidgetResources();
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_3c[0xAC] + 0x2400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_3c[0xC0] + 0x2400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_1a0[0x370] + 0x2000));
    ((CallTable9 *)((u8 *)arg0 + 0x38))->method9();
    if (arg0->field_24c8 != 0) {
        FreeHeapLocked();
        arg0->field_24c8 = 0;
    }
    if (arg0->field_24cc != 0) {
        FreeHeapLocked();
        arg0->field_24cc = 0;
    }
    if (arg0->field_24d8 != 0) {
        FreeHeapLocked();
        arg0->field_24d8 = 0;
    }
    if (arg0->field_24dc != 0) {
        FreeHeapLocked();
        arg0->field_24dc = 0;
    }
    SetDefaultParams((struct Data_SetDefaultParams_arg0 *) &target_020c975c);
    OpenFileOrPanic((struct Data_OpenFileOrPanic_arg0 *) (&arg0->padding_1a0[0x1D8] + 0x2BC00));
    FreeResourceSlot(&target_021a2760, 0x12);
    FreeResourceSlot(&target_021a2760, 0x13);
    M2C_FIELD(&target_021a2b3c, u8 *, 5) = (u8) (M2C_FIELD(&target_021a2b3c, u8 *, 5) & ~0x20);
}