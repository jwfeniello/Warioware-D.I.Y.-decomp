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
