/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTextEditorSceneFrame ov008_021deca4_usa_embedded_dispatch
#define UpdatePaletteScrollAnimation target_020378f8
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define IncrementCounter target_02039d4c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_021a2c34;
extern "C" void UpdatePaletteScrollAnimation(void *, s32, s32);
extern "C" void UpdateSceneLayerScroll(void);
extern "C" void UpdateScrollWithSpeedButton(void *);
extern "C" void IncrementCounter(void *, s32);

struct MethodTable3 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual M2C_UNK invoke(...);
};
extern "C" void UpdateTextEditorSceneFrame(void *arg0) {
    UpdateSceneLayerScroll();
    ((MethodTable3 *)(((u8 *)(arg0) + 0x38)))->invoke(M2C_FIELD((((u8 *)arg0) + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
    UpdateScrollWithSpeedButton(arg0);
    UpdatePaletteScrollAnimation(arg0, 0x20, M2C_FIELD((((u8 *)arg0) + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x24ABC) << 0x1C) >> 0x1F) == 0) {
        return;
    }
    IncrementCounter(arg0, target_021a2c34);
}