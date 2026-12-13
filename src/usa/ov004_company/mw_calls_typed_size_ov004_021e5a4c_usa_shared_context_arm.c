/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTechniqueGroupColors ov004_021e5a4c_usa_shared_context
#define GetSpriteShapeSizeIndex target_02007eb0
#define SetupSpriteWithResource target_02007a40
#define gPalettes target_021a0a6c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
#include "wwdiy/company.h"

s32 GetSpriteShapeSizeIndex(s32);
void SetupSpriteWithResource(void *, s32, void *, s32, s32);

/* Palette buffer indexes by VRAM target (GetSpriteShapeSizeIndex): sub
 * BG and main BG. */
#define TARGET_SUB_BG (GRAPHICS_SUB_ENGINE | GRAPHICS_BG)
#define TARGET_MAIN_BG (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)
/* One 16-colour palette: 0x20 bytes. Group g's colours are palette g of
 * the Roll palettes; they go to sub BG palette 5 (byte 0xA0) and, in the
 * problem room, to main BG palette 2 (byte 0x40). */
#define PALETTE_BYTES 0x20
#define SUB_DEST 0xA0
#define MAIN_DEST 0x40

/* Colours the screen for technique `technique`'s group of eight: copies
 * the group's palette from the CompanyBDojoTRoll palette to the sub BG,
 * and in the problem room also from CompanyBDojoBRoll to the main BG.
 * The four cases are identical in the matched code; the group is written
 * as the compiler's shifts for (s16)(technique / 8). */
void SetTechniqueGroupColors(CompanyScene *scene, s32 room, s16 technique) {
  PaletteBuffer *context = gPalettes;

  s32 group;

  group = (s32)((technique + ((u32)(technique >> 2) >> 0x1D)) << 0xD) >> 0x10;
  switch (group) {
  default:
    break;
  case 0:
    SetupSpriteWithResource(
        &context[GetSpriteShapeSizeIndex(TARGET_SUB_BG)], SUB_DEST,
        scene->palettes[0], group << 5, PALETTE_BYTES);
    break;
  case 1:
    SetupSpriteWithResource(
        &context[GetSpriteShapeSizeIndex(TARGET_SUB_BG)], SUB_DEST,
        scene->palettes[0], group << 5, PALETTE_BYTES);
    break;
  case 2:
    SetupSpriteWithResource(
        &context[GetSpriteShapeSizeIndex(TARGET_SUB_BG)], SUB_DEST,
        scene->palettes[0], group << 5, PALETTE_BYTES);
    break;
  case 3:
    SetupSpriteWithResource(
        &context[GetSpriteShapeSizeIndex(TARGET_SUB_BG)], SUB_DEST,
        scene->palettes[0], group << 5, PALETTE_BYTES);
    break;
  }
  if (room != COMPANY_ROOM_PROBLEM) {
    return;
  }
  switch (group) {
  case 0:
    SetupSpriteWithResource(
        &context[GetSpriteShapeSizeIndex(TARGET_MAIN_BG)], MAIN_DEST,
        scene->palettes[1], group << 5, PALETTE_BYTES);
    return;
  case 1:
    SetupSpriteWithResource(
        &context[GetSpriteShapeSizeIndex(TARGET_MAIN_BG)], MAIN_DEST,
        scene->palettes[1], group << 5, PALETTE_BYTES);
    return;
  case 2:
    SetupSpriteWithResource(
        &context[GetSpriteShapeSizeIndex(TARGET_MAIN_BG)], MAIN_DEST,
        scene->palettes[1], group << 5, PALETTE_BYTES);
    return;
  case 3:
    SetupSpriteWithResource(
        &context[GetSpriteShapeSizeIndex(TARGET_MAIN_BG)], MAIN_DEST,
        scene->palettes[1], group << 5, PALETTE_BYTES);
    return;
  default:
    return;
  }
}
