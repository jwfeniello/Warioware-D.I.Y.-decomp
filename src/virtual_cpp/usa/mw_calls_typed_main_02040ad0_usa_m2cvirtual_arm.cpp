/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadKeyboardScreenResources main_02040ad0_usa_m2cvirtual
#define InitCanvasSurface target_01ff82f0
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define LoadMenuScreenResource target_02040c04
#define LoadKeyboardTilemap target_02040c48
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

struct MethodTable20 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual void reserved_4();
    virtual void reserved_5();
    virtual void reserved_6();
    virtual void reserved_7();
    virtual void reserved_8();
    virtual void reserved_9();
    virtual void reserved_10();
    virtual void reserved_11();
    virtual void reserved_12();
    virtual void reserved_13();
    virtual void reserved_14();
    virtual void reserved_15();
    virtual void reserved_16();
    virtual void reserved_17();
    virtual void reserved_18();
    virtual void reserved_19();
    virtual M2C_UNK invoke(...);
};
extern "C" M2C_UNK InitCanvasSurface(...);
extern "C" M2C_UNK LoadCanvasCharFileWithFormat(...);
extern "C" M2C_UNK LoadTwoResources(...);
extern "C" M2C_UNK LoadScreenTilemap(...);
extern "C" M2C_UNK target_020b803c;
extern "C" M2C_UNK target_020c20f0;
extern "C" void LoadMenuScreenResource(...);
extern "C" void LoadKeyboardTilemap(...);

extern "C" void LoadKeyboardScreenResources(void *arg0) {
    ((MethodTable20 *)(arg0))->invoke();
    M2C_FIELD(arg0, void **, 0x58) = arg0;
    LoadTwoResources(&target_020c20f0);
    InitCanvasSurface(((u8 *)arg0) + 0xE8, 0x10, 3);
    InitCanvasSurface(((u8 *)arg0) + 0x110, 0xC, 8);
    InitCanvasSurface(((u8 *)arg0) + 0x138, 0x12, 0xA);
    LoadCanvasCharFileWithFormat(((u8 *)arg0) + 0x160, M2C_FIELD(&target_020b803c, s32 *, 0xC), 0, 0);
    LoadMenuScreenResource(arg0);
    LoadKeyboardTilemap(arg0);
    LoadScreenTilemap(((u8 *)arg0) + 0x19C, M2C_FIELD(&target_020b803c, s32 *, 0), 0, 0);
    M2C_FIELD(arg0, s8 *, 0x1C4) = 1;
}

