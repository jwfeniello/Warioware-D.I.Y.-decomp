/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSceneResources_ov016 ov016_021e0340_usa_embedded_dispatch
#define FreeHeapLocked target_0200274c
#define gMessageBank target_021a2760
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTileBuffer target_02008dec
#define FreeResourceSlot target_0200c390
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
struct Data_func_ov016_021e0340_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov016_021e0340_arg0_field19c {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov016_021e0340_arg0_fieldedc {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov016_021e0340_arg0_field94d8 {
    u8 padding_0[80];
    u32 field_50;
};
struct Data_func_ov016_021e0340_arg0_fieldc6f4 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov016_021e0340_arg0 {
    u8 padding_0[56];
    struct Data_func_ov016_021e0340_arg0_field38 * field_38;
    u8 padding_3c[212];
    u32 field_110;
    u32 field_114;
    u8 padding_118[132];
    struct Data_func_ov016_021e0340_arg0_field19c * field_19c;
    u8 padding_1a0[3388];
    struct Data_func_ov016_021e0340_arg0_fieldedc * field_edc;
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
    u32 field_24f0;
    u32 field_24f4;
    u32 field_24f8;
    u8 padding_24fc[24];
    u32 field_2514;
    u32 field_2518;
    u32 field_251c;
    u32 field_2520;
    u8 padding_2524[244];
    u32 field_2618;
    u16 field_261c;
    u16 field_261e;
    u16 field_2620;
    u8 padding_2622[28342];
    struct Data_func_ov016_021e0340_arg0_field94d8 * field_94d8;
    u8 padding_94dc[12824];
    struct Data_func_ov016_021e0340_arg0_fieldc6f4 * field_c6f4;
    u8 padding_c6f8[212];
    u32 field_c7cc;
    u32 field_c7d0;
};

extern u32 gMessageBank;
extern "C" void ReleaseImageBuffer(struct Data_ReleaseImageBuffer_arg0 *);
extern "C" void FreeHeapLocked(void);
extern "C" void ReleaseTileBuffer(struct Data_ReleaseTileBuffer_arg0 *);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void ReleaseWidgetBuffers(struct Data_ReleaseWidgetBuffers_arg0 *);

struct CallTable20 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); virtual int method10(); virtual int method11(); virtual int method12(); virtual int method13(); virtual int method14(); virtual int method15(); virtual int method16(); virtual int method17(); virtual int method18(); virtual int method19(); virtual int method20(); };
struct CallTable9 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); };
extern "C" void ReleaseSceneResources_ov016(struct Data_func_ov016_021e0340_arg0 *arg0) {
    s32 var_r7;

    DestroySceneWidgetResources();
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_3c[0xAC] + 0x2400));
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_1a0[0x370] + 0x2000));
    var_r7 = 0;
    do {
        ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) ((var_r7 * 0x14) + (s32) (&arg0->padding_118[0x20] + 0x2400)));
        var_r7 += 1;
    } while (var_r7 < 0xB);
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_1a0[0x74] + 0x2400));
    ((CallTable20 *)((u8 *)arg0 + 0x94d8))->method20();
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
    ReleaseWidgetBuffers((struct Data_ReleaseWidgetBuffers_arg0 *) (&arg0->padding_1a0[0x154] + 0xC400));
    FreeResourceSlot((s32 *) &gMessageBank, 9);
    FreeResourceSlot((s32 *) &gMessageBank, 0x1C);
}