/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitStagePlateResources ov002_021de4fc_usa_cppvirtual
#define InitCanvasSurface target_01ff82f0
#define LoadCanvasCharFileWithFormat target_01ff8540
#define AllocDynamicBuffer target_02007994
#define LoadSceneResourceDefault target_02007a58
#define LoadScreenTilemap target_02009380
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* The case's virtual functions; only slot 20 is called here (meaning
 * unknown, probably a set-up step of the case). */
struct ShopCaseVirtuals {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual void method_9();
    virtual void method_10();
    virtual void method_11();
    virtual void method_12();
    virtual void method_13();
    virtual void method_14();
    virtual void method_15();
    virtual void method_16();
    virtual void method_17();
    virtual void method_18();
    virtual void method_19();
    virtual int method_20(...);
};
extern "C" s32 LoadCanvasCharFileWithFormat(...);
extern "C" u8 target_021f23cc[]; /* "ShopPlateG.NSCR" */
extern "C" u8 target_021f23dc[]; /* "ShopBPlateG.NCLR" */
extern "C" u8 target_021f23f0[]; /* "ShopBStage.NCGR.P" */
extern "C" void InitCanvasSurface(...);
extern "C" void AllocDynamicBuffer(...);
extern "C" void LoadSceneResourceDefault(...);
extern "C" void LoadScreenTilemap(...);

/* The stage plate's resource set-up (probably a virtual function of
 * CShop::CStagePlate): calls virtual slot 20, makes the plate its own
 * receiver, creates its two text canvases (21 x 3 and 12 x 8 tiles) and
 * loads its tilemap, palette and stage pictures. */
extern "C" void InitStagePlateResources(ShopStagePlate *plate)

{
  ((ShopCaseVirtuals *)(plate))->method_20();
  plate->base.receiver = plate;
  InitCanvasSurface(&plate->base.nameImage,0x15,3);
  InitCanvasSurface(&plate->base.textImage,0xc,8);
  LoadScreenTilemap(&plate->base.tilemap,((u32)target_021f23cc),0,0);
  AllocDynamicBuffer(&plate->palette,0x1e0);
  LoadSceneResourceDefault((int)(&plate->palette),((u32)target_021f23dc),0);
  LoadCanvasCharFileWithFormat(&plate->stageImages,((u32)target_021f23f0),0,1);
  return;
}
