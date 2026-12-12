/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneEntry main_0204e9a8_usa_m2c_abi_sweep_sp2p4_byte_s
#define ConfigureSceneEntrySprites target_0204eee8
#define DynamicCast target_020b6384
#define ConfigureSceneEntrySlot target_0204f2e8
#define LoadSceneScriptTilemap target_0204f318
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
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c213c;
void * DynamicCast();
void ConfigureSceneEntrySprites();
void ConfigureSceneEntrySlot();
void LoadSceneScriptTilemap();

void ConfigureSceneEntry(void *arg0, void *arg1) {
    s32 temp_r1;
    s32 var_r6;
    u16 temp_r2;
    void *temp_r4;
    void *var_r1;

    var_r1 = arg1;
    if (var_r1 != NULL) {
        var_r1 = DynamicCast(var_r1, &target_020c0544, &target_020c213c, -1);
    }
    if (var_r1 != NULL) {
        temp_r2 = M2C_FIELD(var_r1, u16 *, 0x1368);
        temp_r4 = ((void *)var_r1) + 0x1368;
        switch (temp_r2) {
        case 19:
            M2C_FIELD(var_r1, u16 *, 0x1368) = 0x18U;
            temp_r1 = M2C_FIELD(temp_r4, s32 *, 4);
            if (temp_r1 == 0x7F) {
                var_r6 = 0;
                do {
                    ConfigureSceneEntrySprites(arg0, var_r6, M2C_FIELD(temp_r4, u32 *, 8), M2C_FIELD(temp_r4, u32 *, 0xC));
                    var_r6 += 1;
                } while (var_r6 < 0x5B);
                return;
            }
            ConfigureSceneEntrySprites(arg0, temp_r1, M2C_FIELD(temp_r4, u32 *, 8), M2C_FIELD(temp_r4, u32 *, 0xC));
            return;
        case 20:
            M2C_FIELD(var_r1, u16 *, 0x1368) = 0x18U;
            ConfigureSceneEntrySlot(arg0, M2C_FIELD(temp_r4, s32 *, 4), (s16) M2C_FIELD(temp_r4, u32 *, 8), (s16) M2C_FIELD(temp_r4, u32 *, 0xC), (s32) (u16) M2C_FIELD(temp_r4, s32 *, 0x10));
            return;
        case 21:
            M2C_FIELD(var_r1, u16 *, 0x1368) = 0x18U;
            LoadSceneScriptTilemap(arg0, 1U, (u8) M2C_FIELD(temp_r4, s32 *, 4), (u8) M2C_FIELD(temp_r4, u32 *, 8));
            break;
        }
    }
}

