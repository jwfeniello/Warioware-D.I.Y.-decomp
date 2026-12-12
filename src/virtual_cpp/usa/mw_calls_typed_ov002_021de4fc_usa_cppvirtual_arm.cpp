/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasSceneResources ov002_021de4fc_usa_cppvirtual
#define InitCanvasSurface target_01ff82f0
#define LoadCanvasCharFileWithFormat target_01ff8540
#define AllocDynamicBuffer target_02007994
#define LoadSceneResourceDefault target_02007a58
#define LoadScreenTilemap target_02009380
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned char undefined;
struct DispatchSlot20 {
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
extern "C" u8 target_021f23cc[];
extern "C" u8 target_021f23dc[];
extern "C" u8 target_021f23f0[];
extern "C" void InitCanvasSurface(...);
extern "C" void AllocDynamicBuffer(...);
extern "C" void LoadSceneResourceDefault(...);
extern "C" void LoadScreenTilemap(...);

extern "C" void InitCanvasSceneResources(undefined *arg0)

{
  ((DispatchSlot20 *)(arg0))->method_20();
  *(undefined **)(arg0 + 0x58) = arg0;
  InitCanvasSurface(arg0 + 0xe8,0x15,3);
  InitCanvasSurface(arg0 + 0x110,0xc,8);
  LoadScreenTilemap(arg0 + 0x188,((u32)target_021f23cc),0,0);
  AllocDynamicBuffer(arg0 + 0x2e4,0x1e0);
  LoadSceneResourceDefault((int)(arg0 + 0x2e4),((u32)target_021f23dc),0);
  LoadCanvasCharFileWithFormat(arg0 + 700,((u32)target_021f23f0),0,1);
  return;
}

