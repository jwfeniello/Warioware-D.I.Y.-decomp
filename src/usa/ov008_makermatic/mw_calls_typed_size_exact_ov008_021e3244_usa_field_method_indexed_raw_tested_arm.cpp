/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMakerSlotContents ov008_021e3244_usa_field_method_indexed_raw
#define SetEntryAnimation target_02011960
#define IsValidArchiveHeader target_0202da58
#define SetControlVisibility target_0200ea20
#define GetSpriteTileNumber target_0200aa84
#define IsRecordSongPatternUsed target_02032090
#define GetComicPanel target_02032274
#define DrawPatternThumbnail target_02039a64
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" s32 GetSpriteTileNumber(void *);
extern "C" s32 IsValidArchiveHeader(void *);
extern "C" s32 IsRecordSongPatternUsed(void *, int);
extern "C" u8 *GetComicPanel(void *, int);
extern "C" s32 DrawPatternThumbnail(void *, void *, void *, int);
extern "C" void SetControlVisibility(void *, int);
extern "C" void SetEntryAnimation(void *, int, int);

/* The sprite view this function uses: the palette is a bit field of the
 * OAM attribute (MakerMaticSprite.attributes bits 12-15). */
struct PatternSprite {
    u8 pad0[0xc8];
    u8 image[0x164 - 0xc8];
    u16 lo : 12;
    u16 palette : 4;
    u8 pad166[0x170 - 0x166];
};
/* A song pattern (MusicPattern of wwdiy/music.h), 0x114 bytes, from
 * offset 0x107 of a record (RECORD_SONG_PATTERNS_OFFSET of
 * wwdiy/record_player.h). */
struct SlotPattern {
    u8 data[0x114];
};
struct SlotRecord {
    u8 pad0[0x107];
    SlotPattern patterns[MAKERMATIC_PATTERNS];
};
/* A CanvasSurface (wwdiy/canvas.h) with the member function at 0x01ff87cc
 * that copies it to OBJ VRAM; the class name is part of the link name the
 * build resolves. */
struct Object_01ff87cc {
    u8 pad0[4];
    u8 *pixels;
    u8 pad8[0x28 - 8];
    void method_01ff87cc(s32, s32);
};

/* The chosen slot's data, as bytes from the scene. */
#define SLOT(scene) ((scene) + 0x24c8 + (gMakerMaticSlot << 16))
/* The record's pattern count (byte 0x102, RECORD_SONG_PATTERN_COUNT_OFFSET),
 * addressed from the scene. */
#define SLOT_PATTERN_COUNT 0x25ca
#define PATTERN_SPRITES(scene) ((PatternSprite *)((scene) + 0x2a684))
#define COMIC_SPRITES(scene) ((PatternSprite *)((scene) + 0x2ec5c))
/* comicPanels[i].pixels, addressed from the scene. */
#define COMIC_PANEL_PIXELS 0x22554
#define COMIC_PANELS 0x22550
#define PANEL_BITS_ROW 0x18            /* bytes per row of 8 pixels in the 1-bit panel */

/* Draws the chosen slot's contents on the slot screen. A record: the
 * pattern list is shown when the slot holds one; each of the 24 pattern
 * thumbnails is drawn (palette 2) when the song uses the pattern, the
 * first `count` marks light up and their thumbnails get palette 0. A
 * comic: the four 96 x 64 panels are converted from 1 bit to 4 bits per
 * pixel (set bits colour 1, clear ones colour 14) into comicPanels and
 * copied to the panel sprites' characters. Games are drawn elsewhere
 * (RefreshSelectedRecordPreview). Byte offsets as the retail code was
 * matched. */
extern "C" void DrawMakerSlotContents(u8 *scene)
{
    switch (gMakerMaticKind) {
    case MAKERMATIC_KIND_RECORD: {
        SetControlVisibility(scene + 0x2eb84, IsValidArchiveHeader(SLOT(scene)));
        if (IsValidArchiveHeader(SLOT(scene)) == 0)
            return;
        int count = (scene + (gMakerMaticSlot << 16))[SLOT_PATTERN_COUNT];
        int i = 0;
        do {
            SetEntryAnimation(PATTERN_SPRITES(scene) + MAKERMATIC_PATTERN_MARK + i, 0, 0);
            PatternSprite *thumbnail;
            if (IsRecordSongPatternUsed(SLOT(scene), i) != 0) {
                thumbnail = PATTERN_SPRITES(scene) + (i + MAKERMATIC_PATTERN_THUMBNAIL);
                SetEntryAnimation(thumbnail, 0, 0);
                DrawPatternThumbnail(scene, &((SlotRecord *)SLOT(scene))->patterns[i], thumbnail->image, 0);
            } else {
                thumbnail = PATTERN_SPRITES(scene) + (i + MAKERMATIC_PATTERN_THUMBNAIL);
                SetEntryAnimation(thumbnail, 1, 0);
            }
            thumbnail->palette = MAKERMATIC_PALETTE_UNUSED;
            i++;
        } while (i < MAKERMATIC_PATTERNS);
        for (i = 0; i < count; i++) {
            SetEntryAnimation(PATTERN_SPRITES(scene) + MAKERMATIC_PATTERN_MARK + i, 0, 1);
            PATTERN_SPRITES(scene)[i + MAKERMATIC_PATTERN_THUMBNAIL].palette = MAKERMATIC_PALETTE_USED;
        }
        break;
    }
    case MAKERMATIC_KIND_COMIC: {
        SetControlVisibility(scene + 0x2f7dc, IsValidArchiveHeader(SLOT(scene)));
        int i = 0;
        do {
            u8 *pixels = *(u8 **)(scene + i * sizeof(CanvasSurface) + COMIC_PANEL_PIXELS);
            u32 bits = (u32)GetComicPanel(SLOT(scene), i);
            int y = 0;
            do {
                int x = 0;
                do {
                    /* The pixel's bit in the 1-bit panel (8 x 8 tiles of 8 bytes,
                     * two pixels a step), then its nibble in the 4-bit canvas. */
                    u8 color = (u8)((*(u8 *)(bits + (((y << 1) & 7) + (((x << 1) & ~7) + ((y << 1) & ~7) * PANEL_BITS_ROW))) << ((x << 1) & 7)) & 0x80)
                        ? MAKERMATIC_PANEL_INK : MAKERMATIC_PANEL_PAPER;
                    int column = x % 32;
                    int offset = column / 8 * 32 + column % 8 / 2 + x / 32 * 0x800 / 2 + y / 8 * 0x100 / 2 + y % 8 * 4;
                    u8 pair = pixels[offset];
                    if (x & 1)
                        pixels[offset] = (pair & 0xf) + color * 16;
                    else
                        pixels[offset] = (pair & 0xf0) + color;
                    x++;
                } while (x < MAKERMATIC_PANEL_WIDTH);
                y++;
            } while (y < MAKERMATIC_PANEL_HEIGHT);
            ((Object_01ff87cc *)(scene + COMIC_PANELS + i * sizeof(CanvasSurface)))->method_01ff87cc(0x28, GetSpriteTileNumber(COMIC_SPRITES(scene)[i + MAKERMATIC_COMIC_PANEL].image) << 7);
            i++;
        } while (i < MAKERMATIC_COMIC_PANELS);
        break;
    }
    }
}
