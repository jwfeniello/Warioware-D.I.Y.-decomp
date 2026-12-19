/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GXS_LoadBG0Char main_02091d24_usa_m2c
#define GX_LoadBG3Scr main_02091c64_usa_m2c
#define GX_LoadBG0Char main_02091cc4_usa_m2c
#define GX_LoadBG1Char main_02091d84_usa_m2c
#define GX_LoadBG2Scr main_02091c04_usa_m2c
#define GX_LoadBG1Scr main_02091b44_usa_m2c
#define GXS_LoadBG0Scr main_02091ae4_usa_m2c
#define GXS_LoadBG1Char main_02091de4_usa_m2c
#define GX_LoadBG3Char main_02091ea4_usa_m2c
#define GX_LoadBG2Char main_02091e44_usa_m2c
#define GXS_LoadBG1Scr main_02091ba4_usa_m2c
#define GX_BeginLoadOBJExtPltt main_0209205c_usa_m2c
#define G3X_SetClearColor main_02091670_usa_m2c
#define GXS_BeginLoadBGExtPltt main_02092154_usa_m2c
#define GXS_BeginLoadOBJExtPltt main_02092210_usa_m2c
#define gGXDefaultDma target_020c7cac
#define MI_DmaCopy32 target_02094f6c
#define MIi_CpuCopy32 target_02095540
#define gGXExtPlttLoad target_021d45bc
#define MI_DmaCopy16 target_0209505c
#define MIi_CpuCopy16 target_020954f0
#define GX_ResetBankForOBJExtPltt target_02090c48
#define GX_ResetBankForSubBGExtPltt target_02090c80
#define GX_ResetBankForSubOBJExtPltt target_02090ca8
#define G2S_GetBG0ScrPtr target_02090f70
#define G2_GetBG1ScrPtr target_02090f90
#define G2S_GetBG1ScrPtr target_02090fc4
#define G2_GetBG2ScrPtr target_02090fe4
#define G2_GetBG3ScrPtr target_020910dc
#define G2_GetBG0CharPtr target_020911d4
#define G2S_GetBG0CharPtr target_02091208
#define G2_GetBG1CharPtr target_02091228
#define G2S_GetBG1CharPtr target_0209125c
#define G2_GetBG2CharPtr target_0209127c
#define G2_GetBG3CharPtr target_020912cc
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void MI_DmaCopy32(int channel, const void *source, u32 destination, u32 size);
extern void MI_DmaCopy16(int channel, const void *source, u32 destination, u32 size);
extern void MIi_CpuCopy16(const void *source, u32 destination, u32 size);
extern void MIi_CpuCopy32(const void *source, u32 destination, u32 size);
extern int GX_ResetBankForOBJExtPltt(void);
extern int GX_ResetBankForSubBGExtPltt(void);
extern int GX_ResetBankForSubOBJExtPltt(void);
extern u32 G2S_GetBG0ScrPtr(void);
extern u32 G2_GetBG1ScrPtr(void);
extern u32 G2S_GetBG1ScrPtr(void);
extern u32 G2_GetBG2ScrPtr(void);
extern u32 G2_GetBG3ScrPtr(void);
extern u32 G2_GetBG0CharPtr(void);
extern u32 G2S_GetBG0CharPtr(void);
extern u32 G2_GetBG1CharPtr(void);
extern u32 G2S_GetBG1CharPtr(void);
extern u32 G2_GetBG2CharPtr(void);
extern u32 G2_GetBG3CharPtr(void);

extern int gGXDefaultDma;          /* DMA channel of these functions, -1 for none */

/* Up to these sizes the CPU copies. */
#define DMA32_MINIMUM 0x30
#define DMA16_MINIMUM 0x1C

/* gGXExtPlttLoad: an extended palette being loaded. Its VRAM banks are mapped
 * for the CPU from GX_BeginLoad... to GX_EndLoad... */
typedef struct GXExtPlttLoad {
    int subBgBanks;                /* 0x00 */
    u32 objAddress;                /* 0x04 */
    int objBanks;                  /* 0x08 */
    u8 unused0c[0x0C];
    int subObjBanks;               /* 0x18 */
} GXExtPlttLoad;
extern GXExtPlttLoad gGXExtPlttLoad;

#define BANK_F 0x20
#define BANK_G 0x40
#define VRAM_F_LCDC 0x06890000
#define VRAM_G_LCDC 0x06894000

/* Copy to the VRAM of a background, `offset` bytes from its start. */

/* Tiles of background 0 of the sub screen. */
void GXS_LoadBG0Char(const void *source, u32 offset, u32 size) {
    u32 vram = G2S_GetBG0CharPtr();

    if (gGXDefaultDma != -1 && size > DMA32_MINIMUM) {
        MI_DmaCopy32(gGXDefaultDma, source, vram + offset, size);
        return;
    }
    MIi_CpuCopy32(source, vram + offset, size);
}

/* Tilemap of background 3 of the main screen. */
void GX_LoadBG3Scr(const void *source, u32 offset, u32 size) {
    u32 vram = G2_GetBG3ScrPtr();

    if (gGXDefaultDma != -1 && size > DMA16_MINIMUM) {
        MI_DmaCopy16(gGXDefaultDma, source, vram + offset, size);
        return;
    }
    MIi_CpuCopy16(source, vram + offset, size);
}

