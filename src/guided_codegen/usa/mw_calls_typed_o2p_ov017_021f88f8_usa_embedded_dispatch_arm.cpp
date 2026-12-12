/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseGraphicsEditorResources_021f88f8 ov017_021f88f8_usa_embedded_dispatch
#define gMessageBank target_021a2760
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTileBuffer target_02008dec
#define FreeResourceSlot target_0200c390
#define FreeHeapLocked target_0200274c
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
struct Data_func_ov017_021f88f8_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov017_021f88f8_arg0 {
    u8 padding_0[56];
    struct Data_func_ov017_021f88f8_arg0_field38 * field_38;
    u8 padding_3c[9356];
    u32 field_24c8;
    u32 field_24cc;
};

extern u32 gMessageBank;
extern "C" void ReleaseImageBuffer(struct Data_ReleaseImageBuffer_arg0 *);
extern "C" void FreeHeapLocked(void);
extern "C" void ReleaseTileBuffer(struct Data_ReleaseTileBuffer_arg0 *);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void ReleaseWidgetBuffers(struct Data_ReleaseWidgetBuffers_arg0 *);

struct CallTable9 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(...); };
extern "C" void ReleaseGraphicsEditorResources_021f88f8(struct Data_func_ov017_021f88f8_arg0 *arg0) {
    s32 var_r7;

    DestroySceneWidgetResources();
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_3c[0x5B4] + 0x2000));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_3c[0x1C8] + 0x2400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_3c[0x1DC] + 0x2400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_3c[0x218] + 0x2400));
    ((CallTable9 *)((u8 *)arg0 + 0x38))->method9();
    if (arg0->field_24c8 != 0) {
        FreeHeapLocked();
        arg0->field_24c8 = 0;
    }
    if (arg0->field_24cc != 0) {
        FreeHeapLocked();
        arg0->field_24cc = 0;
    }
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_3c[0x9C] + 0x2400));
    var_r7 = 0;
    do {
        ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) ((var_r7 * 0x28) + (s32) (((u8 *)arg0)+ 0x2500)));
        var_r7 += 1;
    } while (var_r7 < 4);
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_3c[0x564] + 0x2000));
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_3c[0x9C] + 0x2400));
    ReleaseWidgetBuffers((struct Data_ReleaseWidgetBuffers_arg0 *) (&arg0->padding_3c[0x39C] + 0xF800));
    FreeResourceSlot((s32 *) &gMessageBank, 0x10);
    FreeResourceSlot((s32 *) &gMessageBank, 0x11);
    FreeResourceSlot((s32 *) &gMessageBank, 0xE);
    FreeResourceSlot((s32 *) &gMessageBank, 0xF);
}