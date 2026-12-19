/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GX_DispOff main_0208fd44_usa_m2c
#define GX_ResetBankForSubBGExtPltt main_02090c80_usa_m2c
#define GX_ResetBankForBGExtPltt main_02090c24_usa_m2c
#define resetBankForX_ main_02090bf0_usa_m2c
#define GX_ResetBankForOBJExtPltt main_02090c48_usa_m2c
#define GXx_SetMasterBrightness_ main_0208fe4c_usa_m2c
#define GX_ResetBankForTex main_02090c6c_usa_m2c
#define gGXDispOn target_020c7ca8
#define gGXDispMode target_021d459c
#define gGXState target_021d45a0
#define gGXBanksTexture target_021d45a8
#define gGXBanksBgExtPalette target_021d45ae
#define gGXBanksObjExtPalette target_021d45b0
#define gGXBanksSubBgExtPalette target_021d45b6
#define GX_VRAMCNT_SetLCDC_ target_0208fed4
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define resetBankForX__call target_02090bf0

#define REG_DISPCNT REG32(0x04000000)
#define REG_DISPCNT_SUB REG32(0x04001000)
#define DISPCNT_BG_EXT_PALETTE 0x40000000
#define DISPCNT_OBJ_EXT_PALETTE 0x80000000

extern u16 gGXDispOn;
extern u16 gGXDispMode;
extern GXState gGXState;
/* Its fields under their own names, as the code addresses them. */
extern u16 gGXBanksTexture;
extern u16 gGXBanksBgExtPalette;
extern u16 gGXBanksObjExtPalette;
extern u16 gGXBanksSubBgExtPalette;

extern void GX_VRAMCNT_SetLCDC_(u32 banks);
u16 resetBankForX__call(u16 *banks);

/* Switches the main screen off (it turns white) and remembers its mode for
 * GX_DispOn. */
void GX_DispOff(void) {
    u32 control = REG_DISPCNT;

    gGXDispOn = 0;
    gGXDispMode = (control & 0x30000) >> 16;
    REG_DISPCNT = control & ~0x30000;
}

/* The GX_ResetBankFor... functions take the VRAM banks of one use away and map
 * them for the CPU; they return which banks these were. The extended palettes
 * are switched off first. */

u16 GX_ResetBankForSubBGExtPltt(void) {
    REG_DISPCNT_SUB &= ~DISPCNT_BG_EXT_PALETTE;
    return resetBankForX__call(&gGXBanksSubBgExtPalette);
}

u16 GX_ResetBankForBGExtPltt(void) {
    REG_DISPCNT &= ~DISPCNT_BG_EXT_PALETTE;
    return resetBankForX__call(&gGXBanksBgExtPalette);
}

u16 resetBankForX_(u16 *banks) {
    u16 taken = *banks;

    *banks = 0;
    gGXState.lcdc |= taken;
    GX_VRAMCNT_SetLCDC_(taken);
    return taken;
}

u16 GX_ResetBankForOBJExtPltt(void) {
    REG_DISPCNT &= ~DISPCNT_OBJ_EXT_PALETTE;
    return resetBankForX__call(&gGXBanksObjExtPalette);
}

#define MASTER_BRIGHT_UP 0x4000
#define MASTER_BRIGHT_DOWN 0x8000

/* Writes MASTER_BRIGHT of one screen: -16 is black, 0 normal, 16 white. */
void GXx_SetMasterBrightness_(volatile u16 *masterBright, int brightness) {
    if (brightness == 0) {
        *masterBright = 0;
        return;
    }
    if (brightness > 0) {
        *masterBright = brightness | MASTER_BRIGHT_UP;
        return;
    }
    *masterBright = -brightness | MASTER_BRIGHT_DOWN;
}

u16 GX_ResetBankForTex(void) {
    return resetBankForX__call(&gGXBanksTexture);
}
