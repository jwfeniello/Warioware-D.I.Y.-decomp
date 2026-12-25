/* The graphics layer under the widget system (main binary
 * 0x02008000-0x0200c000): VRAM targets, tilemaps, the sprite image every
 * sprite control draws with, the OAM managers and the queued character
 * uploads, and the tagged text helpers; and from 0x0200c000 the message
 * text and message banks, the motion (keyframe animation) every display
 * object has, its curves, and the touch shapes. The control classes
 * themselves (CSprite, CDisplayObject, CDisplayObjectContainer) are laid
 * out in wwdiy/display.h (MenuSprite, MenuWidget and MenuList in
 * wwdiy/menu_ui.h are partial views). Field notes: docs/engine.md.
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. WIDGET_FIELD checks each named field's offset
 * when a source includes this header, so a wrong pad size fails to compile.
 * To add a field: split the pad that covers its offset and add a check.
 * C and C++ compatible, plain C types only; it includes wwdiy/menu_ui.h
 * (and through it wwdiy/scene.h and wwdiy/canvas.h). */
#ifndef WWDIY_WIDGET_H
#define WWDIY_WIDGET_H
#include "wwdiy/menu_ui.h"

#define WIDGET_CAT2(a, b) a##b
#define WIDGET_CAT(a, b) WIDGET_CAT2(a, b)
#define WIDGET_FIELD(type, field, offset) \
    typedef char WIDGET_CAT(widget_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define WIDGET_CHECK(condition) \
    typedef char WIDGET_CAT(widget_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- VRAM targets ----------------------------------------------------------
 * The flags GetGraphicsTileBase, GetBackgroundLayerIndex and
 * GetBackgroundMapAddress take: GRAPHICS_MAIN_ENGINE / GRAPHICS_SUB_ENGINE,
 * GRAPHICS_BG / GRAPHICS_OBJ (wwdiy/canvas.h), and the BG number in bits
 * 0-1. Routines that serve both engines pass the flags with the other
 * engine's bit cleared (flags & ~0x28 keeps main BG, & ~0x24 main OBJ,
 * & ~0x18 sub BG, & ~0x14 sub OBJ). */
#define GRAPHICS_ENGINE_MASK 0x30
#define GRAPHICS_KIND_MASK 0x0C
#define GRAPHICS_BG_MASK 0x03
/* Keep one target out of combined flags. */
#define GRAPHICS_ONLY_MAIN_BG(flags) ((flags) & ~(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ))
#define GRAPHICS_ONLY_MAIN_OBJ(flags) ((flags) & ~(GRAPHICS_SUB_ENGINE | GRAPHICS_BG))
#define GRAPHICS_ONLY_SUB_BG(flags) ((flags) & ~(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ))
#define GRAPHICS_ONLY_SUB_OBJ(flags) ((flags) & ~(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG))
/* VRAM base addresses (GetGraphicsTileBase). Main BG characters start at
 * 0x06000000 plus the DISPCNT character base (bits 24-26, 64 KB steps);
 * the per-BG character base comes from gScreens. */
#define VRAM_MAIN_BG 0x06000000
#define VRAM_SUB_BG 0x06200000
#define VRAM_MAIN_OBJ 0x06400000
#define VRAM_SUB_OBJ 0x06600000
#define REG_DISPCNT 0x04000000
#define DISPCNT_CHAR_BASE_MASK 0x07000000
#define DISPCNT_CHAR_BASE_SHIFT 24
#define BG_CHAR_BASE_SHIFT 14      /* 16 KB character base blocks */
#define REG_POWCNT1 0x04000304     /* bit 15: main engine on the top screen */
#define POWCNT1_DISPLAY_SWAP 0x8000

/* VRAM bank masks, as the SDK's GX_GetBankFor* calls return them
 * (GX_GetBankForBG etc. read them), and their sizes; ClearGraphicsVram
 * (ClearGraphicsVram) clears as many bytes as the banks
 * assigned to a target hold. */
#define VRAM_BANK_A 0x001          /* 128 KB each, A-D */
#define VRAM_BANK_B 0x002
#define VRAM_BANK_C 0x004
#define VRAM_BANK_D 0x008
#define VRAM_BANK_E 0x010          /* 64 KB */
#define VRAM_BANK_F 0x020          /* 16 KB */
#define VRAM_BANK_G 0x040          /* 16 KB */
#define VRAM_BANK_H 0x080          /* 32 KB */
#define VRAM_BANK_I 0x100          /* 16 KB */
#define VRAM_SIZE_16K 0x4000
#define VRAM_SIZE_32K 0x8000
#define VRAM_SIZE_48K 0xC000
#define VRAM_SIZE_64K 0x10000
#define VRAM_SIZE_80K 0x14000
#define VRAM_SIZE_96K 0x18000
#define VRAM_SIZE_128K 0x20000
#define VRAM_SIZE_256K 0x40000
#define VRAM_SIZE_384K 0x60000
#define VRAM_SIZE_512K 0x80000

/* The last argument of the DMA queue calls (FlushAndDmaFill32 and the
 * others in 0x02002900-0x02002b90): nonzero flushes the data cache over
 * the destination (and the source, for copies) first. */
#define DMA_FLUSH 1

/* ---- Tilemaps --------------------------------------------------------------
 * The tilemap class (ConstructTilemap 0x02008c18, vtable gTilemapVtable,
 * 0x14 bytes) is BgLayer in wwdiy/scene.h; gBgLayers holds eight of them,
 * one per BG of both engines (GetBackgroundLayerIndex). Its cells are BG
 * screen entries: 16-bit for text BGs, 8-bit for affine BGs (`format`).
 * Maps wider than 32 cells are stored as 32-cell-wide blocks one after
 * another, as the hardware's screen blocks (GetTilemapCellAddress). */
typedef BgLayer Tilemap;
#define TILEMAP_TEXT 0             /* BgLayer.format: 16-bit cells */
#define TILEMAP_AFFINE 1           /* BgLayer.format: 8-bit cells */
/* Bytes per cell, written as the code tests it. */
#define TILEMAP_CELL_BYTES(map) ((map)->format == TILEMAP_AFFINE ? 1 : 2)
#define TILEMAP_BLOCK_WIDTH 32     /* cells per row of a screen block */
/* Screen sizes of AllocateTilemapCells, in cells. */
enum TilemapSize {
    TILEMAP_SIZE_16x16 = 0,
    TILEMAP_SIZE_32x32 = 1,
    TILEMAP_SIZE_32x64 = 2,        /* 32 wide, 64 high */
    TILEMAP_SIZE_64x32 = 3,
    TILEMAP_SIZE_64x64 = 4,
    TILEMAP_SIZE_128x128 = 5
};
/* Text BG screen entry bits. */
#define TILE_INDEX_MASK 0x03FF
#define TILE_FLIP_X 0x0400
#define TILE_FLIP_Y 0x0800
#define TILE_PALETTE_MASK 0xF000
#define TILE_PALETTE_SHIFT 12

/* The screen data of an NSCR file (NNS_G2dGetUnpackedScreenData; NitroSystem's
 * NNSG2dScreenData). */
typedef struct ScreenFileData {
    unsigned short width;          /* 0x00 in pixels */
    unsigned short height;         /* 0x02 */
    unsigned short colorMode;      /* 0x04 */
    /* 0x06 0 text BG, 1 affine BG, 2 extended affine BG; LoadScreenTilemap
     * gives the tilemap TILEMAP_AFFINE only for 1. */
    unsigned short format;
    unsigned int size;             /* 0x08 bytes of `cells` */
    unsigned char cells[1];        /* 0x0C */
} ScreenFileData;
WIDGET_FIELD(ScreenFileData, format, 0x06);
WIDGET_FIELD(ScreenFileData, size, 0x08);
WIDGET_FIELD(ScreenFileData, cells, 0x0C);
#define SCREEN_FORMAT_TEXT 0
#define SCREEN_FORMAT_AFFINE 1
#define SCREEN_FORMAT_AFFINE_EXT 2

/* The character data of an NCGR file (NNS_G2dGetUnpackedCharacterData; NitroSystem's
 * NNSG2dCharacterData). */
typedef struct CharFileData {
    unsigned short height;         /* 0x00 in tiles */
    unsigned short width;          /* 0x02 */
    int pixelFormat;               /* 0x04 */
    /* 0x08 the OBJ VRAM mapping mode: the loaders only upload data whose
     * mode is a 1D mode (CHAR_MAPPING_1D_FIRST..CHAR_MAPPING_1D_LAST). */
    int mapping;
    int characterFormat;           /* 0x0C */
    unsigned int size;             /* 0x10 bytes of `pixels` */
    void *pixels;                  /* 0x14 */
} CharFileData;
WIDGET_FIELD(CharFileData, mapping, 0x08);
WIDGET_FIELD(CharFileData, size, 0x10);
WIDGET_FIELD(CharFileData, pixels, 0x14);
#define CHAR_MAPPING_1D_FIRST 0x10        /* GX_OBJVRAMMODE_CHAR_1D_32K */
#define CHAR_MAPPING_1D_LAST 0x200010     /* GX_OBJVRAMMODE_CHAR_1D_128K */
/* NNS_G2dLoadImage1DMapping's VRAM type argument. */
#define IMAGE_VRAM_MAIN 1
#define IMAGE_VRAM_SUB 2

/* ---- The sprite image ------------------------------------------------------
 * The object a sprite control draws with: MenuSprite.image (0xC8), 0xA4
 * bytes. It shows one cell of a NitroSystem cell bank, or plays a cell
 * animation when `animations` is set. InitSpriteImage (0x02009e34,
 * proposed name InitSpriteImage) gives the defaults; BuildSpriteOamEntries
 * turns it into OAM entries and SubmitSpriteOamEntries adds them to the
 * OAM manager of its engine. Field names come from those routines and from
 * the NitroSystem calls they make. */
typedef struct SpriteImage {
    /* 0x00 the cell shown when there is no animation; negative hides the
     * image (InitSpriteImage sets -1). */
    short cell;
    unsigned char pad2[0x4 - 0x2];
    int x;                         /* 0x04 20.12 fixed point, the cells' position (NNSG2dFVec2) */
    int y;                         /* 0x08 */
    int scaleX;                    /* 0x0C 20.12, 0x1000 full size */
    int scaleY;                    /* 0x10 */
    /* 0x14 the rotation, 0x10000 a full turn (the sine table is indexed
     * with it shifted right by 4). */
    unsigned short rotation;
    /* 0x16 the priority the entries get in the OAM manager
     * (NNS_G2dEntryOamManExOam). */
    unsigned char priority;
    /* 0x17 bit 0 affine: draw with `matrix` (scale and rotation); bit 1
     * double size, passed to NNS_G2dMakeCellToOams (InitSpriteImage sets
     * it). Code reads and writes them as bit fields. */
    unsigned char affine : 1;
    unsigned char doubleSize : 1;
    unsigned char flags17 : 6;
    const void *cells;             /* 0x18 the cell bank (NNSG2dCellDataBank) */
    const void *animations;        /* 0x1C the cell animation bank; 0 shows `cell` */
    /* 0x20 the NitroSystem cell animation (NNSG2dCellAnimation):
     * SetSpriteAnimationIndex starts a sequence in it, TickSpriteImage
     * ticks it. */
    unsigned char animation[0x2C - 0x20];
    int animationActive;           /* 0x2C animation + 0xC; SetSpriteAnimationIndex sets 1 */
    unsigned char pad30[0x50 - 0x30];
    const void *currentCell;       /* 0x50 animation + 0x30, the cell the animation shows */
    unsigned char pad54[0x60 - 0x54];
    /* 0x60 the scale, offset and rotation of the animation's current frame
     * (its SRT control), which DrawSpriteImageOnScreen adds to the image's
     * own. */
    int animationScaleX;           /* 0x60 20.12 */
    int animationScaleY;           /* 0x64 */
    short animationX;              /* 0x68 pixels */
    short animationY;              /* 0x6A */
    unsigned short animationRotation; /* 0x6C as `rotation` */
    unsigned char pad6E[0x78 - 0x6E];
    short sequence;                /* 0x78 the animation sequence; negative hides the image */
    unsigned char pad7A[0x7C - 0x7A];
    /* 0x7C the rotation and scale matrix (MtxFx22) and 0x8C the same
     * rotation with the reciprocal scale, which goes to the OAM manager's
     * affine parameters (UpdateSpriteImageMatrix 0x0200a90c, which builds
     * both). */
    int matrix[4];
    int inverseMatrix[4];
    /* 0x9C added to each OAM entry's attribute 2: tile number (bits 0-9),
     * priority (10-11) and palette (12-15). MenuSprite.attributes. */
    unsigned short attributes;
    /* 0x9E bits 0-1 added to each entry's size bits (attribute 1 bits
     * 14-15), bits 2-3 to its OBJ mode (attribute 0 bits 10-11). */
    unsigned short attributes0;
    /* 0xA0 the gap in pixels between the two screens, probably: an image
     * on both screens is drawn on the second one 192 (or 208) plus this
     * many pixels higher (DrawSpriteImage). */
    unsigned char screenGap;
    unsigned char padA1[0xA4 - 0xA1];
} SpriteImage;
WIDGET_FIELD(SpriteImage, x, 0x04);
WIDGET_FIELD(SpriteImage, scaleX, 0x0C);
WIDGET_FIELD(SpriteImage, rotation, 0x14);
WIDGET_FIELD(SpriteImage, priority, 0x16);
WIDGET_FIELD(SpriteImage, cells, 0x18);
WIDGET_FIELD(SpriteImage, animations, 0x1C);
WIDGET_FIELD(SpriteImage, animation, 0x20);
WIDGET_FIELD(SpriteImage, animationActive, 0x2C);
WIDGET_FIELD(SpriteImage, currentCell, 0x50);
WIDGET_FIELD(SpriteImage, sequence, 0x78);
WIDGET_FIELD(SpriteImage, matrix, 0x7C);
WIDGET_FIELD(SpriteImage, inverseMatrix, 0x8C);
WIDGET_FIELD(SpriteImage, attributes, 0x9C);
WIDGET_FIELD(SpriteImage, attributes0, 0x9E);
WIDGET_FIELD(SpriteImage, screenGap, 0xA0);
WIDGET_CHECK(sizeof(SpriteImage) == 0xA4);
/* The image inside a sprite control. */
#define SPRITE_IMAGE(sprite) ((SpriteImage *)(sprite)->image)
/* InitSpriteImage's defaults. */
#define SPRITE_IMAGE_NONE (-1)     /* `cell` and `sequence` */
#define SPRITE_SCALE_ONE 0x1000
/* The OAM buffer BuildSpriteOamEntries fills: 128 entries. */
#define SPRITE_MAX_OAM 128
/* NNS_G2dMakeCellToOams's result when the entries do not fit. */
#define SPRITE_OAM_FAILED 0xFFFF
/* Positions BuildSpriteOamEntries still draws, 20.12: x in (-128, 384),
 * y in (-32, 224); an entry's own y in (-64, 192). */
#define SPRITE_MIN_X (-0x80000)
#define SPRITE_MAX_X 0x180000
#define SPRITE_MIN_Y (-0x20000)
#define SPRITE_MAX_Y 0xE0000
#define SPRITE_ENTRY_MIN_Y (-0x40)
#define SPRITE_ENTRY_MAX_Y 0xC0
/* The smallest scale UpdateSpriteImageMatrix divides by: scales in
 * [-10, 10] count as 10. */
#define SPRITE_MIN_SCALE 10

/* An OAM entry as NNS_G2dMakeCellToOams writes it (GXOamAttr), viewed as
 * the bit fields the sprite image adjusts. */
typedef struct SpriteOam {
    unsigned int y : 8;            /* attribute 0 */
    unsigned int affineBits : 2;
    unsigned int mode : 2;         /* OBJ mode */
    unsigned int attr0High : 2;    /* mosaic, 256 colours */
    unsigned int shape : 2;        /* 0 square, 1 wide, 2 tall */
    unsigned int x : 9;            /* attribute 1 */
    unsigned int attr1Middle : 5;
    unsigned int size : 2;
    unsigned int tile : 10;        /* attribute 2 */
    unsigned int priority : 2;
    unsigned int palette : 4;
    unsigned int unused : 16;
} SpriteOam;
WIDGET_CHECK(sizeof(SpriteOam) == 8);

/* ---- OAM managers and character uploads ------------------------------------
 * gOamSystem (data_021a0b70, 0x1BE4 bytes): the two NitroSystem OAM
 * managers, the extended managers the sprite images enter their entries in
 * (gOamManagers, data_021a0ba8, is managersEx), their buffers, and a queue
 * of character files to send to OBJ VRAM. InitOamSystem sets it
 * up; every frame RunSceneLoop applies the managers to the hardware and
 * sends the queued files after the VBlank (ApplyOamAndFlushImageUploads),
 * then empties the managers (ResetOamManagers). */
typedef struct OamUpload {
    unsigned int target;           /* 0x00 GRAPHICS_MAIN_ENGINE and/or GRAPHICS_SUB_ENGINE */
    int offset;                    /* 0x04 byte offset in OBJ VRAM */
    void *file;                    /* 0x08 the loaded file, freed after the upload */
    const CharFileData *data;      /* 0x0C its character data */
} OamUpload;
WIDGET_CHECK(sizeof(OamUpload) == 0x10);
/* NitroSystem's NNSG2dOamManager and NNSG2dOamManagerInstanceEx, opaque. */
typedef struct OamManager {
    unsigned char bytes[0x1C];
} OamManager;
typedef struct OamManagerEx {
    unsigned char bytes[0x30];
} OamManagerEx;
#define OAM_ENTRIES 128            /* per engine */
#define OAM_ORDERS 32              /* drawing priorities per extended manager */
#define OAM_MAX_UPLOADS 4
typedef struct OamSystem {
    OamManager managers[2];        /* 0x0000 [SCREEN_MAIN], [SCREEN_SUB] */
    OamManagerEx managersEx[2];    /* 0x0038 */
    unsigned char chunks[2][0x800];                  /* 0x0098 OAM_ENTRIES chunks each */
    unsigned char orders[2][0x300];                  /* 0x1098 OAM_ORDERS chunk lists each */
    unsigned char affines[2][0x280];                 /* 0x1698 32 affine parameters each */
    int entryCount[2];             /* 0x1B98 entries submitted this frame (SubmitSpriteOamEntries) */
    OamUpload uploads[OAM_MAX_UPLOADS];              /* 0x1BA0 */
    unsigned int uploadCount;      /* 0x1BE0 */
} OamSystem;
WIDGET_FIELD(OamSystem, managersEx, 0x38);
WIDGET_FIELD(OamSystem, chunks, 0x98);
WIDGET_FIELD(OamSystem, orders, 0x1098);
WIDGET_FIELD(OamSystem, affines, 0x1698);
WIDGET_FIELD(OamSystem, entryCount, 0x1B98);
WIDGET_FIELD(OamSystem, uploads, 0x1BA0);
WIDGET_FIELD(OamSystem, uploadCount, 0x1BE0);
WIDGET_CHECK(sizeof(OamSystem) == 0x1BE4);
/* The code also loads the addresses of two members directly, which the
 * build links as symbols of their own; they are declared apart so that the
 * relocations stay the same. Names are proposals. */
#define gOamSystem target_021a0b70       /* data_021a0b70 */
#define gOamEntryCounts target_021a2708  /* data_021a2708, gOamSystem.entryCount */
#ifdef __cplusplus
extern "C" {
#endif
extern OamSystem gOamSystem;
extern OamManagerEx gOamManagers[2];     /* gOamSystem.managersEx */
extern int gOamEntryCounts[2];
#ifdef __cplusplus
}
#endif
/* The four functions a NitroSystem extended manager calls back
 * (NNSG2dOamExEntryFunctions, set by NNS_G2dSetOamManExEntryFunctions). */
typedef struct OamCallbacks {
    /* Main and sub engine functions; each forwards to the OAM manager of
     * its engine (the current names are misleading, see the renames). */
    void *getOamCapacity;          /* 0x0 LockMutex_021a0b70 / _021a0b8c */
    void *getAffineCapacity;       /* 0x4 UnlockMutex_021a0b70 / _021a0b8c */
    void *entryOam;                /* 0x8 AddMainOamEntry / AddSubOamEntry */
    void *entryAffine;             /* 0xC FreeToHeapA0B70_0200b4c0 / FreeToHeapA0B8C */
} OamCallbacks;

/* ---- Tagged text -----------------------------------------------------------
 * Message text is UTF-8 with tags: TEXT_TAG, then the tag's length in
 * bytes (counting TEXT_TAG), its group, and arguments. */
#define TEXT_TAG 0x1A
#define TEXT_NEWLINE 0x0A
/* Bytes of a tag, from TEXT_TAG. */
#define TEXT_TAG_LENGTH 1
#define TEXT_TAG_GROUP 2
#define TEXT_TAG_ARG0 3            /* the marker number of TEXT_GROUP_MARKER */
#define TEXT_TAG_ARG1 4
#define TEXT_TAG_ARG2 5            /* the colour of TEXT_GROUP_COLOR */
/* Groups. */
#define TEXT_GROUP_MARKER 0xFE     /* a position marker; draws nothing */
#define TEXT_GROUP_COLOR 0xFF      /* with ARG0 = 0, ARG2 is a colour code */
/* Groups 1 and 2 carry a 16-bit argument in ARG0-ARG1 (TextTagState). */

/* The text font, as MeasureTextLine reads it (NitroSystem's NNSG2dFont). */
typedef struct TextFont {
    const unsigned short *info;    /* 0x0 NNSG2dFontInformation; info[1] the replacement glyph */
    int (*readChar)(const unsigned char **text); /* 0x4 reads one character and moves on */
} TextFont;
#define GLYPH_NONE 0xFFFF          /* NNS_G2dFontFindGlyphIndex: no glyph */
#define GLYPH_WIDTHS_ADVANCE 2     /* the character width in NNSG2dCharWidths */

/* What a tag callback of the text drawing receives (NitroSystem's
 * NNSG2dTagCallbackInfo): the canvas, the text after TEXT_TAG, the pen
 * position and colour, and the caller's parameter. */
typedef struct TextTagInfo {
    void *charCanvas;              /* 0x00 NNSG2dTextCanvas: the character canvas, */
    void *font;                    /* 0x04 the font, */
    int horizontalSpacing;         /* 0x08 and the spacing */
    int verticalSpacing;           /* 0x0C */
    /* 0x10 the text, at the tag's length byte; a callback moves it past
     * the tag. */
    const unsigned char *text;
    int x;                         /* 0x14 */
    int y;                         /* 0x18 */
    int color;                     /* 0x1C the colour the following text is drawn in */
    void *param;                   /* 0x20 the caller's parameter (TextTagState) */
} TextTagInfo;
WIDGET_FIELD(TextTagInfo, text, 0x10);
WIDGET_FIELD(TextTagInfo, color, 0x1C);
WIDGET_FIELD(TextTagInfo, param, 0x20);

/* The parameter the tag callbacks at 0x0200b8a0 and 0x0200bd84 update
 * from tags of groups 1 and 2. Its users have not been read yet. */
typedef struct TextTagState {
    unsigned short mode;           /* 0x00 the tag's 16-bit argument */
    unsigned char pad2[0x4 - 0x2];
    int value;                     /* 0x04 group 2, modes 0-2: ARG2 */
    int width;                     /* 0x08 group 2: the width of the rest of the text */
    unsigned char pad0C[0x24 - 0xC];
    signed char flag;              /* 0x24 group 1: 1 for mode 4, else 0; group 2: 0 */
} TextTagState;
WIDGET_FIELD(TextTagState, value, 0x04);
WIDGET_FIELD(TextTagState, width, 0x08);
WIDGET_FIELD(TextTagState, flag, 0x24);

/* ---- Message text ----------------------------------------------------------
 * A message prepared for drawing (InitTextStringBuffer 0x0200c034,
 * FreeTextStringBuffer 0x0200c05c): ExpandTextMarkers copies a message
 * into a new heap buffer and puts the string args[n] in place of each
 * TEXT_GROUP_MARKER tag n; BuildTextPrefix copies only the first characters.
 * MenuTextBuffer in wwdiy/menu_ui.h is the same object (unknown0 is
 * `source`, text is `text`). */
#define MESSAGE_ARGS 17
#define MESSAGE_TEXT_SIZE 4096     /* the buffer ExpandTextMarkers allocates */
typedef struct MessageText {
    const unsigned char *source;   /* 0x00 the message last expanded */
    unsigned char *text;           /* 0x04 the expanded copy (heap) or 0 */
    const unsigned char *args[MESSAGE_ARGS]; /* 0x08 SetMessageArg (0x0200c250) */
} MessageText;
WIDGET_FIELD(MessageText, args, 0x08);
WIDGET_CHECK(sizeof(MessageText) == 0x4C);

/* ---- Message banks ---------------------------------------------------------
 * gMessageBank (data_021a2760): the game's 61 BMG message files, loaded
 * one at a time from the file table data_020c03d8 (MesgCommonW.bmg,
 * MesgMainMenuW.bmg, ... MesgTitle.bmg) by LoadMessageBank. A message id
 * is bank << 16 | index (GetMessageString). */
#define MESSAGE_BANKS 61
#define MESSAGE_ID(bank, index) ((bank) << 16 | (index))
#define MESSAGE_ID_BANK(id) (((id) >> 16) & 0xFFFF)
#define MESSAGE_ID_INDEX(id) ((id) & 0xFFFF)
typedef struct MessageBank {
    unsigned char *info[MESSAGE_BANKS];     /* 0x000 the INF1 block */
    /* 0x0F4 INF1's entries, one 32-bit offset into `strings` per message
     * (INF1 + BMG_INF1_ENTRIES). */
    unsigned char *entries[MESSAGE_BANKS];
    unsigned char *strings[MESSAGE_BANKS];  /* 0x1E8 DAT1's data (DAT1 + BMG_DAT1_DATA) */
    unsigned char *files[MESSAGE_BANKS];    /* 0x2DC the loaded file, 0 when not loaded */
} MessageBank;
WIDGET_FIELD(MessageBank, entries, 0x0F4);
WIDGET_FIELD(MessageBank, strings, 0x1E8);
WIDGET_FIELD(MessageBank, files, 0x2DC);
WIDGET_CHECK(sizeof(MessageBank) == 0x3D0);
/* BMG files: a 0x20-byte header with the block count at 0x0C, then blocks
 * of {magic, size}. */
#define BMG_HEADER_SIZE 0x20
#define BMG_BLOCK_COUNT 0x0C
#define BMG_INF1 0x31464E49        /* "INF1" */
#define BMG_DAT1 0x31544144        /* "DAT1" */
#define BMG_INF1_ENTRIES 0x10
#define BMG_DAT1_DATA 0x08
typedef struct BmgBlock {
    unsigned int magic;
    unsigned int size;             /* 0x04 bytes, header included */
} BmgBlock;

/* ---- Motion ----------------------------------------------------------------
 * The keyframe animation every display object has at 0x24
 * (DisplayObject.motion, 0x2C bytes; ConstructMotion 0x0200ccd0,
 * InitAnimationTrack, freed by DestructMotion). It moves the object by
 * an offset (x, y), shows or hides it, and can switch a sprite's cell
 * animation or play a sound at each keyframe. AdvanceKeyframes (0x0200cdc4)
 * moves `time` by delta * speed and interpolates x and y between the
 * keyframes around it with the earlier keyframe's curve. */
/* Interpolation curves (EvaluateAnimationCurve's mode, MotionKeyframe.curve);
 * each maps time in [start, end] to a value in [first, last]. */
enum MotionCurve {
    MOTION_CURVE_HOLD = 0,             /* stays at first */
    MOTION_CURVE_LINEAR = 1,
    MOTION_CURVE_EASE_IN = 2,          /* quadratic (InterpolateQuadratic) */
    MOTION_CURVE_EASE_IN_CUBIC = 3,    /* CubicInterpolate */
    MOTION_CURVE_EASE_OUT = 4,         /* curve 2 mirrored */
    MOTION_CURVE_EASE_OUT_CUBIC = 5,   /* curve 3 mirrored */
    /* 6: one cosine period around `last`, shrinking with the square of
     * the time left (InterpolateCosineEnvelope); a wobble that settles. */
    MOTION_CURVE_WOBBLE = 6,
    MOTION_CURVE_WOBBLE_FAST = 7,      /* the same with the phase squared */
    /* 8: 3u^3 + 2u^2 + 1 for u from -1 to 0 (EvaluateCubicCurve); passes
     * `last` and comes back, probably an overshoot. */
    MOTION_CURVE_OVERSHOOT = 8,
    MOTION_CURVE_ELASTIC = 9,                /* InterpolateElasticOut */
    MOTION_CURVE_BOUNCE = 10,          /* InterpolateBounceOut */
    MOTION_CURVE_EASE_IN_OUT = 11,     /* curve 2 to the middle, then mirrored */
    MOTION_CURVE_EASE_IN_OUT_CUBIC = 12
};
/* A keyframe (12 bytes; PushAnimationKeyframe 0x0200d7bc adds one). */
typedef struct MotionKeyframe {
    unsigned short time;           /* 0x0 in frames */
    /* 0x2 the cell animation a sprite switches to on reaching it; -1 keeps
     * the current one (AnimateSprite). */
    short animation;
    short x;                       /* 0x4 the offset */
    short y;                       /* 0x6 */
    /* 0x8 the sound played on reaching it (RunMotionCallbacks); -1
     * for none. */
    short sound;
    unsigned char curve;           /* 0xA enum MotionCurve, towards the next keyframe */
    unsigned char flags;           /* 0xB MOTION_KEY_* */
} MotionKeyframe;
WIDGET_CHECK(sizeof(MotionKeyframe) == 12);
/* MotionKeyframe.flags: the first three are copied to WidgetMotion.state. */
#define MOTION_KEY_SHOWN 0x01
#define MOTION_KEY_LOCKED 0x02
#define MOTION_KEY_PLAY_ONCE 0x04
#define MOTION_KEY_EVENT 0x08      /* counted in WidgetMotion.events when passed */
/* Byte 0x08: how the motion plays. Read and written as bit fields. */
typedef struct MotionControl {
    /* bit 0 time runs backwards (AdvanceKeyframes negates the delta). The
     * motion builders set it, which keeps the object at its first
     * keyframe until it is played forward (PlayMotionWithCallback). */
    unsigned char reverse : 1;
    unsigned char loop : 1;        /* bit 1 wraps around at either end */
    unsigned char paused : 1;      /* bit 2 AdvanceKeyframes does nothing */
    unsigned char bits3 : 5;
} MotionControl;
#define MOTION_REVERSE 0x01
#define MOTION_LOOP 0x02
#define MOTION_PAUSED 0x04
/* Byte 0x1C: the state AdvanceKeyframes leaves (DisplayMotionFlags in
 * wwdiy/display.h names the first three). */
typedef struct MotionState {
    unsigned char shown : 1;       /* bit 0 MOTION_KEY_SHOWN of the current keyframe */
    unsigned char locked : 1;      /* bit 1 MOTION_KEY_LOCKED */
    unsigned char playOnce : 1;    /* bit 2 MOTION_KEY_PLAY_ONCE */
    unsigned char atStart : 1;     /* bit 3 a reverse motion reached time 0 this step */
    unsigned char atEnd : 1;       /* bit 4 a forward motion reached the last keyframe this step */
    unsigned char looped : 1;      /* bit 5 a looping motion wrapped */
    unsigned char bits6 : 2;
} MotionState;
#define MOTION_AT_START 0x08
#define MOTION_AT_END 0x10
#define MOTION_LOOPED 0x20
#define MOTION_NOT_STARTED (-2)    /* WidgetMotion.keyframe before the first step */
typedef struct WidgetMotion {
    int time;                      /* 0x00 20.12 frames */
    int keyframeTime;              /* 0x04 time since the current keyframe */
    MotionControl control;         /* 0x08 */
    unsigned char pad9;
    /* 0x0A added to `time` when a looping motion wraps forwards; after a
     * wrap, keyframes that start before it count no event. */
    unsigned short loopStart;
    int speed;                     /* 0x0C 20.12, 0x1000 normal */
    short keyframe;                /* 0x10 the current keyframe; MOTION_NOT_STARTED */
    short animation;               /* 0x12 the current keyframe's `animation` */
    short x;                       /* 0x14 the interpolated offset */
    short y;                       /* 0x16 */
    short events;                  /* 0x18 MOTION_KEY_EVENT keyframes passed in the last step */
    short sound;                   /* 0x1A the `sound` of a keyframe reached in the last step, or -1 */
    MotionState state;             /* 0x1C */
    unsigned char pad1D[0x20 - 0x1D];
    /* 0x20 an MSL std::vector<MotionKeyframe>: KeyframeVectorPushBack grows it,
     * GetKeyframeVectorCapacity picks the new capacity. */
    MotionKeyframe *keyframes;
    unsigned int keyframeCount;    /* 0x24 */
    unsigned int keyframeCapacity; /* 0x28 */
} WidgetMotion;
WIDGET_FIELD(WidgetMotion, control, 0x08);
WIDGET_FIELD(WidgetMotion, loopStart, 0x0A);
WIDGET_FIELD(WidgetMotion, speed, 0x0C);
WIDGET_FIELD(WidgetMotion, keyframe, 0x10);
WIDGET_FIELD(WidgetMotion, x, 0x14);
WIDGET_FIELD(WidgetMotion, events, 0x18);
WIDGET_FIELD(WidgetMotion, sound, 0x1A);
WIDGET_FIELD(WidgetMotion, state, 0x1C);
WIDGET_FIELD(WidgetMotion, keyframes, 0x20);
WIDGET_FIELD(WidgetMotion, keyframeCapacity, 0x28);
WIDGET_CHECK(sizeof(WidgetMotion) == 0x2C);
/* The motion of a display object (DisplayObject, MenuWidget, ...). */
#define WIDGET_MOTION(object) ((WidgetMotion *)(object)->motion)
/* The most keyframes the vector may hold (12-byte elements). */
#define MOTION_MAX_KEYFRAMES 0x15555555

/* ---- Touch -----------------------------------------------------------------
 * Bits 0-2 of a display object's flags (0x20) are its touch shape, read as
 * one 3-bit field: CONTAINS (DisplayObjectContains 0x0200e078) tests a point
 * relative to screenX/screenY against touchWidth/touchHeight, which are
 * half sizes. RESET sets TOUCH_RECT. */
enum WidgetTouchShape {
    TOUCH_NONE = 0,                /* never inside */
    TOUCH_RECT = 1,                /* -w <= x < w, -h <= y < h */
    TOUCH_ELLIPSE = 2,             /* pixel centres inside the ellipse of radii w, h */
    TOUCH_RECT_INCLUSIVE = 3,      /* -w <= x <= w, -h <= y <= h */
    TOUCH_ELLIPSE_INCLUSIVE = 4    /* (x/w)^2 + (y/h)^2 <= 1 */
    /* other values: always inside */
};
typedef struct WidgetTouchBits {
    unsigned char shape : 3;
    unsigned char rest : 5;
} WidgetTouchBits;
#define WIDGET_TOUCH_BITS(object) ((WidgetTouchBits *)&(object)->flags)
/* Hold repeat delays RESET gives (DisplayObject.repeatDelay/Interval). */
#define TOUCH_REPEAT_DELAY 30
#define TOUCH_REPEAT_INTERVAL 15
/* Touch samples UpdateWidgetTouchButtonState looks at, at most. */
#define TOUCH_MAX_SAMPLES 120

#endif
