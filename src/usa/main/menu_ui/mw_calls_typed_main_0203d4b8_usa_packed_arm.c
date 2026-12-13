/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyShelfMediaLook main_0203d4b8_usa_packed
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef short s16;
typedef unsigned char u8;

/* Copies a shelf item's look (colours, special flag and image cell) from
 * another item, as after two items swap slots. The flag is stored with the
 * mask and shift kept from the retail code; a bit-field store compiles
 * differently. */
void CopyShelfMediaLook(ShelfMedia *media, ShelfMedia *from) {
    media->color = (u8) from->color;
    media->accentColor = (u8) from->accentColor;
    ((u8 *)media)[0x172] = (u8) ((((u8 *)media)[0x172] & ~SHELF_MEDIA_SPECIAL) | ((u32) (from->special << 0x1F) >> 0x1B));
    MENU_SPRITE_CELL(&media->sprite) = (s16) MENU_SPRITE_CELL(&from->sprite);
}
