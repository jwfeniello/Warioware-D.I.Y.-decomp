/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetShelfMediaLook main_0203d36c_usa_scoped_locals_v0
#define ClampU8 target_0203d480
#define ClampU32 target_0203d49c
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

/* Clamp a value to [low, high] in place. */
void ClampU8();
void ClampU32();

/* CreationHeader bytes the shelf reads (not yet named in wwdiy/save.h):
 * the design (0-7, 8 or more special), the sticker and the two colours. */
#define HEADER_DESIGN(header) (((u8 *)(header))[0xA6])
#define HEADER_STICKER(header) (((u8 *)(header))[0xA7])
#define HEADER_COLOR(header) (((u8 *)(header))[0xA8])
#define HEADER_ACCENT_COLOR(header) (((u8 *)(header))[0xA9])

/* Sets a shelf item's look from its creation's header: the colours, the
 * special flag (design 8 or more), and the image cell, which picks the
 * package by kind, design, sticker and whether the two colours match.
 * Comics (kind 2) always use design 0. The special flag is written with
 * the mask and shift kept from the retail code; a bit-field store
 * compiles differently. */
void SetShelfMediaLook(ShelfMedia *media, void *header, s32 kind) {
    u32 design;
    u32 sticker;
    s32 special;

    design = (u32) HEADER_DESIGN(header);
    sticker = (u32) HEADER_STICKER(header);
    if (kind == 2) {
        design = 0;
    }
    media->color = (u8) HEADER_COLOR(header);
    media->accentColor = (u8) HEADER_ACCENT_COLOR(header);
    if (design >= 8U) {
        special = 1;
    } else {
        special = 0;
    }
    ((u8 *)media)[0x172] = (u8) ((((u8 *)media)[0x172] & ~SHELF_MEDIA_SPECIAL) | ((u32) (special << 0x1F) >> 0x1B));
    ClampU32(&design, 0U, SHELF_MEDIA_MAX_VALUE);
    ClampU8(&media->color, 0U, SHELF_MEDIA_MAX_VALUE);
    ClampU32(&sticker, 0U, SHELF_MEDIA_MAX_VALUE);
    ClampU8(&media->accentColor, 0U, SHELF_MEDIA_MAX_VALUE);
    if (media->bit5) {
        MENU_SPRITE_CELL(&media->sprite) = SHELF_CELL_BIT5;
        return;
    }
    if (media->special) {
        MENU_SPRITE_CELL(&media->sprite) = SHELF_CELL_SPECIAL;
        return;
    }
    MENU_SPRITE_CELL(&media->sprite) = (s16) (((sticker + (design * 8)) * 2) + SHELF_CELL_FIRST
        + (media->color == media->accentColor ? 1 : 0) + (kind << 7));
}
