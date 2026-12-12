/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetRecordSubEntry main_0202e614_usa_indexed_structs
#define _s32_div_f target_020b3f68
#define CountActiveRuleEntries target_0202de40
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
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


M2C_UNK _s32_div_f();
extern s32 CountActiveRuleEntries();
u32 ReadRuleBits();
u32 ClampUnsigned_0202dcec();

s32 GetRecordSubEntry(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_ip;

    if ((arg1 < 0) || (arg1 >= 4)) {
        return -1;
    }
    if ((arg2 < 0) || (arg2 >= 4)) {
        return -1;
    }
    temp_ip = (arg1 * 0x1C) + arg0;
    if (arg2 >= (s32) M2C_FIELD(temp_ip, u8 *, 0x16)) {
        return -1;
    }
    return M2C_FIELD((temp_ip + arg2), u8 *, 0x17);
}
