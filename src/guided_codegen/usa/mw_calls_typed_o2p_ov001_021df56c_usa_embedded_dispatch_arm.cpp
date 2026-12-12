/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeSceneBuffers ov001_021df56c_usa_embedded_dispatch
#define ReleaseTileBuffer target_02008dec
#define gMessageBank target_021a2760
#define FreeHeapLocked target_0200274c
#define FreeResourceSlot target_0200c390
#define ReleaseImageBuffer target_01ff8364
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
struct Data_func_ov001_021df56c_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov001_021df56c_arg0 {
    u8 padding_0[56];
    struct Data_func_ov001_021df56c_arg0_field38 * field_38;
    u8 padding_3c[9356];
    u32 field_24c8;
    u32 field_24cc;
    u8 padding_24d0[312];
    u32 field_2608;
    u16 field_260c;
    u16 field_260e;
    u16 field_2610;
    u8 padding_2612[10];
    u32 field_261c;
    u16 field_2620;
    u16 field_2622;
    u16 field_2624;
};

extern u32 gMessageBank;
extern "C" void ReleaseImageBuffer(struct Data_ReleaseImageBuffer_arg0 *);
extern "C" void FreeHeapLocked(void);
extern "C" void ReleaseTileBuffer(struct Data_ReleaseTileBuffer_arg0 *);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);

struct CallTable9 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); };
extern "C" void FreeSceneBuffers(struct Data_func_ov001_021df56c_arg0 *arg0) {
    s32 var_r4;

    ((CallTable9 *)((u8 *)arg0 + 0x38))->method9();
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_3c[0x1C8] + 0x2400));
    var_r4 = 0;
    do {
        ReleaseImageBuffer((struct Data_ReleaseImageBuffer_arg0 *) ((var_r4 * 0x28) + (s32) (&arg0->padding_3c[0x9C] + 0x2400)));
        ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) ((var_r4 * 0x14) + (s32) (&arg0->padding_3c[0x564] + 0x2000)));
        var_r4 += 1;
    } while (var_r4 < 5);
    ReleaseTileBuffer((struct Data_ReleaseTileBuffer_arg0 *) (&arg0->padding_3c[0x1DC] + 0x2400));
    if (arg0->field_24c8 != 0) {
        FreeHeapLocked();
        arg0->field_24c8 = 0;
    }
    if (arg0->field_24cc != 0) {
        FreeHeapLocked();
        arg0->field_24cc = 0;
    }
    FreeResourceSlot((s32 *) &gMessageBank, 1);
    FreeResourceSlot((s32 *) &gMessageBank, 2);
}