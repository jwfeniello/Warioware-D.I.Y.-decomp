/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowExplanationPicture ov004_021e5fcc_usa_global_method
#define gSubBg1 target_021a0b34
#define LoadTwoResources target_0200136c_a1
#define SetupSpriteWithResource target_02007a40_a5
#define GetSpriteShapeSizeIndex target_02007eb0_a1
#define gExplanationPictures target_021ee398
#define FillTileGrid target_020095d4_a2
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/company.h"
typedef int s32;
typedef unsigned char u8;

#define TARGET_SUB_BG (GRAPHICS_SUB_ENGINE | GRAPHICS_BG)
/* The page picture uses BG palette 11 of the sub screen: 16 colours
 * (0x20 bytes) copied to byte 0x160 of the palette buffer from row `page`
 * of the explanation palette (palettes[2]). */
#define PICTURE_PALETTE 11
#define PALETTE_BYTES 0x20

extern "C" s32 LoadTwoResources(s32);
extern "C" s32 SetupSpriteWithResource(s32, s32, s32, s32, s32);
extern "C" s32 GetSpriteShapeSizeIndex(s32);
extern "C" u8 target_021f0db8[];       /* "Menu/Company" */
/* data_ov004_021ee398: per technique, COMPANY_HINT_PAGES tilemap files
 * of the pages' pictures (null past the technique's last page). */
extern "C" const char *gExplanationPictures[][COMPANY_HINT_PAGES];
extern "C" void FillTileGrid(void *, s32);

/* The tilemap loader is called as a member function of a class of its
 * own; the mangled name is the link name. */
struct Object_021a0b34 {
    void method_02009380(s32, s32, s32);
};

/* Shows the picture of explanation page `page` of technique `technique`
 * on sub BG1: its palette row into BG palette PICTURE_PALETTE and its
 * tilemap file (data_ov004_021ee398) into gSubBg1 with that palette. */
extern "C" void ShowExplanationPicture(CompanyScene *scene, short technique, u8 page)
{
  LoadTwoResources((s32)target_021f0db8);
  SetupSpriteWithResource((s32)&gPalettes[GetSpriteShapeSizeIndex(TARGET_SUB_BG)],
                          PICTURE_PALETTE * PALETTE_BYTES, (s32)scene->palettes[2],
                          page * PALETTE_BYTES, PALETTE_BYTES);
  ((Object_021a0b34 *)&gSubBg1)->method_02009380((s32)gExplanationPictures[technique][page], 0, 0);
  FillTileGrid(&gSubBg1, PICTURE_PALETTE);
}
