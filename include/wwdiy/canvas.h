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

/* The pixel address helpers of the main binary: GetCanvasPixelAddress
 * (0x02012d44) computes the 4-bit address inline (the pixel's byte; odd x
 * is the high nibble) and calls Get8bppTiledPixelAddress (0x02012d9c) for 8-bit
 * surfaces. */

/* A brush for the drawing canvas (CanvasBitmap.brush): `mask` and
 * `pattern` are width x height bytes, row by row. Where `mask` is 0 the
 * brush does not draw; a null mask draws everywhere. With a pattern the
 * brush paints the pattern's colour instead of the pen colour, skipping
 * pattern pixels of 0, and the pattern repeats over the canvas from the
 * clip rectangle's corner (DrawPatternPixel, StampCanvasBrush,
 * SprayCanvasBrush). The graphics editor's brush masks are 16 x 16
 * (GraphicsEditor.brushMask). */
typedef struct CanvasBrush {
    const unsigned char *mask;
    const unsigned char *pattern;  /* 0x04 null: draw in the pen colour */
    unsigned short width;          /* 0x08 */
    unsigned short height;         /* 0x0A */
} CanvasBrush;
CANVAS_FIELD(CanvasBrush, pattern, 0x04);
CANVAS_FIELD(CanvasBrush, width, 0x08);
CANVAS_CHECK(sizeof(CanvasBrush) == 0xC);

/* The graphics editor's tools draw a shape a little each frame: a setup
 * function stores the shape in CanvasBitmap.tool, then a step function
 * (called once a frame by ov017's ApplyCanvas*Step) draws two points, one
 * row or one ring and returns 1 when the shape is done. Offsets in the
 * comments are CanvasBitmap offsets. */

/* Lines, rectangle outlines and filled rectangles. 0x02013630 sets up a
 * brush line (StepCanvasBrushLine); 0x020138d0 / 0x02013ae8 a rectangle
 * (StepCanvasBrushOutline, StepCanvasPatternLineRow); 0x02013ba0 a filled
 * rectangle with `color` (StepCanvasLineFillRow). */
typedef struct CanvasShapeState {
    int x;                         /* 0x2C a line's current point, a rectangle's first corner */
    int y;                         /* 0x30 */
    int endX;                      /* 0x34 the other end or corner */
    int endY;                      /* 0x38 */
    /* 0x3C lines: the Bresenham error term (starts at half the longer
     * side); rectangles: pixels or rows done, from 0 */
    int step;
    int width;                     /* 0x40 abs(endX - x) */
    int height;                    /* 0x44 abs(endY - y) */
    int stepX;                     /* 0x48 lines: 1 when x < endX, else -1 */
    int stepY;                     /* 0x4C lines: 1 when y < endY, else -1 */
    unsigned char pad50[0x60 - 0x50];
    int color;                     /* 0x60 filled rectangles: the pen colour */
} CanvasShapeState;
CANVAS_CHECK(sizeof(CanvasShapeState) == 0x64 - 0x2C);

/* Ellipses: InitCanvasEllipse / InitCanvasPatternEllipse store
 * the bounding box, sorted; the step functions draw it with the midpoint
 * circle algorithm on the longer radius, scaling the other axis: `step`
 * counts up from 0 and `radius` down until they meet (an eighth of the
 * circle, mirrored eight ways). */
typedef struct CanvasEllipseState {
    int left;                      /* 0x2C */
    int top;                       /* 0x30 */
    int right;                     /* 0x34 */
    int bottom;                    /* 0x38 */
    int unused3C;                  /* 0x3C not written by the ellipse code */
    int step;                      /* 0x40 the coordinate counting up from 0 */
    int radius;                    /* 0x44 starts at the longer radius, counts down */
    int error;                     /* 0x48 starts at -(longer side) */
} CanvasEllipseState;

/* The animated canvas clears of the graphics editor (graphics_editor.md,
 * "Canvas clear effects"): InitCanvasEffectBuffers (0x020152f8),
 * InitCanvasDisplacementField (0x02015bb4) and InitCanvasBurstEffect
 * (0x020162e4) set one up for the canvas's clip rectangle; the step
 * functions run once a frame and at the end fill the canvas with
 * `fillColor` and free `buffers`. Fields not used by an effect keep
 * whatever an earlier one left. */
typedef struct CanvasEffectState {
    int angleStep;                 /* 0x2C added to `angle` every frame (radians, 20.12) */
    int rowStart;                  /* 0x30 first row of the band drawn this frame */
    int angle;                     /* 0x34 radians, 20.12; ends at 6 pi (ResizeCanvasBuffer) */
    int rowEnd;                    /* 0x38 the row after the band */
    int widthShift;                /* 0x3C log2 of the width (16 -> 4 ... 192 -> 8; 48 -> 6) */
    int width;                     /* 0x40 clipRight - clipLeft */
    int height;                    /* 0x44 clipBottom - clipTop */
    /* 0x48 (width % 8) + (width / 8) * 64: the byte offset of column
     * `width` in a row of 8-bit tiles. InitCanvasBurstEffect stores the
     * number of entries of buffers[0] and [1] instead. */
    int rowBytes;
    int rowsPerFrame;              /* 0x4C rows in a band */
    int centerX;                   /* 0x50 */
    int centerY;                   /* 0x54 */
    int scale;                     /* 0x58 20.12 (4096 = 1) */
    int scaleStep;                 /* 0x5C */
    int frame;                     /* 0x60 counts frames from 1 */
} CanvasEffectState;
CANVAS_CHECK(sizeof(CanvasEffectState) == 0x64 - 0x2C);

