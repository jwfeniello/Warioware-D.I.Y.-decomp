/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTitlePalette ov000_021e1d7c_usa_ghidra
#define LoadTwoResources target_0200136c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFile_02007a6c target_02007a6c
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 GetSpriteShapeSizeIndex();
extern u32 LoadPaletteFile_02007a6c();
/* data_ov000_021e2020: per palette file three words, in 16-colour
 * palettes (32 bytes): probably the destination, the source and the
 * count, which the code scales to bytes. Read through three symbols
 * (021e2020, 021e2024, 021e2028) as in the matched code. */
extern u8 target_021e2020[];
extern u8 target_021e2024[];
extern u8 target_021e2028[];
/* data_ov000_021e2f9c: the palette files. */
extern u8 target_021e2f9c[];
/* data_ov000_021e3424: "Menu/Title", the folder LoadTwoResources opens. */
extern u8 target_021e3424[];
extern void LoadTwoResources();

#define PALETTE_RECORD_BYTES 12
#define PALETTE_BYTES_SHIFT 5          /* 32 bytes a 16-colour palette */

/* Loads palette file `index` into the BG or OBJ palette of `target`
 * (GRAPHICS_* flags) with the placement of its record. */
void LoadTitlePalette(TitleScreen *title,int target,int index)

{
  int palette;
  int record;

  LoadTwoResources((u8 *)((u32)target_021e3424));
  palette = GetSpriteShapeSizeIndex(target);
  record = index * PALETTE_RECORD_BYTES;
  LoadPaletteFile_02007a6c((u8 *)(palette * sizeof(PaletteBuffer) + ((u32)gPalettes)),*(u8 **)(index * 4 + ((u32)target_021e2f9c)),
                *(int *)(&(*(u8 *)target_021e2020) + record) << PALETTE_BYTES_SHIFT,*(int *)(&(*(u8 *)target_021e2024) + record) << PALETTE_BYTES_SHIFT,
                *(int *)(&(*(u8 *)target_021e2028) + record) << PALETTE_BYTES_SHIFT);
  return;
}
