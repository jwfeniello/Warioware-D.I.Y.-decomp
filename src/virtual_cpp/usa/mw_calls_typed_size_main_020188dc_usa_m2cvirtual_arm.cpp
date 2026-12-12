/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSendSlotComplete main_020188dc_usa_m2cvirtual
#define ClampChannelLength target_02018934
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct MethodTable4 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual M2C_UNK invoke(...);
};
extern "C" void ClampChannelLength(void *, u32);

extern "C" s32 IsSendSlotComplete(void *arg0, s32 arg1, u8 arg2) {
    if (M2C_FIELD(arg0, u8 *, 0x20) != 0) {
        return 1;
    }
    if (arg2 != 0) {
        ClampChannelLength(arg0, (u32) arg1);
        return 0;
    }
    if ((((MethodTable4 *)(arg0))->invoke() == 0) && (arg1 == (M2C_FIELD(arg0, s32 *, 0x14) - 1))) {
        return 1;
    }
    return 0;
}

