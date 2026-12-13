/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCompanySpriteFiles ov004_021e2fcc_usa_ghidra
#define FreeHeapLocked target_0200274c
#define LoadBackgroundGraphicsFromHeader target_02008154
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadTwoResources target_0200136c
#define InitPaletteBuffers target_02007de0
#define LoadBackgroundDefault target_02007f08
#define InitResourceBufferPool target_0200ac60
#define LoadSceneCharResource target_0200aff0
#define gPalettes target_021a0a6c
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/company.h"

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
/* Declared without parameters, as the matched code was built. */
extern u32 * LoadAndRegisterPaletteFile();
extern u32 * LoadAndRegisterTextureFile();
extern u32 target_021a0b70;            /* a resource buffer pool */
extern u32 target_021f0db8;            /* "Menu/Company" */
extern u32 target_021f0fec;            /* "CompanyO0.NCLR" */
extern u32 target_021f0ffc;            /* "CompanyO0.NCGR.P" */
extern u32 target_021f1010;            /* "CompanyO0.NCER" */
extern u32 target_021f1020;            /* "CompanyO0.NANR" */
extern void LoadTwoResources();
extern void FreeHeapLocked();
extern void InitPaletteBuffers();
extern void LoadBackgroundDefault();
extern void LoadBackgroundGraphicsFromHeader();
extern void InitResourceBufferPool();
extern void LoadSceneCharResource();

/* Loads the company's OBJ graphics from Menu/Company: resets the palette
 * buffers and the resource pool, frees the previous sprite files, loads
 * the CompanyO0 palette and characters, and keeps its cell and animation
 * files in spriteFiles (the widget groups are set up from them). */
void LoadCompanySpriteFiles(CompanyScene *scene)

{
  void *file;

  LoadTwoResources((undefined *)((u32)&target_021f0db8));
  InitPaletteBuffers(((u32)gPalettes));
  LoadBackgroundGraphicsFromHeader(0x18);
  LoadBackgroundGraphicsFromHeader(0x28);
  InitResourceBufferPool((undefined *)((u32)&target_021a0b70));
  if (scene->spriteFiles.files[0] != 0) {
    FreeHeapLocked(scene->spriteFiles.files[0]);
    scene->spriteFiles.files[0] = 0;
  }
  if (scene->spriteFiles.files[1] != 0) {
    FreeHeapLocked(scene->spriteFiles.files[1]);
    scene->spriteFiles.files[1] = 0;
  }
  LoadBackgroundDefault(((u32)gPalettes),0x38,((u32)&target_021f0fec),0);
  LoadSceneCharResource(0x30,((u32)&target_021f0ffc),0,1);
  file = LoadAndRegisterPaletteFile((int)&scene->spriteFiles.palette,((u32)&target_021f1010),0);
  scene->spriteFiles.files[0] = file;
  file = LoadAndRegisterTextureFile((int)&scene->spriteFiles.characters,((u32)&target_021f1020),0);
  scene->spriteFiles.files[1] = file;
  return;
}
