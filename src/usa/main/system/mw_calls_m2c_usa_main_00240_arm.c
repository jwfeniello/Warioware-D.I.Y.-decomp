/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructPaletteBuffers main_02007da8_usa_m2c
#define FillPaletteBuffer main_020079ec_usa_m2c
#define GetPaletteIndexForTarget main_02007eb0_usa_m2c
#define ClearVramTile main_020085c0_usa_m2c
#define CopyToVram main_020086d8_usa_m2c
#define QueueClearVramTile main_020086c4_usa_m2c
#define FlushAndDmaCopy target_02002b00
#define GetGraphicsTileBase target_02008ac0
#define gDmaQueue target_020c88a4
#define ClearVramBytes target_020084d0
#define QueueClearVramBytes target_020085d4
#define Fill16 target_020954c8
#define ConstructArrayElements target_020b5f70
#define DestructPaletteResource target_0200794c
#define ConstructPaletteResource target_02007930
/* NAMES END */
#include "wwdiy/scene.h"
#include "wwdiy/canvas.h"
#include "wwdiy/widget.h"

void FlushAndDmaCopy();
void ClearVramBytes();
void QueueClearVramBytes();
void Fill16();
void ConstructArrayElements();
void *DestructPaletteResource();
void ConstructPaletteResource();
int GetGraphicsTileBase();
extern int gDmaQueue;

#define PALETTE_BUFFERS 7
#define TILE_BYTE_SHIFT 5          /* a 4-bit tile is 32 bytes */

/* Constructs the array of palette buffers (gPalettes). */
PaletteBuffer *ConstructPaletteBuffers(PaletteBuffer *palettes) {
    ConstructArrayElements(palettes, PALETTE_BUFFERS, sizeof(PaletteBuffer), ConstructPaletteResource,
                           DestructPaletteResource);
    return palettes;
}

/* Fills a whole palette buffer with one colour. */
void FillPaletteBuffer(PaletteBuffer *palette, int color) {
    /* Reads the low halfword of the size, so the cast stays. */
    Fill16(color, palette->colors, *(unsigned short *)&palette->unknown8);
}

/* The index in gPalettes of the palette a VRAM target uses: PALETTE_MAIN_BG,
 * _MAIN_OBJ, _SUB_BG or _SUB_OBJ. */
int GetPaletteIndexForTarget(int target) {
    int kind;
    int subKind;
    int engine;
    int palette;

    engine = target & GRAPHICS_ENGINE_MASK;
    palette = PALETTE_MAIN_BG;
    switch (engine) {
    case GRAPHICS_MAIN_ENGINE:
        kind = target & GRAPHICS_KIND_MASK;
        switch (kind) {
        case GRAPHICS_BG:
            break;
        case GRAPHICS_OBJ:
            palette = PALETTE_MAIN_OBJ;
            break;
        }
        break;
    case GRAPHICS_SUB_ENGINE:
        subKind = target & GRAPHICS_KIND_MASK;
        switch (subKind) {
        case GRAPHICS_OBJ:
            palette = PALETTE_SUB_OBJ;
            break;
        case GRAPHICS_BG:
            palette = PALETTE_SUB_BG;
            break;
        }
        break;
    }
    return palette;
}

/* Clears one 4-bit tile in the VRAM of `target` at once. */
void ClearVramTile(int target, int tile) {
    ClearVramBytes(target, tile << TILE_BYTE_SHIFT, CANVAS_TILE_BYTES_4BPP);
}

/* Copies `size` bytes to the VRAM of every target in `target` (main and sub
 * engine, BG and OBJ), `offset` bytes from its character base, at once. */
void CopyToVram(int target, int source, int offset, int size) {
    if (size == 0) {
        return;
    }
    if (target & GRAPHICS_MAIN_ENGINE) {
        if (target & GRAPHICS_BG) {
            FlushAndDmaCopy(&gDmaQueue, source, offset + GetGraphicsTileBase(GRAPHICS_ONLY_MAIN_BG(target)), size, DMA_FLUSH);
        }
        if (target & GRAPHICS_OBJ) {
            FlushAndDmaCopy(&gDmaQueue, source, offset + GetGraphicsTileBase(GRAPHICS_ONLY_MAIN_OBJ(target)), size, DMA_FLUSH);
        }
    }
    if (!(target & GRAPHICS_SUB_ENGINE)) {
        return;
    }
    if (target & GRAPHICS_BG) {
        FlushAndDmaCopy(&gDmaQueue, source, offset + GetGraphicsTileBase(GRAPHICS_ONLY_SUB_BG(target)), size, DMA_FLUSH);
    }
    if (!(target & GRAPHICS_OBJ)) {
        return;
    }
    FlushAndDmaCopy(&gDmaQueue, source, offset + GetGraphicsTileBase(GRAPHICS_ONLY_SUB_OBJ(target)), size, DMA_FLUSH);
}

/* Clears one 4-bit tile in the VRAM of `target` with the next VBlank's DMA
 * queue. */
void QueueClearVramTile(int target, int tile) {
    QueueClearVramBytes(target, tile << TILE_BYTE_SHIFT, CANVAS_TILE_BYTES_4BPP);
}
