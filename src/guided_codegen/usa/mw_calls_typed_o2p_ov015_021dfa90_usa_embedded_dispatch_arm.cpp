/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleasePreviewSceneResources ov015_021dfa90_usa_embedded_dispatch
#define ReleaseTileBuffer target_02008dec
#define gMessageBank target_021a2760
#define FreeHeapLocked target_0200274c
#define FreeResourceSlot target_0200c390
#define ReleaseImageBuffer target_01ff8364
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseWidgetBuffers target_0203b2e8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

struct Data_ReleaseImageBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
};
struct Data_ReleaseTileBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
    u16 field_a;
    u16 field_c;
};
struct Data_ReleaseWidgetBuffers_arg0_field0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_ReleaseWidgetBuffers_arg0 {
    struct Data_ReleaseWidgetBuffers_arg0_field0 * field_0;
    u8 padding_4[212];
    u32 field_d8;
    u32 field_dc;
};
struct Data_func_ov015_021dfa90_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov015_021dfa90_arg0_field19c {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov015_021dfa90_arg0_fieldedc {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov015_021dfa90_arg0_field16454 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov015_021dfa90_arg0 {
    u8 padding_0[56];
    struct Data_func_ov015_021dfa90_arg0_field38 * field_38;
    u8 padding_3c[212];
    u32 field_110;
    u32 field_114;
    u8 padding_118[132];
    struct Data_func_ov015_021dfa90_arg0_field19c * field_19c;
    u8 padding_1a0[3388];
    struct Data_func_ov015_021dfa90_arg0_fieldedc * field_edc;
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
    u8 padding_239a[65838];
    u32 field_124c8;
    u32 field_124cc;
    u8 padding_124d0[12];
    u32 field_124dc;
    u32 field_124e0;
    u32 field_124e4;
    u32 field_124e8;
    u8 padding_124ec[76];
    u32 field_12538;
    u16 field_1253c;
    u16 field_1253e;
    u16 field_12540;
    u8 padding_12542[10];
    u32 field_1254c;
    u16 field_12550;
    u16 field_12552;
    u16 field_12554;
    u8 padding_12556[10];
    u32 field_12560;
    u16 field_12564;
    u16 field_12566;
    u16 field_12568;
    u8 padding_1256a[50];
    u32 field_1259c;
    u16 field_125a0;
    u16 field_125a2;
    u16 field_125a4;
    u8 padding_125a6[16046];
    struct Data_func_ov015_021dfa90_arg0_field16454 * field_16454;
    u8 padding_16458[212];
    u32 field_1652c;
    u32 field_16530;
};

extern u32 gMessageBank;
extern "C" void ReleaseImageBuffer(struct Data_ReleaseImageBuffer_arg0 *);
extern "C" void FreeHeapLocked(void);
extern "C" void ReleaseTileBuffer(struct Data_ReleaseTileBuffer_arg0 *);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void ReleaseWidgetBuffers(struct Data_ReleaseWidgetBuffers_arg0 *);

struct CallTable9 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); };
extern "C" void ReleasePreviewSceneResources(struct Data_func_ov015_021dfa90_arg0 *arg0) {
    s32 var_r7;

    DestroySceneWidgetResources();
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_3c[0x9C] + 0x12400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_118[0x1C] + 0x12400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_118[0x30] + 0x12400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_118[0x44] + 0x12400));
    var_r7 = 0;
    do {
        ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) ((var_r7 * 0x14) + (s32) (&arg0->padding_1a0[0x3D0] + 0x12000)));
        var_r7 += 1;
    } while (var_r7 < 2);
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_118[0x80] + 0x12400));
    ((CallTable9 *)((u8 *)arg0 + 0x38))->method9();
    if (arg0->field_124c8 != 0) {
        FreeHeapLocked();
        arg0->field_124c8 = 0;
    }
    if (arg0->field_124cc != 0) {
        FreeHeapLocked();
        arg0->field_124cc = 0;
    }
    ReleaseWidgetBuffers((struct Data_ReleaseWidgetBuffers_arg0 *) (&arg0->padding_3c[0x18] + 0x16400));
    FreeResourceSlot((s32 *) &gMessageBank, 0x34);
    FreeResourceSlot((s32 *) &gMessageBank, 0x35);
}