/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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


 target_02002878();
 target_0201856c(int);
 target_0201988c();
 target_0201d68c();
 target_0201d6b0();
 target_0201d6b4();
 target_0201db08();
 target_02094b80();
extern M2C_UNK target_020b76cc;
extern M2C_UNK target_020b76d4;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c090c;
extern s32 **target_021a2b34;
extern s32 target_02018be8();
extern s32 target_0201c684();
extern s32 target_0201d3ec();
extern s32 target_0201d454();
extern s32 target_0201eb90();
extern s32 target_0201f358();
extern s32 target_02094b6c();
extern s32 target_020c09d8;
extern u32 target_020c0918;
extern u32 target_020c0920;

void main_0201ce00_usa_call_args(void *arg0, void *arg1, s32 arg2) {
    if (arg2 != M2C_FIELD(arg1, s32 *, 0x18)) {
        return;
    }
    if ((M2C_FIELD(arg1, s32 *, 0xC) != 0) && (target_02018be8(arg1) == 0)) {
        if (M2C_FIELD(arg1, s32 *, 0xC) == 0) {
            return;
        }
        if (target_02018be8(arg1) == 0) {
            M2C_FIELD(arg1, s8 *, 0x20) = 1;
        }
        return;
    }
    if (M2C_FIELD(arg1, s32 *, 0xC) == 0) {
        return;
    }
    if (M2C_FIELD(arg1, s32 *, 0x14) != M2C_FIELD(arg1, s32 *, 0x1C)) {
        target_0201856c(0x10e1U);
    }
    M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) + 1);
    M2C_FIELD(arg1, s32 *, 0x14) = 0;
}
