/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GX_DisableBankForOBJExtPltt main_02090dfc_usa_m2c
#define GX_ResetBankForSubOBJExtPltt main_02090ca8_usa_m2c
#define GX_DisableBankForBGExtPltt main_02090dd8_usa_m2c
#define GX_DisableBankForSubOBJ main_02090e98_usa_m2c
#define GX_DisableBankForSubBG main_02090e84_usa_m2c
#define GX_DisableBankForSubOBJExtPltt main_02090ed4_usa_m2c
#define GX_GetBankForSubOBJ main_02090f2c_usa_m2c
#define GX_DisableBankForTex main_02090e20_usa_m2c
#define GX_DisableBankForARM7 main_02090e5c_usa_m2c
#define GX_DisableBankForOBJ main_02090dc4_usa_m2c
#define GX_DisableBankForBG main_02090db0_usa_m2c
#define GX_GetBankForSubBG main_02090f1c_usa_m2c
#define G2x_ChangeBlendBrightness_ main_02091460_usa_m2c
#define GX_GetBankForBG main_02090efc_usa_m2c
#define GX_DisableBankForSubBGExtPltt main_02090eac_usa_m2c
#define GX_DisableBankForClearImage main_02090e48_usa_m2c
#define G2x_SetBlendBrightnessExt_ main_02091418_usa_m2c
#define GX_DisableBankForTexPltt main_02090e34_usa_m2c
#define GX_DisableBankForLCDC main_02090e70_usa_m2c
#define GX_GetBankForOBJ main_02090f0c_usa_m2c
#define disableBankForX_ target_02090cd0
#define gGXState target_021d45a0
#define gGXBanksSubObjExtPalette target_021d45b8
#define gGXBanksBg target_021d45a2
#define gGXBanksObj target_021d45a4
#define gGXBanksArm7 target_021d45a6
#define gGXBanksTexture target_021d45a8
#define gGXBanksTexturePalette target_021d45aa
#define gGXBanksClearImage target_021d45ac
#define gGXBanksBgExtPalette target_021d45ae
#define gGXBanksObjExtPalette target_021d45b0
#define gGXBanksSubBg target_021d45b2
#define gGXBanksSubObj target_021d45b4
#define gGXBanksSubBgExtPalette target_021d45b6
#define resetBankForX_ target_02090bf0
/* NAMES END */
#include "wwdiy/nitro_libs.h"

#define REG_DISPCNT REG32(0x04000000)
#define REG_DISPCNT_SUB REG32(0x04001000)
#define DISPCNT_BG_EXT_PALETTE 0x40000000
#define DISPCNT_OBJ_EXT_PALETTE 0x80000000

extern GXState gGXState;
/* Its fields under their own names, as the code addresses them. */
extern u16 gGXBanksBg;
extern u16 gGXBanksObj;
extern u16 gGXBanksArm7;
extern u16 gGXBanksTexture;
extern u16 gGXBanksTexturePalette;
extern u16 gGXBanksClearImage;
extern u16 gGXBanksBgExtPalette;
extern u16 gGXBanksObjExtPalette;
extern u16 gGXBanksSubBg;
extern u16 gGXBanksSubObj;
extern u16 gGXBanksSubBgExtPalette;
extern u16 gGXBanksSubObjExtPalette;

extern u16 resetBankForX_(u16 *banks);
extern u16 disableBankForX_(u16 *banks);

/* The GX_DisableBankFor... functions take the VRAM banks of one use away and
 * switch them off; they return which banks these were. The extended palettes
 * are switched off in the display control first. GX_ResetBankFor... leaves the
 * banks mapped for the CPU instead. */

u16 GX_DisableBankForOBJExtPltt(void) {
    REG_DISPCNT &= ~DISPCNT_OBJ_EXT_PALETTE;
    return disableBankForX_(&gGXBanksObjExtPalette);
}

u16 GX_ResetBankForSubOBJExtPltt(void) {
    REG_DISPCNT_SUB &= ~DISPCNT_OBJ_EXT_PALETTE;
    return resetBankForX_(&gGXBanksSubObjExtPalette);
}

