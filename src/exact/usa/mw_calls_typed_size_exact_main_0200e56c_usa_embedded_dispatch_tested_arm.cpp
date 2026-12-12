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
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020c97d8;
extern "C" s32 GetInputStateByte810(...);
extern "C" s32 GetInputStateByte811(...);
extern "C" s32 IsButtonJustPressed(...);
extern "C" s32 IsButtonJustReleased(...);
extern "C" s32 IsPointPairDifferent(...);
extern "C" s32 UpdateButton(...);
extern "C" u16 * GetTouchHistoryEntry(...);
extern "C" u16 * GetTouchPosition(...);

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

