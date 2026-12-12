/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSceneResources_021e18f4 ov012_021e18f4_usa_embedded_dispatch
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTileBuffer target_02008dec
#define FreeHeapLocked target_0200274c
#define gMessageBank target_021a2760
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
struct Data_func_ov012_021e18f4_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov012_021e18f4_arg0_field19c {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov012_021e18f4_arg0_fieldedc {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov012_021e18f4_arg0_field1e854 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov012_021e18f4_arg0 {
    u8 padding_0[56];
    struct Data_func_ov012_021e18f4_arg0_field38 * field_38;
    u8 padding_3c[212];
    u32 field_110;
    u32 field_114;
    u8 padding_118[132];
    struct Data_func_ov012_021e18f4_arg0_field19c * field_19c;
    u8 padding_1a0[3388];
    struct Data_func_ov012_021e18f4_arg0_fieldedc * field_edc;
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
    u8 padding_24d0[172];
    u32 field_257c;
    u32 field_2580;
    u32 field_2584;
    u32 field_2588;
    u8 padding_258c[24];
    u32 field_25a4;
    u32 field_25a8;
    u32 field_25ac;
    u32 field_25b0;
    u8 padding_25b4[24];
    u32 field_25cc;
    u32 field_25d0;
    u32 field_25d4;
    u32 field_25d8;
    u8 padding_25dc[24];
    u32 field_25f4;
    u32 field_25f8;
    u32 field_25fc;
    u32 field_2600;
    u8 padding_2604[24];
    u32 field_261c;
    u32 field_2620;
    u32 field_2624;
    u32 field_2628;
    u8 padding_262c[24];
    u32 field_2644;
    u32 field_2648;
    u32 field_264c;
    u32 field_2650;
    u8 padding_2654[24];
    u32 field_266c;
    u32 field_2670;
    u32 field_2674;
    u32 field_2678;
    u8 padding_267c[184];
    u32 field_2734;
    u16 field_2738;
    u16 field_273a;
    u16 field_273c;
    u8 padding_273e[150];
    u32 field_27d4;
    u16 field_27d8;
    u16 field_27da;
    u16 field_27dc;
    u8 padding_27de[10];
    u32 field_27e8;
    u16 field_27ec;
    u16 field_27ee;
    u16 field_27f0;
    u8 padding_27f2[10];
    u32 field_27fc;
    u16 field_2800;
    u16 field_2802;
    u16 field_2804;
    u8 padding_2806[10];
    u32 field_2810;
    u16 field_2814;
    u16 field_2816;
    u16 field_2818;
    u8 padding_281a[10];
    u32 field_2824;
    u16 field_2828;
    u16 field_282a;
    u16 field_282c;
    u8 padding_282e[114726];
    struct Data_func_ov012_021e18f4_arg0_field1e854 * field_1e854;
    u8 padding_1e858[212];
    u32 field_1e92c;
    u32 field_1e930;
    u8 padding_1e934[46444];
    u32 field_29ea0;
};

extern s32 gMessageBank;
extern "C" void ReleaseImageBuffer(struct Data_ReleaseImageBuffer_arg0 *);
extern "C" void FreeHeapLocked(void);
extern "C" void ReleaseTileBuffer(struct Data_ReleaseTileBuffer_arg0 *);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void ReleaseWidgetBuffers(struct Data_ReleaseWidgetBuffers_arg0 *);

struct CallTable9 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); };
extern "C" void ReleaseSceneResources_021e18f4(struct Data_func_ov012_021e18f4_arg0 *arg0) {
    s32 var_r7;
    s32 var_r7_2;

    DestroySceneWidgetResources();
    var_r7 = 0;
    do {
        ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) ((var_r7 * 0x28) + (s32) (&arg0->padding_3c[0x9C] + 0x2400)));
        var_r7 += 1;
    } while (var_r7 < 4);
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_118[0x60] + 0x2400));
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_1a0[0x400] + 0x2000));
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_1a0[0x28] + 0x2400));
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_1a0[0x450] + 0x2000));
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_1a0[0x78] + 0x2400));
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) &arg0->padding_262c[0x14]);
    ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) (&arg0->padding_1a0[0xC8] + 0x2400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_1a0[0x590] + 0x2000));
    var_r7_2 = 0;
    do {
        ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) ((var_r7_2 * 0x14) + (s32) &arg0->padding_273e[0x42]));
        var_r7_2 += 1;
    } while (var_r7_2 < 4);
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_1a0[0x630] + 0x2000));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_1a0[0x244] + 0x2400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_1a0[0x258] + 0x2400));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_0[0xC] + 0x2800));
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_1a0[0x680] + 0x2000));
    ((CallTable9 *)((u8 *)arg0 + 0x38))->method9();
    if (arg0->field_24c8 != 0) {
        FreeHeapLocked();
        arg0->field_24c8 = 0;
    }
    if (arg0->field_24cc != 0) {
        FreeHeapLocked();
        arg0->field_24cc = 0;
    }
    if (arg0->field_29ea0 != 0) {
        FreeHeapLocked();
        arg0->field_29ea0 = 0;
    }
    ReleaseWidgetBuffers((struct Data_ReleaseWidgetBuffers_arg0 *) (&arg0->padding_3c[0x18] + 0x1E800));
    FreeResourceSlot(&gMessageBank, 0xA);
    FreeResourceSlot(&gMessageBank, 0xB);
}