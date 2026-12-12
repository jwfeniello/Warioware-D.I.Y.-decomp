/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseMenuSceneResources ov004_021e3f28_usa_m2cvirtual
#define ReleaseTileBuffer target_02008dec
#define FreeDynamicBuffer target_020079c0
#define ReleaseImageBuffer target_01ff8364
#define FreeHeapLocked target_0200274c
#define FreeResourceSlot target_0200c390
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseWidgetBuffers target_0203b2e8
#define ReleaseSceneImageBuffer target_021de6b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

struct MethodTable9 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual void reserved_4();
    virtual void reserved_5();
    virtual void reserved_6();
    virtual void reserved_7();
    virtual void reserved_8();
    virtual M2C_UNK invoke(...);
};
extern "C" M2C_UNK ReleaseImageBuffer(...);
extern "C" M2C_UNK FreeHeapLocked(...);
extern "C" M2C_UNK FreeDynamicBuffer(...);
extern "C" M2C_UNK ReleaseTileBuffer(...);
extern "C" M2C_UNK FreeResourceSlot(...);
extern "C" M2C_UNK DestroySceneWidgetResources(...);
extern "C" M2C_UNK ReleaseWidgetBuffers(...);
extern "C" M2C_UNK ReleaseSceneImageBuffer(...);
extern "C" M2C_UNK target_021a2760;

extern "C" void ReleaseMenuSceneResources(void *arg0) {
    struct ObjectFields {
        u8 reserved_0[11328];
        s32 field_2c40;
        s32 field_2c44;
    };
    struct ObjectFields *object=(struct ObjectFields *)arg0;

    s32 var_r7;
    s32 var_r7_10;
    s32 var_r7_11;
    s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r7_4;
    s32 var_r7_5;
    s32 var_r7_6;
    s32 var_r7_7;
    s32 var_r7_8;
    s32 var_r7_9;

    DestroySceneWidgetResources();
    ReleaseSceneImageBuffer(((u8 *)arg0) + 0x3160);
    ReleaseWidgetBuffers(((u8 *)arg0) + 0x3FA8);
    ReleaseImageBuffer(((u8 *)arg0) + 0x30EC);
    ReleaseImageBuffer(((u8 *)arg0) + 0x3114);
    var_r7 = 0;
    do {
        ReleaseTileBuffer((var_r7 * 0x14) + (((u8 *)arg0) + 0x2C50));
        var_r7 += 1;
    } while (var_r7 < 5);
    var_r7_2 = 0;
    do {
        ReleaseTileBuffer((var_r7_2 * 0x14) + (((u8 *)arg0) + 0x2CB4));
        var_r7_2 += 1;
    } while (var_r7_2 < 4);
    var_r7_3 = 0;
    do {
        ReleaseTileBuffer((var_r7_3 * 0x14) + (((u8 *)arg0) + 0x2D04));
        var_r7_3 += 1;
    } while (var_r7_3 < 2);
    var_r7_4 = 0;
    do {
        ReleaseTileBuffer((var_r7_4 * 0x14) + (((u8 *)arg0) + 0x2D2C));
        var_r7_4 += 1;
    } while (var_r7_4 < 5);
    var_r7_5 = 0;
    do {
        ReleaseTileBuffer((var_r7_5 * 0x14) + (((u8 *)arg0) + 0x2D90));
        var_r7_5 += 1;
    } while (var_r7_5 < 4);
    var_r7_6 = 0;
    do {
        ReleaseTileBuffer((var_r7_6 * 0x14) + (((u8 *)arg0) + 0x2DE0));
        var_r7_6 += 1;
    } while (var_r7_6 < 2);
    var_r7_7 = 0;
    do {
        ReleaseTileBuffer((var_r7_7 * 0x14) + (((u8 *)arg0) + 0x2E08));
        var_r7_7 += 1;
    } while (var_r7_7 < 4);
    var_r7_8 = 0;
    do {
        ReleaseTileBuffer((var_r7_8 * 0x14) + (((u8 *)arg0) + 0x2E58));
        var_r7_8 += 1;
    } while (var_r7_8 < 0xB);
    var_r7_9 = 0;
    do {
        ReleaseTileBuffer((var_r7_9 * 0x14) + (((u8 *)arg0) + 0x2F34));
        var_r7_9 += 1;
    } while (var_r7_9 < 2);
    var_r7_10 = 0;
    do {
        ReleaseTileBuffer((var_r7_10 * 0x14) + (((u8 *)arg0) + 0x2F5C));
        var_r7_10 += 1;
    } while (var_r7_10 < 0xE);
    var_r7_11 = 0;
    do {
        ReleaseTileBuffer((var_r7_11 * 0x14) + (((u8 *)arg0) + 0x3074));
        var_r7_11 += 1;
    } while (var_r7_11 < 4);
    ReleaseTileBuffer(((u8 *)arg0) + 0x30C4);
    ReleaseTileBuffer(((u8 *)arg0) + 0x30D8);
    FreeDynamicBuffer(((u8 *)arg0) + 0x313C);
    FreeDynamicBuffer(((u8 *)arg0) + 0x3148);
    FreeDynamicBuffer(((u8 *)arg0) + 0x3154);
    ((MethodTable9 *)(((u8 *)(arg0) + 0x38)))->invoke();
    if (object->field_2c40 != 0) {
        FreeHeapLocked();
        object->field_2c40 = 0;
    }
    if (object->field_2c44 != 0) {
        FreeHeapLocked();
        object->field_2c44 = 0;
    }
    FreeResourceSlot(&target_021a2760, 8);
}

