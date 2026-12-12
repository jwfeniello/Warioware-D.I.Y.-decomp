/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChannelRetryTimer main_02018864_usa_m2cvirtual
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
extern "C" void ClampChannelLength(...);

extern "C" void UpdateChannelRetryTimer(void *arg0) {
    u32 temp_r0;

    if ((M2C_FIELD(arg0, u8 *, 0x20) == 0) && ((((MethodTable4 *)(arg0))->invoke() == 0) || ((u32) M2C_FIELD(arg0, u32 *, 0x14) >= (u32) M2C_FIELD(arg0, u32 *, 0x1C))) && ((u32) M2C_FIELD(arg0, u32 *, 0x14) >= 1U)) {
        temp_r0 = M2C_FIELD(arg0, u32 *, 0x40) + 1;
        M2C_FIELD(arg0, u32 *, 0x40) = temp_r0;
        if (temp_r0 < 0x1EU) {
            return;
        }
        ClampChannelLength(arg0, M2C_FIELD(arg0, u32 *, 0x14) - 1);
        return;
    }
    M2C_FIELD(arg0, u32 *, 0x40) = 0U;
}

