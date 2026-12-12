/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetChannelRequest main_020186dc_usa_m2cvirtual
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_ResetChannelRequest_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct MethodTable2 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual M2C_UNK invoke(...);
};
extern "C" void MemCopyWrapper(s32);

extern "C" void ResetChannelRequest(struct Data_ResetChannelRequest_arg0 *arg0) {
    s32 var_r1;
    u32 temp_r0;

    temp_r0 = arg0->field_4;
    var_r1 = 1;
    if ((temp_r0 != 1) && (temp_r0 != 2)) {
        var_r1 = 0;
    }
    if (var_r1 != 0) {
        MemCopyWrapper(0x1ED);
    }
    ((MethodTable2 *)(arg0))->invoke();
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0x20) = 0;
    M2C_FIELD(arg0, s8 *, 0x21) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    arg0->field_4 = 0;
}

