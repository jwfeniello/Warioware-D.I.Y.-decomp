/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildRotatedStampImage ov017_021f0180_usa_Function
#define MIi_CpuCopyFast target_020955c4
#define GetCanvasPixel target_01ff8a38
#define SetCanvasPixel target_01ff89bc
#define InitCanvasSurface target_01ff82f0
#define SetEntryAnimation target_02011960
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define CopyClampedBufferRange target_01ff8488
#define LoadCellBankFile target_0200b288
#define gGraphicsEditTarget target_021a2c94
#define GetSpriteTileNumber target_0200aa84
#define DestructSpriteImage target_02009ec8
#define CopyCanvasSurface target_01ff8230
#define ReleaseImageBuffer target_01ff8364
#define SetRomDirectory target_0200136c
#define InitSpriteImage target_02009e34
#define GetSpriteImageOamX target_0200ab8c
#define FreeHeapLocked target_0200274c
#define FillCanvas target_01ff8398
#define QueueCanvasToVram target_01ff87cc
#define SetControlVisibility target_0200ea20
#define str_Menu_GTG_ov017 target_022052c4
#define BuildRotatedStampImage_data_02202c94 target_02202c94
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* The 0xA4-byte sprite object of a widget (GraphicsWidget.image), used on
 * its own to read the size and tiles of one stamp of the sheet. */
struct StampSprite {
    s16 frame;          /* 0x00 stamp index (page * 11 + item) */
    u8 pad2[0x16];
    u32 resource;       /* 0x18 the sheet loaded by LoadCellBankFile */
    u8 pad1c[0x88];
};

#define STAMPS_PER_PAGE 11
#define IS_RECORD_SLOT() (gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL || gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL_PART)
/* The editable stamps (64x64 piece edits, subEditLarge) are the last
 * category: 4 for record slots, 3 otherwise (ExitGraphicsZoomedEditMode
 * selects the same). Each is 64x64 at 4 bpp, 0x800 bytes, from
 * stampData + 4. */
#define OWN_STAMP_CATEGORY (4 - (IS_RECORD_SLOT() ? 0 : 1))
#define OWN_STAMP_BYTES 0x800
#define ICON_SIZE 16

extern "C" void SetRomDirectory(void *);
extern "C" void *LoadCellBankFile(u32 *, u32, s32);
extern "C" void InitSpriteImage(void *);
extern "C" s32 GetSpriteImageOamX(void *);
extern "C" s32 GetSpriteTileNumber(void *);
extern "C" void FreeHeapLocked(void *);
extern "C" void DestructSpriteImage(void *);
extern "C" void ConstructImageBuffer(GraphicsSurface *);
extern "C" void DestructImageBuffer(GraphicsSurface *);
extern "C" void InitCanvasSurface(GraphicsSurface *, s32, s32);
extern "C" void CopyClampedBufferRange(GraphicsSurface *, s32, const void *, s32, s32);
extern "C" void FillCanvas(GraphicsSurface *, s32);
extern "C" void CopyCanvasSurface(GraphicsSurface *, GraphicsSurface *);
extern "C" void MIi_CpuCopyFast(const void *source, void *destination, s32 size);
extern "C" void ReleaseImageBuffer(GraphicsSurface *);
extern "C" s32 GetCanvasPixel(GraphicsSurface *, s32, s32);
extern "C" void SetCanvasPixel(GraphicsSurface *, s32, s32, s32);
extern "C" void SetEntryAnimation(GraphicsWidget *, s32, s32);
extern "C" void QueueCanvasToVram(GraphicsSurface *, s32, s32);
extern "C" void SetControlVisibility(GraphicsWidget *, s32);

extern "C" u8 str_Menu_GTG_ov017[];
extern "C" s32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
extern "C" u32 BuildRotatedStampImage_data_02202c94[][5]; /* stamp sheet files: [record slot][category] */

