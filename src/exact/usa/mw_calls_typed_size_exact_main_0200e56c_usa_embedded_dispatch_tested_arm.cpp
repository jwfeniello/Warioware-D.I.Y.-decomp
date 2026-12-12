/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetTouchButtonState main_0200e56c_usa_embedded_dispatch
#define IsPointPairDifferent target_0200e7ac
#define UpdateButton target_0200ea68
#define GetTouchHistoryEntry target_02005950
#define GetTouchPosition target_020059b4
#define GetInputStateByte810 target_020059d8
#define GetInputStateByte811 target_020059e0
#define IsButtonJustPressed target_020059e8
#define IsButtonJustReleased target_02005a2c
#define PlaySoundEffect target_02005ba4
#define SeekKeyframeToEnd target_0200d3d8
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define GetTouchOffsetX target_0200e268
#define GetTouchOffsetY target_0200e290
#define UpdateWidgetScrollYMotion target_0200f3f0
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define SetWidgetPosition target_0200e560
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern "C" M2C_UNK PlaySoundEffect(...);
extern "C" M2C_UNK SeekKeyframeToEnd(...);
extern "C" M2C_UNK StartWidgetMotionDefault(...);
extern "C" M2C_UNK StartWidgetMotion(...);
extern "C" M2C_UNK UpdateAnimationTimer(...);
extern M2C_UNK target_020c97d8;
extern "C" s32 GetTouchOffsetX(...);
extern "C" s32 GetTouchOffsetY(...);
extern "C" s32 UpdateWidgetScrollYMotion(...);
extern "C" s16 GetAbsoluteX(...);
extern "C" s16 GetAbsoluteY(...);
extern "C" s32 GetInputStateByte810(...);
extern "C" s32 GetInputStateByte811(...);
extern "C" s32 IsButtonJustPressed(...);
extern "C" s32 IsButtonJustReleased(...);
extern "C" s32 IsPointPairDifferent(...);
extern "C" s32 UpdateButton(...);
extern "C" u16 * GetTouchHistoryEntry(...);
extern "C" u16 * GetTouchPosition(...);
extern "C" void SetWidgetPosition(...);


struct MethodTable12 {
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
    virtual M2C_UNK invoke(...);
};
struct MethodTable11 {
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
    virtual M2C_UNK invoke(...);
};

extern "C" s32 UpdateWidgetTouchButtonState(void *arg0, s32 arg1, s32 arg2) {
    u8 *s = (u8 *)arg0;
    if (M2C_FIELD(s, s32 *, 0x58) == 0)
        return 0;
    s32 result = arg1;

    if ((u32)(M2C_FIELD(s, u8 *, 0x21) << 28) >> 31 == 0) {
        result = 0;
        M2C_FIELD(s, s8 *, 0x1E) = 0;
        u32 count = M2C_FIELD(&target_020c97d8, s32 *, 4) + 1;
        if (count > 120)
            count = 120;
        for (u32 i = 0; i < count - 1; ++i)
            result = (result | IsPointPairDifferent(&target_020c97d8, i)) != 0;
        s32 enable = 0;
        s32 active = 0;
        s32 present = M2C_FIELD(GetTouchPosition(&target_020c97d8), u16 *, 4) != 0;
        if (present && ((MethodTable11 *)arg0)->invoke() != 0)
            active = 1;
        if (active && arg2 == 0)
            enable = 1;
        present = M2C_FIELD(GetTouchPosition(&target_020c97d8), u16 *, 4) != 0;
        s32 a = GetInputStateByte810(&target_020c97d8);
        result = (arg1 | UpdateButton(arg0, present, enable, a, GetInputStateByte811(&target_020c97d8), result, arg1)) != 0;
    } else {
        u32 count = M2C_FIELD(&target_020c97d8, s32 *, 4) + 1;
        if (count > 120)
            count = 120;
        s32 enable;
        s32 i = count - 2;
        s32 last = arg2 == 0;
        for (; i >= 0; --i) {
            enable = 0;
            M2C_FIELD(s, s8 *, 0x1E) = i;
            s32 active = 0;
            s32 present = M2C_FIELD(GetTouchHistoryEntry(&target_020c97d8, i), u16 *, 4) != 0;
            if (present && ((MethodTable12 *)arg0)->invoke(i) != 0)
                active = 1;
            if (active && last)
                enable = 1;
            present = M2C_FIELD(GetTouchHistoryEntry(&target_020c97d8, i), u16 *, 4) != 0;
            s32 a = IsButtonJustPressed(&target_020c97d8, i);
            s32 b = IsButtonJustReleased(&target_020c97d8, i);
            result = (result | UpdateButton(arg0, present, enable, a, b, IsPointPairDifferent(&target_020c97d8, (u32)i), arg1)) != 0;
        }
    }
    return result;
}







