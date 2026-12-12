/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureMenuWidget main_02040a8c_usa_m2cvirtual
#define SetEntryPointFromTableA target_020423c8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_SetEntryPointFromTableA_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[432];
    u32 field_1c8;
};
struct MethodTable19 {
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
    virtual M2C_UNK invoke(...);
};
extern "C" void SetEntryPointFromTableA(struct Data_SetEntryPointFromTableA_arg0 *);

extern "C" void ConfigureMenuWidget(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if ((arg3 >= 0) && (arg3 < 3)) {
        M2C_FIELD(arg0, s32 *, 0x1C8) = arg3;
    }
    ((MethodTable19 *)(arg0))->invoke();
    M2C_FIELD(arg0, s32 *, 0xD8) = arg1;
    M2C_FIELD(arg0, s32 *, 0x1B0) = arg2;
    SetEntryPointFromTableA((struct Data_SetEntryPointFromTableA_arg0 *) arg0);
}

