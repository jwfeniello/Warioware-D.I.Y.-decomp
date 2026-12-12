/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdSelectMessage main_0204796c_usa_m2c_stackargs_sweep_sp2p4_natural_s
#define ResolveScriptVariableOperandS32 target_0204ce94
#define SelectMessageEntry target_02044bc4
#define ClearFlag4AndUpdate target_02044c94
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
extern u32 target_021cc99c;
s32 ResolveScriptVariableOperandS32(void **, s32 *, u32 *);
void SelectMessageEntry(void *, s32);
void ClearFlag4AndUpdate(void *);

u8 ScriptCmdSelectMessage(void *arg0) {
    s32 sp0;

    if (M2C_FIELD(arg0, void **, 0x11C) == NULL) {
        return 1U;
    }
    sp0 = 0;
    ResolveScriptVariableOperandS32((void **) arg0, &sp0, &target_021cc99c);
    if (sp0 != -1) {
        if (M2C_FIELD(arg0, u8 *, 0xD5) == 0) {
            M2C_FIELD(arg0, u8 *, 0xD5) = 1U;
            SelectMessageEntry(M2C_FIELD(arg0, void **, 0x11C), sp0);
        }
        if (((u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x11C), u8 *, 0x1400) << 0x1D) >> 0x1F) == 0) {
            return 0U;
        }
        goto block_8;
    }
    ClearFlag4AndUpdate(M2C_FIELD(arg0, void **, 0x11C));
block_8:
    M2C_FIELD(arg0, u8 *, 0xD5) = 0U;
    return 0U;
}

