/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseConnectionSlot main_0201f2f0_usa_m2c_records_members_sweep_sp2p4_natural
#define OS_GetMacAddress target_02094c8c
#define MemCopyWrapper target_0201856c
#define CopyConnectionSlotData target_0201f248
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

struct Data_CloseConnectionSlot_arg0 {
    u8 padding_0[6089];
    u8 field_17c9;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 OS_GetMacAddress(u8 *);
void MemCopyWrapper(s32);
void CopyConnectionSlotData(void *, s8, u32, u8 *, void *);

void CloseConnectionSlot(struct Data_CloseConnectionSlot_arg0 *arg0, s8 arg1) {
    void *outgoing_0;

    if (arg1 != 0) {
        if (arg0->field_17c9 == 0xFF) {
            MemCopyWrapper(0x1CAA);
        }
        OS_GetMacAddress((u8 *) ((arg0->field_17c9 * 0x23) + (s32) (&arg0->padding_0[0x3E4] + 0x1400)));
    }
    outgoing_0 = 0;
    CopyConnectionSlotData(arg0, arg1, (u32) arg0->field_17c9, NULL, outgoing_0);
}

