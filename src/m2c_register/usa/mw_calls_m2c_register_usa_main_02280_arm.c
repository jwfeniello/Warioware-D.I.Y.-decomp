/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsifree target_0205122c
#define CreateDynamicArray target_0204f760
#define FreeEntryListWithCallbacks target_0204f7b8
#define gsimalloc target_020511fc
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
 gsifree();
 target_02056620();
s16 gsimalloc();
s32 CreateDynamicArray();
void target_020551f0();
void target_020551f4();

s16 main_0205508c_usa_m2c_register(void) {
    s16 var_r4;
    s32 temp_r0;
    s32 temp_r0_2;

    var_r4 = gsimalloc(0x10);
    if (var_r4 == 0) {
        return 0;
    }
    temp_r0 = CreateDynamicArray(0x18, 0x20, target_020551f0);
    M2C_FIELD(var_r4, s32 *, 0) = temp_r0;
    if (temp_r0 == 0) {
        gsifree(var_r4);
        return 0;
    }
    temp_r0_2 = CreateDynamicArray(0x18, 0x10, target_020551f4);
    M2C_FIELD(var_r4, s32 *, 4) = temp_r0_2;
    if (temp_r0_2 == 0) {
        FreeEntryListWithCallbacks(M2C_FIELD(var_r4, s32 *, 0));
        gsifree(var_r4);
        return 0;
    }
    target_02056620(var_r4);
    return var_r4;
}

