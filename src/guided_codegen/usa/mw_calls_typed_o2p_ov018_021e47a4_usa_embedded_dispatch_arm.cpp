/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSoundEditorResources_021e47a4 ov018_021e47a4_usa_embedded_dispatch
#define FreeHeapLocked target_0200274c
#define ReleaseTileBuffer target_02008dec
#define gMessageBank target_021a2760
#define FreeResourceSlot target_0200c390
#define SetDefaultParams target_02004f4c
#define OpenFileOrPanic target_02018384
#define DestroySceneWidgetResources target_02035ad4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_func_02004f40_arg0 {
    u8 padding_0[112];
    u32 field_70;
    u32 field_74;
};
struct Data_SetDefaultParams_arg0 {
    u8 padding_0[112];
    u32 field_70;
    u32 field_74;
};
struct Data_ReleaseTileBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
    u16 field_a;
    u16 field_c;
};
struct Data_OpenFileOrPanic_arg0 {
    u8 padding_0[44];
    u8 field_2c;
    u8 padding_2d[4103];
    u8 field_1034;
};
struct Data_func_ov018_021e47a4_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov018_021e47a4_arg0_field19c {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov018_021e47a4_arg0_fieldedc {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov018_021e47a4_arg0 {
    u8 padding_0[56];
    struct Data_func_ov018_021e47a4_arg0_field38 * field_38;
    u8 padding_3c[212];
    u32 field_110;
    u32 field_114;
    u8 padding_118[132];
    struct Data_func_ov018_021e47a4_arg0_field19c * field_19c;
    u8 padding_1a0[3388];
    struct Data_func_ov018_021e47a4_arg0_fieldedc * field_edc;
    u8 padding_ee0[412];
    u32 field_107c;
    u32 field_1080;
    u8 padding_1084[4796];
    u32 field_2340;
    u32 field_2344;
    u32 field_2348;
    u32 field_234c;
    u8 padding_2350[24];
    u32 field_2368;
    u32 field_236c;
    u32 field_2370;
    u32 field_2374;
    u8 padding_2378[24];
    u32 field_2390;
    u16 field_2394;
    u16 field_2396;
    u16 field_2398;
    u8 padding_239a[302];
    u32 field_24c8;
    u32 field_24cc;
    u8 padding_24d0[8];
    u32 field_24d8;
    u32 field_24dc;
    u8 padding_24e0[12];
    u32 field_24ec;
    u16 field_24f0;
    u16 field_24f2;
    u16 field_24f4;
    u8 padding_24f6[10];
    u32 field_2500;
    u16 field_2504;
    u16 field_2506;
    u16 field_2508;
    u8 padding_250a[10];
    u32 field_2514;
    u16 field_2518;
    u16 field_251a;
    u16 field_251c;
    u8 padding_251e[174734];
    u8 field_2cfac;
};
extern M2C_UNK target_021a2b3c;
extern s32 gMessageBank;
extern struct Data_func_02004f40_arg0 target_020c975c;
extern "C" void FreeHeapLocked(void);
extern "C" void SetDefaultParams(struct Data_SetDefaultParams_arg0 *);
extern "C" void ReleaseTileBuffer(struct Data_ReleaseTileBuffer_arg0 *);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);
extern "C" void OpenFileOrPanic(struct Data_OpenFileOrPanic_arg0 *);
extern "C" void DestroySceneWidgetResources(void);

struct CallTable9 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); };
extern "C" void ReleaseSoundEditorResources_021e47a4(struct Data_func_ov018_021e47a4_arg0 *arg0) {
    DestroySceneWidgetResources();
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_3c[0xAC] + 0x2400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_3c[0xC0] + 0x2400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_1a0[0x370] + 0x2000));
    ((CallTable9 *)((u8 *)arg0 + 0x38))->method9();
    if (arg0->field_24c8 != 0) {
        FreeHeapLocked();
        arg0->field_24c8 = 0;
    }
    if (arg0->field_24cc != 0) {
        FreeHeapLocked();
        arg0->field_24cc = 0;
    }
    if (arg0->field_24d8 != 0) {
        FreeHeapLocked();
        arg0->field_24d8 = 0;
    }
    if (arg0->field_24dc != 0) {
        FreeHeapLocked();
        arg0->field_24dc = 0;
    }
    SetDefaultParams((struct Data_SetDefaultParams_arg0 *) &target_020c975c);
    OpenFileOrPanic((struct Data_OpenFileOrPanic_arg0 *) (&arg0->padding_1a0[0x1D8] + 0x2BC00));
    FreeResourceSlot(&gMessageBank, 0x12);
    FreeResourceSlot(&gMessageBank, 0x13);
    M2C_FIELD(&target_021a2b3c, u8 *, 5) = (u8) (M2C_FIELD(&target_021a2b3c, u8 *, 5) & ~0x20);
}