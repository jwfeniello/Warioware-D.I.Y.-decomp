/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshGraphicsCanvasControls ov017_021ef030_usa_paired_context_v0
#define SetControlVisibility target_0200ea20
#define IsSceneModeInRange3To5 target_021e3080
#define _s32_div_f target_020b3f68
#define SetSpriteAnimationIndex target_0200aa2c
#define CloseControlIfOpen target_0200e4a4
#define SetEntryAnimation target_02011960
#define PositionGraphicsToolCursor_021f35e0 target_021f35e0
#define UpdateGraphicsMenuObjects target_021f3ae8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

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
struct Data_CloseControlIfOpen_arg0 {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[4];
    u8 field_2c;
    u8 padding_2d[15];
    s16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[3];
    void * field_44;
    u32 field_48;
    u8 padding_4c[12];
    u32 field_58;
    u8 padding_5c[72];
    u32 field_a4;
    s32 field_a8;
    u32 field_ac;
    s32 field_b0;
    u32 field_b4;
    s32 field_b8;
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
struct Data_func_ov017_021ef030_arg0_field973c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov017_021ef030_arg0 {
    u8 padding_0[9412];
    u8 field_24c4;
    u8 padding_24c5[111];
    u32 field_2534;
    u8 padding_2538[1664];
    u8 field_2bb8;
    u8 padding_2bb9[1347];
    u8 field_30fc;
    u8 padding_30fd[1115];
    u8 field_3558;
    u8 padding_3559[371];
    u8 field_36cc;
    u8 padding_36cd[1115];
    u8 field_3b28;
    u8 padding_3b29[3579];
    u8 field_4924;
    u8 padding_4925[2091];
    u8 field_5150;
    u8 padding_5151[2091];
    u8 field_597c;
    u8 padding_597d[975];
    u8 field_5d4c;
    u8 padding_5d4d[2091];
    u8 field_6578;
    u8 padding_6579[5415];
    u16 field_7aa0;
    u16 field_7aa2;
    u8 padding_7aa4[8];
    u8 field_7aac;
    u8 field_7aad;
    u8 padding_7aae[10];
    u8 field_7ab8;
    u8 padding_7ab9[367];
    u8 field_7c28;
    u8 padding_7c29[4323];
    u8 field_8d0c;
    u8 padding_8d0d[911];
    u32 field_909c;
    u8 padding_90a0[24];
    u8 field_90b8;
    u8 field_90b9;
    u8 padding_90ba[10];
    u8 field_90c4;
    u8 padding_90c5[15];
    s16 field_90d4;
    u8 padding_90d6[2];
    u8 field_90d8;
    u8 padding_90d9[7];
    u32 field_90e0;
    u8 padding_90e4[12];
    u32 field_90f0;
    u8 padding_90f4[72];
    u32 field_913c;
    s32 field_9140;
    u32 field_9144;
    s32 field_9148;
    u32 field_914c;
    s32 field_9150;
    u8 padding_9154[40];
    u32 field_917c;
    u8 padding_9180[12];
    u32 field_918c;
    u8 padding_9190[72];
    s16 field_91d8;
    u8 padding_91da[44];
    s16 field_9206;
    u8 padding_9208[1136];
    u8 field_9678;
    u8 field_9679;
    u8 padding_967a[10];
    u8 field_9684;
    u8 padding_9685[183];
    struct Data_func_ov017_021ef030_arg0_field973c * field_973c;
    u8 padding_9740[12];
    u32 field_974c;
    u8 padding_9750[72];
    s16 field_9798;
    u8 padding_979a[4874];
    u8 field_aaa4;
    u8 padding_aaa5[367];
    u8 field_ac14;
    u8 padding_ac15[367];
    u8 field_ad84;
    u8 padding_ad85[367];
    u8 field_aef4;
    u8 padding_aef5[367];
    u8 field_b064;
    u8 padding_b065[735];
    u8 field_b344;
    u8 padding_b345[1079];
    u16 field_b77c;
    u16 field_b77e;
    u8 padding_b780[8];
    u8 field_b788;
    u8 field_b789;
    u8 padding_b78a[354];
    u16 field_b8ec;
    u16 field_b8ee;
    u8 padding_b8f0[8];
    u8 field_b8f8;
    u8 field_b8f9;
    u8 padding_b8fa[354];
    u16 field_ba5c;
    u16 field_ba5e;
    u8 padding_ba60[8];
    u8 field_ba68;
    u8 field_ba69;
    u8 padding_ba6a[354];
    u16 field_bbcc;
    u16 field_bbce;
    u8 padding_bbd0[8];
    u8 field_bbd8;
    u8 field_bbd9;
    u8 padding_bbda[366];
    u8 field_bd48;
    u8 field_bd49;
    u8 padding_bd4a[9262];
    u8 field_e178;
    u8 field_e179;
    u8 padding_e17a[366];
    u8 field_e2e8;
    u8 field_e2e9;
    u8 padding_e2ea[3138];
    u32 field_ef2c;
    u8 padding_ef30[16];
    u8 field_ef40;
    u8 field_ef41;
    u8 padding_ef42[58];
    u32 field_ef7c;
    u32 field_ef80;
    u8 padding_ef84[8372];
    u8 field_11038;
    u8 field_11039;
    u8 padding_1103a[194];
    u32 field_110fc;
    u8 padding_11100[12];
    u32 field_1110c;
    u8 padding_11110[72];
    s16 field_11158;
    u8 padding_1115a[78];
    u8 field_111a8;
    u8 field_111a9;
    u8 padding_111aa[366];
    u8 field_11318;
    u8 field_11319;
    u8 padding_1131a[354];
    u16 field_1147c;
    u16 field_1147e;
    u8 padding_11480[8];
    u8 field_11488;
    u8 field_11489;
    u8 padding_1148a[286];
    s16 field_115a8;
    u8 padding_115aa[44534];
    u8 field_1c3a0;
    u8 field_1c3a1;
    u8 padding_1c3a2[366];
    u8 field_1c510;
    u8 field_1c511;
    u8 padding_1c512[2174];
    u32 field_1cd90;
    u8 padding_1cd94[8];
    u8 field_1cd9c;
    u8 padding_1cd9d[6];
    u8 field_1cda3;
    u8 padding_1cda4[4];
    u8 field_1cda8;
    u8 field_1cda9;
    u8 padding_1cdaa[37];
    u8 field_1cdcf;
    u8 padding_1cdd0[3956];
    u32 field_1dd44;
    u32 field_1dd48;
    u8 padding_1dd4c[8];
    u32 field_1dd54;
    u32 field_1dd58;
    u32 field_1dd5c;
    u32 field_1dd60;
    u8 padding_1dd64[52];
    u32 field_1dd98;
    u8 padding_1dd9c[64];
    s32 field_1dddc;
    s32 field_1dde0;
    u8 padding_1dde4[16];
    u32 field_1ddf4;
};
struct Data_func_ov017_021f35e0_arg0 {
    u8 padding_0[31392];
    u16 field_7aa0;
    u16 field_7aa2;
    u8 padding_7aa4[8];
    u8 field_7aac;
    u8 field_7aad;
    u8 padding_7aae[90950];
    u32 field_1ddf4;
};
struct Data_func_ov017_021f3ae8_arg0_field110fc {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov017_021f3ae8_arg0 {
    u8 padding_0[61228];
    u32 field_ef2c;
    u8 padding_ef30[16];
    u8 field_ef40;
    u8 field_ef41;
    u8 padding_ef42[58];
    u32 field_ef7c;
    u32 field_ef80;
    u8 padding_ef84[8372];
    u8 field_11038;
    u8 field_11039;
    u8 padding_1103a[194];
    struct Data_func_ov017_021f3ae8_arg0_field110fc * field_110fc;
    u8 padding_11100[12];
    u32 field_1110c;
    u8 padding_11110[72];
    s16 field_11158;
    u8 padding_1115a[78];
    u8 field_111a8;
    u8 field_111a9;
    u8 padding_111aa[366];
    u8 field_11318;
    u8 field_11319;
    u8 padding_1131a[354];
    s16 field_1147c;
    s16 field_1147e;
    u8 padding_11480[8];
    u8 field_11488;
    u8 field_11489;
    u8 padding_1148a[22];
    s16 field_114a0;
    s16 field_114a2;
    u8 padding_114a4[12];
    u32 field_114b0;
    u8 padding_114b4[152];
    u32 field_1154c;
    u8 padding_11550[12];
    u32 field_1155c;
    u8 padding_11560[72];
    s16 field_115a8;
    u8 padding_115aa[47078];
    u32 field_1cd90;
    u8 padding_1cd94[8];
    u8 field_1cd9c;
    u8 padding_1cd9d[11];
    u8 field_1cda8;
    u8 field_1cda9;
};

extern s32 target_021a2c94;
extern u32 target_021a2bb4;
s32 IsSceneModeInRange3To5(void *);
u8 * _s32_div_f(s32, s32);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void CloseControlIfOpen(struct Data_CloseControlIfOpen_arg0 *);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
void PositionGraphicsToolCursor_021f35e0(struct Data_func_ov017_021f35e0_arg0 *);
void UpdateGraphicsMenuObjects(struct Data_func_ov017_021f3ae8_arg0 *, s32);

typedef struct { u8 d[0x174]; } Widget174;
typedef struct { u8 d[0x170]; } Widget170;
#define W(off) ((struct Data_SetControlVisibility_arg0 *)(&a->padding_0[0] + (off)))
void RefreshGraphicsCanvasControls(struct Data_func_ov017_021ef030_arg0 *a) {
    s32 offY, offX, halfY, halfX, w, h, scale, fitY, fitX;
    s32 i;

    h = a->field_1dde0;
    scale = a->field_1dd98;
    offY = a->field_1dd60;
    halfY = ((s32)(a->field_1dd58 - offY) + (s32)_s32_div_f(h << 12, scale)) / 2;
    w = a->field_1dddc;
    offX = a->field_1dd5c;
    halfX = ((s32)(a->field_1dd54 - offX) + (s32)_s32_div_f(w << 12, scale)) / 2;
    fitY = h < (offY * scale) / 4096;
    fitX = w < (offX * scale) / 4096;
    for (i = 0; i < 10; i++) {
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *)&((Widget174 *)(&a->padding_0[0] + 0x2c74))[i], 1);
    }
    for (i = 0; i < 32; i++) {
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *)&((Widget170 *)(&a->padding_0[0] + 0x8f28))[i], 1);
    }
    SetControlVisibility(W(0xb768), fitY && M2C_FIELD(a, s32 *, 0x1DD68) != halfY);
    SetControlVisibility(W(0xb8d8), fitY && M2C_FIELD(a, s32 *, 0x1DD68) != (s32)a->field_1dd58 - halfY);
    SetControlVisibility(W(0xbbb8), fitX && M2C_FIELD(a, s32 *, 0x1DD64) != (s32)a->field_1dd54 - halfX);
    SetControlVisibility(W(0xba48), fitX && M2C_FIELD(a, s32 *, 0x1DD64) != halfX);
    a->field_b77c = a->field_1dd44 + 0x80;
    a->field_b77e = 0x62 - a->field_1dde0 / 2 + a->field_1dd48;
    a->field_b8ec = a->field_1dd44 + 0x80;
    a->field_b8ee = a->field_1dde0 / 2 + 0x5E + a->field_1dd48;
    a->field_ba5c = 0x82 - a->field_1dddc / 2 + a->field_1dd44;
    a->field_ba5e = a->field_1dd48 + 0x60;
    a->field_bbcc = a->field_1dddc / 2 + 0x7E + a->field_1dd44;
    a->field_bbce = a->field_1dd48 + 0x60;
    SetControlVisibility(W(0x9098), a->field_24c4 == 0);
    if (a->field_1cdcf != 0) {
        if (a->field_1cda3 == 0) {
            CloseControlIfOpen((struct Data_CloseControlIfOpen_arg0 *)W(0x9098));
        }
        SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)W(0x9098), 1, 0);
    }
    SetControlVisibility(W(0xbd28), target_021a2c94 == 1);
    PositionGraphicsToolCursor_021f35e0((struct Data_func_ov017_021f35e0_arg0 *)a);
    SetControlVisibility(W(0x1c380), target_021a2c94 == 1 || target_021a2c94 == 4);
    SetControlVisibility(W(0x1c4f0), target_021a2c94 == 4);
    a->field_2bb8 = (a->field_2bb8 & ~1) | 1;
    a->field_3558 = (a->field_3558 & ~1) | 1;
    a->field_30fc = (a->field_30fc & ~1) | 1;
    a->field_36cc = (a->field_36cc & ~1) | 1;
    a->field_3b28 &= ~1;
    a->field_4924 &= ~1;
    a->field_5150 &= ~1;
    a->field_597c &= ~1;
    a->field_5d4c &= ~1;
    a->field_6578 = (a->field_6578 & ~1) | 1;
    a->field_7ab8 = (a->field_7ab8 & ~1) | 1;
    a->field_7c28 &= ~1;
    a->field_8d0c &= ~1;
    for (i = 0; i < 32; i++) {
        ((Widget170 *)(&a->padding_0[0] + 0x8f28))[i].d[0x2c] &= ~1;
    }
    if (a->field_1cdcf == 0 || a->field_1cda3 != 0) {
        a->field_90c4 = (a->field_90c4 & ~1) | 1;
    }
    a->field_ad84 = (a->field_ad84 & ~1) | 1;
    a->field_aaa4 = (a->field_aaa4 & ~1) | 1;
    a->field_ac14 = (a->field_ac14 & ~1) | 1;
    a->field_aef4 = (a->field_aef4 & ~1) | ((IsSceneModeInRange3To5(a) == 0) & 1);
    a->field_b064 = (a->field_b064 & ~1) | (IsSceneModeInRange3To5(a) & 1);
    a->field_b344 = (a->field_b344 & ~1) | 1;
    if (a->field_1cd9c == 0 &&
        target_021a2bb4 >= (a->field_2534 >> 1) - ((target_021a2c94 == 2 || target_021a2c94 == 5) ? 1 : 2)) {
        SetControlVisibility(W(0x9658), 1);
        SetSpriteAnimationIndex((struct Data_SetSpriteAnimationIndex_arg0 *)W(0x9720), 0x5F);
        a->field_9678 &= ~0x80;
        a->field_9684 = (a->field_9684 & ~1) | 1;
    } else {
        a->field_9684 &= ~1;
    }
    SetControlVisibility(W(0xe2c8), 0);
    SetControlVisibility(W(0xe158), 0);
    UpdateGraphicsMenuObjects((struct Data_func_ov017_021f3ae8_arg0 *)a, 0);
}
