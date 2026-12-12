/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvokeTouchCallbackIfTouching main_0200e208_usa_m2cvirtual
#define gTouchInput target_020c97d8
#define GetTouchOffsetX target_0200e268
#define GetTouchOffsetY target_0200e290
#define GetTouchPosition target_020059b4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct MethodTable10 {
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
    virtual M2C_UNK invoke(...);
};
extern "C" M2C_UNK gTouchInput;
extern "C" s32 GetTouchOffsetX(...);
extern "C" s32 GetTouchOffsetY(...);
extern "C" void * GetTouchPosition(...);

extern "C" s32 InvokeTouchCallbackIfTouching(void **arg0) {
    s32 temp_r4;
    s32 var_r0;

    if (M2C_FIELD(GetTouchPosition(&gTouchInput), u16 *, 4) != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        return 0;
    }
    temp_r4 = GetTouchOffsetX(arg0);
    return ((MethodTable10 *)(arg0))->invoke(temp_r4, GetTouchOffsetY(arg0));
}