/* Builds the image of the chosen stamp (stampItemPage * 11 + stampItem of
 * stampCategoryGroup.selected) as the stamp tool draws it. Reads the
 * stamp's size (16, 32, 48, 64 or 128 px) from its sprite, copies its tiles
 * out of stampSheet (or, for the own stamps, out of stampData) and puts the
 * sprite pieces of 48 and 128 px stamps in plain tile order. Then writes
 * the stamp rotated by stampRotation (quarter turns) and flipped by
 * stampFlip into selectionPixels (one byte per pixel, size in
 * selectionWidth/Height) and stampImage, puts stampImage back in sprite
 * piece order, and shows it on toolPanel[6] for stamps of 3 tiles or
 * more. Last, writes its 16x16 icon (from the stamp icons in
 * images2524[1], or the own stamp scaled down by 4) rotated and flipped the
 * same way at (8, 8) of glyphSurface, and sets glyphReady and
 * glyphVramTarget = vramTarget. */
extern "C" void BuildRotatedStampImage(GraphicsEditor *editor, s32 vramTarget) {
    StampSprite sprite;
    GraphicsSurface image;     /* the stamp in plain tile order */
    GraphicsSurface pieces;    /* the stamp in sprite piece order */
    GraphicsSurface ownStamps;
    u32 sheet;
    void *file;
    s32 n; s32 tile; u32 tiles; u16 size;

    SetRomDirectory(str_Menu_GTG_ov017);
    sheet = 0;
    s32 category = editor->stampCategoryGroup.selected;
    file = LoadCellBankFile(&sheet, BuildRotatedStampImage_data_02202c94[IS_RECORD_SLOT() ? 1 : 0][category], 0);
    InitSpriteImage(&sprite);
    sprite.resource = sheet;
    sprite.frame = editor->stampItemPage * STAMPS_PER_PAGE + editor->stampItem;
    n = GetSpriteImageOamX(&sprite); /* 0: no stamp */
    size = (0x200 - n) << 1;
    tile = GetSpriteTileNumber(&sprite);
    if (file != 0) FreeHeapLocked(file);
    if (n == 0) {
        DestructSpriteImage(&sprite);
        return;
    }
    DestructSpriteImage(&sprite);
    ConstructImageBuffer(&image);
    ConstructImageBuffer(&pieces);
    tiles = (u32)size >> 3;
    InitCanvasSurface(&image, tiles, tiles);
    InitCanvasSurface(&pieces, tiles, tiles);
    CopyClampedBufferRange(&pieces, 0, editor->stampSheet.pixels, tile << 8, pieces.size);
    if (editor->stampCategoryGroup.selected == OWN_STAMP_CATEGORY) {
        CopyClampedBufferRange(&pieces, 0, (u8 *)editor->stampData + 4,
                               (editor->stampItemPage * STAMPS_PER_PAGE + editor->stampItem) * OWN_STAMP_BYTES, pieces.size);
    }
    editor->selectionWidth = ICON_SIZE;
    editor->selectionHeight = ICON_SIZE;
    editor->selectionData = editor->selectionPixels;
    FillCanvas(&editor->glyphSurface, 0);
    editor->selectionWidth = size;
    editor->selectionHeight = size;
    editor->selectionData = editor->selectionPixels;

    /* 48 and 128 px stamps are sprites of 4 pieces: 32x32, 16x32, 32x16 and
     * 16x16, or four 64x64 (4 bpp, 0x20 bytes a tile). */
    switch (size) {
    case 0x10:
    case 0x20:
    case 0x40:
        CopyCanvasSurface(&image, &pieces);
        break;
    case 0x30:
        for (s32 x = 0; x < 4; x++) {
            MIi_CpuCopyFast(pieces.pixels + (x << 7), image.pixels + x * 0xc0, 0x80);
            MIi_CpuCopyFast(pieces.pixels + 0x200 + (x << 6), image.pixels + 0x80 + x * 0xc0, 0x40);
        }
        for (s32 x = 0; x < 2; x++) {
            MIi_CpuCopyFast(pieces.pixels + 0x300 + (x << 7), image.pixels + 0x300 + x * 0xc0, 0x80);
            MIi_CpuCopyFast(pieces.pixels + 0x400 + (x << 6), image.pixels + 0x380 + x * 0xc0, 0x40);
        }
        break;
    case 0x80:
        for (s32 x = 0; x < 8; x++) {
            MIi_CpuCopyFast(pieces.pixels + (x << 8), image.pixels + (x << 9), 0x100);
            MIi_CpuCopyFast(pieces.pixels + 0x800 + (x << 8), image.pixels + 0x100 + (x << 9), 0x100);
            MIi_CpuCopyFast(pieces.pixels + 0x1000 + (x << 8), image.pixels + 0x1000 + (x << 9), 0x100);
            MIi_CpuCopyFast(pieces.pixels + 0x1800 + (x << 8), image.pixels + 0x1100 + (x << 9), 0x100);
        }
        break;
    }

    ReleaseImageBuffer(&editor->stampImage);
    InitCanvasSurface(&editor->stampImage, tiles, tiles);
    switch (editor->stampRotation) {
    case 0: {
        s32 last = size - 1;
        { s32 x; u8 *row;
        for (s32 y = 0; y < size; y++) {
            row = editor->selectionPixels + y * size;
            for (x = 0; x < size; x++) {
                u8 v = GetCanvasPixel(&image, editor->stampFlip ? last - x : x, y);
                row[x] = v;
                SetCanvasPixel(&editor->stampImage, x, y, v);
            }
        } }
        break;
    }
    case 1: {
        s32 x;
        s32 last = size - 1;
        for (s32 y = 0; y < size; y++) {
            u8 *row = editor->selectionPixels + y * size;
            for (x = 0; x < size; x++) {
                u8 v = GetCanvasPixel(&image, editor->stampFlip ? last - y : y, last - x);
                row[x] = v;
                SetCanvasPixel(&editor->stampImage, x, y, v);
            }
        }
        break;
    }
    case 2: {
        s32 x;
        s32 last = size - 1;
        for (s32 y = 0; y < size; y++) {
            u8 *row = editor->selectionPixels + y * size;
            for (x = 0; x < size; x++) {
                u8 v = GetCanvasPixel(&image, editor->stampFlip ? x : last - x, last - y);
                row[x] = v;
                SetCanvasPixel(&editor->stampImage, x, y, v);
            }
        }
        break;
    }
    case 3: {
        s32 last = size - 1;
        { s32 x; u8 *row;
        for (s32 y = 0; y < size; y++) {
            row = editor->selectionPixels + y * size;
            for (x = 0; x < size; x++) {
                u8 v = GetCanvasPixel(&image, editor->stampFlip ? y : last - y, x);
                row[x] = v;
                SetCanvasPixel(&editor->stampImage, x, y, v);
            }
        } }
        break;
    }
    }
    CopyCanvasSurface(&image, &editor->stampImage);

    /* Back to sprite piece order for the sprite tiles. */
    switch (size) {
    case 0x10:
    case 0x20:
    case 0x40:
        break;
    case 0x30:
        for (s32 x = 0; x < 4; x++) {
            MIi_CpuCopyFast(image.pixels + x * 0xc0, editor->stampImage.pixels + (x << 7), 0x80);
            MIi_CpuCopyFast(image.pixels + 0x80 + x * 0xc0, editor->stampImage.pixels + 0x200 + (x << 6), 0x40);
        }
        for (s32 x = 0; x < 2; x++) {
            MIi_CpuCopyFast(image.pixels + 0x300 + x * 0xc0, editor->stampImage.pixels + 0x300 + (x << 7), 0x80);
            MIi_CpuCopyFast(image.pixels + 0x380 + x * 0xc0, editor->stampImage.pixels + 0x400 + (x << 6), 0x40);
        }
        break;
    case 0x80:
        for (s32 x = 0; x < 8; x++) {
            MIi_CpuCopyFast(image.pixels + (x << 9), editor->stampImage.pixels + (x << 8), 0x100);
            MIi_CpuCopyFast(image.pixels + 0x100 + (x << 9), editor->stampImage.pixels + 0x800 + (x << 8), 0x100);
            MIi_CpuCopyFast(image.pixels + 0x1000 + (x << 9), editor->stampImage.pixels + 0x1000 + (x << 8), 0x100);
            MIi_CpuCopyFast(image.pixels + 0x1100 + (x << 9), editor->stampImage.pixels + 0x1800 + (x << 8), 0x100);
        }
        break;
    }

    switch (editor->selectionWidth) {
    case 0x10: SetEntryAnimation(&editor->toolPanel[6], 0, 0); break;
    case 0x20: SetEntryAnimation(&editor->toolPanel[6], 0, 1); break;
    case 0x30: SetEntryAnimation(&editor->toolPanel[6], 0, 2); break;
    case 0x40: SetEntryAnimation(&editor->toolPanel[6], 0, 3); break;
    case 0x80: SetEntryAnimation(&editor->toolPanel[6], 0, 4); break;
    }
    QueueCanvasToVram(&editor->stampImage, 0x28, GetSpriteTileNumber(editor->toolPanel[6].image) << 7);
    /* widthTiles is compared unsigned: the int compare compiles differently. */
    SetControlVisibility(&editor->toolPanel[6], (u32)editor->stampImage.widthTiles >= 3 ? 1 : 0);
    ReleaseImageBuffer(&image);
    InitCanvasSurface(&image, 2, 2);
    if (editor->stampCategoryGroup.selected == OWN_STAMP_CATEGORY) {
        ConstructImageBuffer(&ownStamps);
        InitCanvasSurface(&ownStamps, 8, 0xb0);
        CopyClampedBufferRange(&ownStamps, 0, (u8 *)editor->stampData + 4, 0, 0xb000);
        { s32 x;
        for (s32 y = 0; y < 0x10; y++) {
            for (x = 0; x < 0x10; x++) {
                SetCanvasPixel(&image, x, y, GetCanvasPixel(&ownStamps, x << 2, ((editor->stampItemPage * STAMPS_PER_PAGE + editor->stampItem) << 6) + (y << 2)));
            }
        } }
        DestructImageBuffer(&ownStamps);
    } else {
        s32 iconX = editor->stampItem << 4;
        s32 iconY = editor->stampItemPage << 4;
        { s32 x;
        for (s32 y = 0; y < 0x10; y++) {
            for (x = 0; x < 0x10; x++) {
                SetCanvasPixel(&image, x, y, GetCanvasPixel(&editor->images2524[1], x + iconX, y + iconY));
            }
        } }
    }
    switch (editor->stampRotation) {
    case 0: {
        { s32 x;
        for (s32 y = 0; y < 0x10; y++) {
            for (x = 0; x < 0x10; x++) {
                u8 t = GetCanvasPixel(&image, editor->stampFlip ? 0xf - x : x, y);
                SetCanvasPixel(&editor->glyphSurface, x + 8, y + 8, t);
            }
        } }
        break;
    }
    case 1: {
        for (s32 y = 0; y < 0x10; y++) {
            for (s32 x = 0; x < 0x10; x++) {
                u8 t = GetCanvasPixel(&image, editor->stampFlip ? 0xf - y : y, 0xf - x);
                SetCanvasPixel(&editor->glyphSurface, x + 8, y + 8, t);
            }
        }
        break;
    }
    case 2: {
        for (s32 y = 0; y < 0x10; y++) {
            for (s32 x = 0; x < 0x10; x++) {
                u8 t = GetCanvasPixel(&image, editor->stampFlip ? x : 0xf - x, 0xf - y);
                SetCanvasPixel(&editor->glyphSurface, x + 8, y + 8, t);
            }
        }
        break;
    }
    case 3: {
        for (s32 y = 0; y < 0x10; y++) {
            for (s32 x = 0; x < 0x10; x++) {
                u8 t = GetCanvasPixel(&image, editor->stampFlip ? y : 0xf - y, x);
                SetCanvasPixel(&editor->glyphSurface, x + 8, y + 8, t);
            }
        }
        break;
    }
    }
    editor->glyphReady = 1;
    editor->glyphVramTarget = vramTarget;
    DestructImageBuffer(&pieces);
    DestructImageBuffer(&image);
}