typedef union CanvasToolState {
    CanvasShapeState shape;
    CanvasEllipseState ellipse;
    CanvasEffectState effect;
} CanvasToolState;

/* The 0x80-byte drawing canvas (C++ class CBitmapData, RTTI 020c08bc,
 * derived from CChr, the CanvasSurface class): ConstructBitmapData
 * (0x02012a90, vtable 020c08e0) builds it, DestructBitmapData and
 * DeleteBitmapData destroy it, CopyCanvasLayerBuffer copies one
 * into another. GraphicsCanvas in wwdiy/graphics_editor.h is the same
 * object. */
typedef struct CanvasBitmap {
    CanvasSurface surface;
    CanvasBrush *brush;            /* 0x28 the brush of the drawing tools, or null */
    CanvasToolState tool;          /* 0x2C the shape or effect being drawn */
    /* 0x64 four heap blocks, freed (FreeHeapLocked) by the destructor,
     * before CopyCanvasLayerBuffer and at the end of a canvas effect.
     * InitCanvasEffectBuffers: [0] a loaded file (its third argument),
     * [2] and [3] copies of the pixels. InitCanvasDisplacementField: [0]
     * a table of {x, y} shorts, [2] a copy of the pixels, [3] an empty
     * image that each frame is drawn into and copied to the pixels.
     * InitCanvasBurstEffect: [0] and [1], rowBytes words each, zeroed. */
    void *buffers[4];
    int replacedColor;             /* 0x74 the colour a flood fill replaces (FloodFillStep) */
    int fillColor;                 /* 0x78 the canvas effects' blank colour (GetCanvasClearColor) */
    unsigned char unknown7C;       /* 0x7C cleared by the constructor */
    unsigned char pad7D[0x80 - 0x7D];
} CanvasBitmap;
CANVAS_FIELD(CanvasBitmap, brush, 0x28);
CANVAS_FIELD(CanvasBitmap, tool, 0x2C);
CANVAS_FIELD(CanvasBitmap, tool.shape.step, 0x3C);
CANVAS_FIELD(CanvasBitmap, tool.shape.stepY, 0x4C);
CANVAS_FIELD(CanvasBitmap, tool.shape.color, 0x60);
CANVAS_FIELD(CanvasBitmap, tool.ellipse.error, 0x48);
CANVAS_FIELD(CanvasBitmap, tool.effect.rowBytes, 0x48);
CANVAS_FIELD(CanvasBitmap, tool.effect.frame, 0x60);
CANVAS_FIELD(CanvasBitmap, buffers, 0x64);
CANVAS_FIELD(CanvasBitmap, fillColor, 0x78);
CANVAS_FIELD(CanvasBitmap, unknown7C, 0x7C);
CANVAS_CHECK(sizeof(CanvasBitmap) == 0x80);
/* CanvasEffectState.angle limits (radians in 20.12: 0x3244 is pi). */
#define CANVAS_EFFECT_TWO_PI 0x6486
#define CANVAS_EFFECT_FOUR_PI 0xC90C
#define CANVAS_EFFECT_SIX_PI 0x12D92

/* A 0xC-byte tile layer that shows a canvas surface on screen, as BG
 * tiles or as OBJ tiles (InitTileLayer 0x0201683c sets it empty with
 * target 0x14, main BG0; SetTileLayer 0x02016854 sets all
 * three). GraphicsTileLayer (graphics_editor.h) and MakerTileLayer
 * (microgame_maker.h) are this type. UploadTileLayer copies the
 * surface's pixels to the VRAM of `tile`, MapTileLayerToBg writes
 * a BG's tilemap with consecutive tiles from `tile`. */
typedef struct CanvasTileLayer {
    const CanvasSurface *surface;  /* 0x00 the canvas shown, or null */
    /* 0x04 VRAM target flags: GRAPHICS_BG or GRAPHICS_OBJ, the BG number
     * in bits 0-1 and the engine bits (both: shown on both screens) */
    unsigned int target;
    unsigned short tile;           /* 0x08 first character number in VRAM */
    unsigned short pad0A;
} CanvasTileLayer;
CANVAS_FIELD(CanvasTileLayer, target, 0x04);
CANVAS_FIELD(CanvasTileLayer, tile, 0x08);
CANVAS_CHECK(sizeof(CanvasTileLayer) == 0xC);
#define CANVAS_TARGET_ENGINES (GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE)

#endif
