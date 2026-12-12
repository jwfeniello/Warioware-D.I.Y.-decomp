/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeEntryListWithCallbacks target_0204f7b8
#define memcmp target_020a8d1c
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


 FreeEntryListWithCallbacks();
 target_02050664();
 target_020726ec();
 target_0207274c();
extern M2C_UNK target_020c5b48;
extern M2C_UNK target_020c6964;
extern s32 target_021cd454;
s32 memcmp();

s32 main_0206fba0_usa_m2c(M2C_UNK arg0) {
    if (memcmp(arg0, &target_020c5b48, 6) == 0) {
        return 1;
    }
    return 0;
}

void main_02071074_usa_m2c(void *arg0) {
    s32 temp_r3;
    u32 temp_r0;
    u32 temp_r3_2;

    temp_r0 = target_02050664();
    if (M2C_FIELD(arg0, s32 *, 0) == -1) {
        return;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0xB8);
    if ((temp_r3 > 0) && ((u32) (temp_r0 - M2C_FIELD(arg0, u32 *, 0xAC)) > 0x2710U)) {
        if (temp_r3 >= 4) {
            M2C_FIELD(arg0, s32 *, 0xB8) = 0;
            M2C_FIELD(arg0, M2C_UNK (**)(M2C_UNK, M2C_UNK *, s32), 0x9C)(5, &target_020c6964, M2C_FIELD(arg0, s32 *, 0x10C));
            return;
        }
        target_0207274c(arg0, 3);
        M2C_FIELD(arg0, s32 *, 0xB8) = (s32) (M2C_FIELD(arg0, s32 *, 0xB8) + 1);
        goto block_14;
    }
    if ((M2C_FIELD(arg0, s32 *, 0xB4) != 0) && ((u32) (temp_r0 - M2C_FIELD(arg0, u32 *, 0xAC)) > 0x2710U)) {
        target_0207274c(arg0, 1);
    } else {
        temp_r3_2 = M2C_FIELD(arg0, u32 *, 0xAC);
        if (((u32) (temp_r0 - temp_r3_2) > 0xEA60U) || (temp_r3_2 == 0) || (temp_r0 < temp_r3_2)) {
            target_0207274c(arg0, 0);
        }
    }
block_14:
    if ((u32) (target_02050664() - M2C_FIELD(arg0, s32 *, 0xB0)) <= 0x4E20U) {
        return;
    }
    target_020726ec(arg0);
}

void main_0206fb74_usa_m2c(void) {
    if (target_021cd454 == 0) {
        return;
    }
    FreeEntryListWithCallbacks();
    target_021cd454 = 0;
}

