/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MD5Final main_02087684_usa_m2c
#define NNSi_FndFinalizeHeap main_02087974_usa_m2c
#define TailCall_02087974 main_020880d0_usa_m2c
#define NNS_FndDestroyExpHeap main_02087ebc_usa_m2c
#define MD5Init main_0208766c_usa_m2c
#define MD5Update main_02087678_usa_m2c
#define DGT_Hash1Reset target_0209986c
#define DGT_Hash1GetDigest_R target_02099974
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


 target_020877dc();
 target_02087974();
 DGT_Hash1Reset();
 target_020998ac();
 DGT_Hash1GetDigest_R();
extern s32 target_02087558();
extern s32 target_020878d0();

s32 main_020875d8_usa_m2c(void) {
    s32 var_r1;
    u32 temp_r0;

    temp_r0 = (u32) target_02087558();
    var_r1 = 0;
    if (temp_r0 >= 0x1CU) {
        var_r1 = 3;
    } else if (temp_r0 >= 0x16U) {
        var_r1 = 2;
    } else if (temp_r0 >= 0x10U) {
        var_r1 = 1;
    }
    return var_r1;
}

void MD5Final(void) {
    DGT_Hash1GetDigest_R();
}

void NNSi_FndFinalizeHeap(s32 arg0) {
    target_020877dc(target_020878d0(), arg0);
}

void TailCall_02087974(void) {
    target_02087974();
}

void NNS_FndDestroyExpHeap(void) {
    target_02087974();
}

void MD5Init(void) {
    DGT_Hash1Reset();
}

void MD5Update(void) {
    target_020998ac();
}

