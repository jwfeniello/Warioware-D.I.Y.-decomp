/* Canvas surfaces: the tiled pixel buffers that the ITCM canvas routines
 * (CopyCanvasSurface, Get/SetCanvasPixel, the VRAM copies) and the editors
 * draw into. Field notes: docs/microgame_engine.md, "Canvas surfaces".
 *
 * Plain C types only and no other includes, so any module can include it.
 * CANVAS_FIELD checks each named field's offset at compile time. */
#ifndef WWDIY_CANVAS_H
#define WWDIY_CANVAS_H

#define CANVAS_CAT2(a, b) a##b
#define CANVAS_CAT(a, b) CANVAS_CAT2(a, b)
#define CANVAS_FIELD(type, field, offset)     typedef char CANVAS_CAT(canvas_offset_check_, __LINE__)[         ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define CANVAS_CHECK(condition)     typedef char CANVAS_CAT(canvas_check_, __LINE__)[(condition) ? 1 : -1]

/* A tiled pixel buffer (the C++ ImageBuffer class: ConstructImageBuffer,
 * InitCanvasSurface) that the ITCM canvas routines read, write, copy and send
 * to VRAM. Pixels are in 8x8 tiles, row by row of tiles. Reads and writes
 * outside the clip rectangle are ignored (SetCanvasPixel) or read 0
 * (GetCanvasPixel). */
enum CanvasFormat {
    CANVAS_4BPP = 0,     /* two pixels per byte, low nibble first: 32 bytes a tile */
    CANVAS_8BPP = 1      /* one byte per pixel: 64 bytes a tile */
};
#define CANVAS_TILE 8
#define CANVAS_TILE_BYTES_4BPP 32
#define CANVAS_TILE_BYTES_8BPP 64
/* VRAM target flags of GetGraphicsTileBase, as passed to
 * QueueCanvasToVramDmaCopy and the other VRAM copies: bits 0-1 the BG
 * number, bits 2-3 GRAPHICS_BG or GRAPHICS_OBJ, and the engine bits. The
 * canvas copies go to each engine whose bit is set, passing the flags with
 * the other engine's bit cleared. */
#define GRAPHICS_MAIN_ENGINE 0x10
#define GRAPHICS_SUB_ENGINE 0x20
#define GRAPHICS_BG 0x04
#define GRAPHICS_OBJ 0x08
/* Width argument of QueueDmaCopy: 32-bit transfers. */
#define DMA_WIDTH_32 32
/* NitroSystem character data pixel formats (GX_TEXFMT_PLTT16/PLTT256), as
 * read by LoadCanvasCharFileWithFormat. */
#define CHAR_FORMAT_4BPP 3
#define CHAR_FORMAT_8BPP 4

typedef struct CanvasSurface {
    void *vtable;
    unsigned char *pixels;       /* 0x04 null until InitCanvasSurface */
    unsigned int size;           /* 0x08 bytes: widthTiles * heightTiles * tile bytes */
    int widthTiles;              /* 0x0C */
    unsigned int heightTiles;    /* 0x10 */
    unsigned short format;       /* 0x14 enum CanvasFormat */
    unsigned short pad16;
    int clipLeft;                /* 0x18 clip rectangle in pixels, right and */
    int clipRight;               /* 0x1C bottom exclusive; InitCanvasSurface */
    int clipTop;                 /* 0x20 sets it to the whole surface */
    int clipBottom;              /* 0x24 */
} CanvasSurface;
CANVAS_FIELD(CanvasSurface, pixels, 0x04);
CANVAS_FIELD(CanvasSurface, size, 0x08);
CANVAS_FIELD(CanvasSurface, widthTiles, 0x0C);
CANVAS_FIELD(CanvasSurface, heightTiles, 0x10);
CANVAS_FIELD(CanvasSurface, format, 0x14);
CANVAS_FIELD(CanvasSurface, clipLeft, 0x18);
CANVAS_FIELD(CanvasSurface, clipBottom, 0x24);
CANVAS_CHECK(sizeof(CanvasSurface) == 0x28);

#endif
