/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCompanySpriteFiles ov004_021e2fcc_usa_ghidra
#define FreeHeapLocked target_0200274c
#define ClearGraphicsVram target_02008154
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define gOamSystem target_021a0b70
#define str_Menu_Company target_021f0db8
#define str_CompanyO0_NCLR target_021f0fec
#define str_CompanyO0_NCGR_P target_021f0ffc
#define str_CompanyO0_NCER target_021f1010
#define str_CompanyO0_NANR target_021f1020
#define SetRomDirectory target_0200136c
#define InitPalettes target_02007de0
#define LoadPaletteFileForTarget target_02007f08
#define InitOamSystem target_0200ac60
#define LoadObjCharFile target_0200aff0
#define gPalettes target_021a0a6c
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/company.h"

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
/* Declared without parameters, as the matched code was built. */
extern u32 * LoadCellBankFile();
extern u32 * LoadAnimationBankFile();
extern u32 gOamSystem;            /* a resource buffer pool */
extern u32 str_Menu_Company;            /* "Menu/Company" */
extern u32 str_CompanyO0_NCLR;            /* "CompanyO0.NCLR" */
extern u32 str_CompanyO0_NCGR_P;            /* "CompanyO0.NCGR.P" */
extern u32 str_CompanyO0_NCER;            /* "CompanyO0.NCER" */
extern u32 str_CompanyO0_NANR;            /* "CompanyO0.NANR" */
extern void SetRomDirectory();
extern void FreeHeapLocked();
extern void InitPalettes();
extern void LoadPaletteFileForTarget();
extern void ClearGraphicsVram();
extern void InitOamSystem();
extern void LoadObjCharFile();

/* Loads the company's OBJ graphics from Menu/Company: resets the palette
 * buffers and the resource pool, frees the previous sprite files, loads
 * the CompanyO0 palette and characters, and keeps its cell and animation
 * files in spriteFiles (the widget groups are set up from them). */
void LoadCompanySpriteFiles(CompanyScene *scene)

{
  void *file;

  SetRomDirectory((undefined *)((u32)&str_Menu_Company));
  InitPalettes(((u32)gPalettes));
  ClearGraphicsVram(0x18);
  ClearGraphicsVram(0x28);
  InitOamSystem((undefined *)((u32)&gOamSystem));
  if (scene->spriteFiles.files[0] != 0) {
    FreeHeapLocked(scene->spriteFiles.files[0]);
    scene->spriteFiles.files[0] = 0;
  }
  if (scene->spriteFiles.files[1] != 0) {
    FreeHeapLocked(scene->spriteFiles.files[1]);
    scene->spriteFiles.files[1] = 0;
  }
  LoadPaletteFileForTarget(((u32)gPalettes),0x38,((u32)&str_CompanyO0_NCLR),0);
  LoadObjCharFile(0x30,((u32)&str_CompanyO0_NCGR_P),0,1);
  file = LoadCellBankFile((int)&scene->spriteFiles.cells,((u32)&str_CompanyO0_NCER),0);
  scene->spriteFiles.files[0] = file;
  file = LoadAnimationBankFile((int)&scene->spriteFiles.animations,((u32)&str_CompanyO0_NANR),0);
  scene->spriteFiles.files[1] = file;
  return;
}