u16 GX_DisableBankForBGExtPltt(void) {
    REG_DISPCNT &= ~DISPCNT_BG_EXT_PALETTE;
    return disableBankForX_(&gGXBanksBgExtPalette);
}

u16 GX_DisableBankForSubOBJ(void) {
    return disableBankForX_(&gGXBanksSubObj);
}

u16 GX_DisableBankForSubBG(void) {
    return disableBankForX_(&gGXBanksSubBg);
}

u16 GX_DisableBankForSubOBJExtPltt(void) {
    REG_DISPCNT_SUB &= ~DISPCNT_OBJ_EXT_PALETTE;
    return disableBankForX_(&gGXBanksSubObjExtPalette);
}

/* The VRAM banks of the sub screen's sprites. */
u16 GX_GetBankForSubOBJ(void) {
    return gGXState.subObj;
}

u16 GX_DisableBankForTex(void) {
    return disableBankForX_(&gGXBanksTexture);
}

u16 GX_DisableBankForARM7(void) {
    return disableBankForX_(&gGXBanksArm7);
}

u16 GX_DisableBankForOBJ(void) {
    return disableBankForX_(&gGXBanksObj);
}

u16 GX_DisableBankForBG(void) {
    return disableBankForX_(&gGXBanksBg);
}

/* The VRAM banks of the sub screen's backgrounds. */
u16 GX_GetBankForSubBG(void) {
    return gGXState.subBg;
}

/* The blending registers of one screen. */
typedef struct BlendRegisters {
    u16 control;                   /* BLDCNT: planes and effect */
    u16 alpha;                     /* BLDALPHA: two weights of 0-16 */
    u16 brightness;                /* BLDY: 0-16 */
} BlendRegisters;
#define BLEND_EFFECT 0xC0
#define BLEND_BRIGHTER 0x80
#define BLEND_DARKER 0xC0

/* Changes how much a screen is brightened (above 0) or darkened (below 0);
 * the planes stay. */
void G2x_ChangeBlendBrightness_(BlendRegisters *blend, int brightness) {
    u16 control = blend->control;
    int effect = control & BLEND_EFFECT;

    if (brightness < 0) {
        if (effect == BLEND_BRIGHTER) {
            blend->control = control & ~BLEND_EFFECT | BLEND_DARKER;
        }
        blend->brightness = -brightness;
        return;
    }
    if (effect == BLEND_DARKER) {
        blend->control = control & ~BLEND_EFFECT | BLEND_BRIGHTER;
    }
    blend->brightness = brightness;
}

/* The VRAM banks of the main screen's backgrounds. */
u16 GX_GetBankForBG(void) {
    return gGXState.bg;
}

u16 GX_DisableBankForSubBGExtPltt(void) {
    REG_DISPCNT_SUB &= ~DISPCNT_BG_EXT_PALETTE;
    return disableBankForX_(&gGXBanksSubBgExtPalette);
}

u16 GX_DisableBankForClearImage(void) {
    return disableBankForX_(&gGXBanksClearImage);
}

/* Brightens or darkens planes; see-through sprites blend with the planes of
 * `secondPlanes` by the two weights. */
void G2x_SetBlendBrightnessExt_(BlendRegisters *blend, int firstPlanes, int secondPlanes, int weight1, int weight2,
                                int brightness) {
    blend->alpha = weight1 | (weight2 << 8);
    if (brightness < 0) {
        blend->control = firstPlanes | BLEND_DARKER | (secondPlanes << 8);
        blend->brightness = -brightness;
        return;
    }
    blend->control = firstPlanes | BLEND_BRIGHTER | (secondPlanes << 8);
    blend->brightness = brightness;
}

u16 GX_DisableBankForTexPltt(void) {
    return disableBankForX_(&gGXBanksTexturePalette);
}

/* Takes away the banks that are mapped for the CPU. */
u16 GX_DisableBankForLCDC(void) {
    return disableBankForX_(&gGXState.lcdc);
}

/* The VRAM banks of the main screen's sprites. */
u16 GX_GetBankForOBJ(void) {
    return gGXState.obj;
}