/* Tiles of background 0 of the main screen. */
void GX_LoadBG0Char(const void *source, u32 offset, u32 size) {
    u32 vram = G2_GetBG0CharPtr();

    if (gGXDefaultDma != -1 && size > DMA32_MINIMUM) {
        MI_DmaCopy32(gGXDefaultDma, source, vram + offset, size);
        return;
    }
    MIi_CpuCopy32(source, vram + offset, size);
}

/* Tiles of background 1 of the main screen. */
void GX_LoadBG1Char(const void *source, u32 offset, u32 size) {
    u32 vram = G2_GetBG1CharPtr();

    if (gGXDefaultDma != -1 && size > DMA32_MINIMUM) {
        MI_DmaCopy32(gGXDefaultDma, source, vram + offset, size);
        return;
    }
    MIi_CpuCopy32(source, vram + offset, size);
}

/* Tilemap of background 2 of the main screen. */
void GX_LoadBG2Scr(const void *source, u32 offset, u32 size) {
    u32 vram = G2_GetBG2ScrPtr();

    if (gGXDefaultDma != -1 && size > DMA16_MINIMUM) {
        MI_DmaCopy16(gGXDefaultDma, source, vram + offset, size);
        return;
    }
    MIi_CpuCopy16(source, vram + offset, size);
}

/* Tilemap of background 1 of the main screen. */
void GX_LoadBG1Scr(const void *source, u32 offset, u32 size) {
    u32 vram = G2_GetBG1ScrPtr();

    if (gGXDefaultDma != -1 && size > DMA16_MINIMUM) {
        MI_DmaCopy16(gGXDefaultDma, source, vram + offset, size);
        return;
    }
    MIi_CpuCopy16(source, vram + offset, size);
}

/* Tilemap of background 0 of the sub screen. */
void GXS_LoadBG0Scr(const void *source, u32 offset, u32 size) {
    u32 vram = G2S_GetBG0ScrPtr();

    if (gGXDefaultDma != -1 && size > DMA16_MINIMUM) {
        MI_DmaCopy16(gGXDefaultDma, source, vram + offset, size);
        return;
    }
    MIi_CpuCopy16(source, vram + offset, size);
}

/* Tiles of background 1 of the sub screen. */
void GXS_LoadBG1Char(const void *source, u32 offset, u32 size) {
    u32 vram = G2S_GetBG1CharPtr();

    if (gGXDefaultDma != -1 && size > DMA32_MINIMUM) {
        MI_DmaCopy32(gGXDefaultDma, source, vram + offset, size);
        return;
    }
    MIi_CpuCopy32(source, vram + offset, size);
}

/* Tiles of background 3 of the main screen. */
void GX_LoadBG3Char(const void *source, u32 offset, u32 size) {
    u32 vram = G2_GetBG3CharPtr();

    if (gGXDefaultDma != -1 && size > DMA32_MINIMUM) {
        MI_DmaCopy32(gGXDefaultDma, source, vram + offset, size);
        return;
    }
    MIi_CpuCopy32(source, vram + offset, size);
}

/* Tiles of background 2 of the main screen. */
void GX_LoadBG2Char(const void *source, u32 offset, u32 size) {
    u32 vram = G2_GetBG2CharPtr();

    if (gGXDefaultDma != -1 && size > DMA32_MINIMUM) {
        MI_DmaCopy32(gGXDefaultDma, source, vram + offset, size);
        return;
    }
    MIi_CpuCopy32(source, vram + offset, size);
}

/* Tilemap of background 1 of the sub screen. */
void GXS_LoadBG1Scr(const void *source, u32 offset, u32 size) {
    u32 vram = G2S_GetBG1ScrPtr();

    if (gGXDefaultDma != -1 && size > DMA16_MINIMUM) {
        MI_DmaCopy16(gGXDefaultDma, source, vram + offset, size);
        return;
    }
    MIi_CpuCopy16(source, vram + offset, size);
}

/* Gets the extended palette of the main screen's sprites ready for writing. */
void GX_BeginLoadOBJExtPltt(void) {
    int banks = GX_ResetBankForOBJExtPltt();

    gGXExtPlttLoad.objBanks = banks;
    switch (banks) {
    case 0:
        return;
    case BANK_G:
        gGXExtPlttLoad.objAddress = VRAM_G_LCDC;
        return;
    case BANK_F:
        gGXExtPlttLoad.objAddress = VRAM_F_LCDC;
        return;
    }
}

typedef struct ClearRegisters {
    u32 color;                     /* CLEAR_COLOR */
    u16 depth;                     /* CLEAR_DEPTH */
} ClearRegisters;
#define CLEAR_REGISTERS ((ClearRegisters *)0x04000350)
#define CLEAR_COLOR_FOG 0x8000

/* What the 3D picture shows where no polygon is. */
void G3X_SetClearColor(u32 color, int alpha, int depth, int polygonId, BOOL fog) {
    u32 value = color | (alpha << 16) | (polygonId << 24);

    if (fog) {
        value |= CLEAR_COLOR_FOG;
    }
    CLEAR_REGISTERS->color = value;
    CLEAR_REGISTERS->depth = depth;
}

/* Get the extended palettes of the sub screen's backgrounds and sprites ready
 * for writing. */

void GXS_BeginLoadBGExtPltt(void) {
    gGXExtPlttLoad.subBgBanks = GX_ResetBankForSubBGExtPltt();
}

void GXS_BeginLoadOBJExtPltt(void) {
    gGXExtPlttLoad.subObjBanks = GX_ResetBankForSubOBJExtPltt();
}
