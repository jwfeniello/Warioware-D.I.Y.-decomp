/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadStoragePaletteAndTextures ov004_021e2fcc_usa_ghidra
#define gPalettes target_021a0a6c
#define FreeHeapLocked target_0200274c
#define LoadBackgroundGraphicsFromHeader target_02008154
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadTwoResources target_0200136c
#define InitPaletteBuffers target_02007de0
#define LoadBackgroundDefault target_02007f08
#define InitResourceBufferPool target_0200ac60
#define LoadSceneCharResource target_0200aff0
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern u32 * LoadAndRegisterPaletteFile();
extern u32 * LoadAndRegisterTextureFile();
extern u32 gPalettes;
extern u32 target_021a0b70;
extern u32 target_021f0db8;
extern u32 target_021f0fec;
extern u32 target_021f0ffc;
extern u32 target_021f1010;
extern u32 target_021f1020;
extern void LoadTwoResources();
extern void FreeHeapLocked();
extern void InitPaletteBuffers();
extern void LoadBackgroundDefault();
extern void LoadBackgroundGraphicsFromHeader();
extern void InitResourceBufferPool();
extern void LoadSceneCharResource();

void LoadStoragePaletteAndTextures(undefined *arg0)

{
  undefined *puVar1;
  
  LoadTwoResources((undefined *)((u32)&target_021f0db8));
  InitPaletteBuffers(((u32)&gPalettes));
  LoadBackgroundGraphicsFromHeader(0x18);
  LoadBackgroundGraphicsFromHeader(0x28);
  InitResourceBufferPool((undefined *)((u32)&target_021a0b70));
  if (*(int *)(arg0 + 0x2c40) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x2c40));
    *(undefined4 *)(arg0 + 0x2c40) = 0;
  }
  if (*(int *)(arg0 + 0x2c44) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x2c44));
    *(undefined4 *)(arg0 + 0x2c44) = 0;
  }
  LoadBackgroundDefault(((u32)&gPalettes),0x38,((u32)&target_021f0fec),0);
  LoadSceneCharResource(0x30,((u32)&target_021f0ffc),0,1);
  puVar1 = LoadAndRegisterPaletteFile((int)(arg0 + 0x2c48),((u32)&target_021f1010),0);
  *(undefined **)(arg0 + 0x2c40) = puVar1;
  puVar1 = LoadAndRegisterTextureFile((int)(arg0 + 0x2c4c),((u32)&target_021f1020),0);
  *(undefined **)(arg0 + 0x2c44) = puVar1;
  return;
}

