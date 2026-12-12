/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckTransferModeComplete ov005_021e75dc_usa_m2c_callsite_size_composed
#define NormalizeTransferMode target_0220247c_a2
#define LoadSaveRecordFromArchive target_0202bef8
#define CheckTransferSecondaryDoneAndFlag target_021fffd8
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

typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_02204fa0;
extern s32 target_021a2d24;
extern s32 target_021a5d24;
s32  NormalizeTransferMode();
s32 LoadSaveRecordFromArchive();
s32 CheckTransferSecondaryDoneAndFlag();

void CheckTransferModeComplete(void *arg0) {
    s32 outgoing_4;
    s32 outgoing_0;
    s32 temp_r2;
    s32 temp_r5;

    if ((CheckTransferSecondaryDoneAndFlag() == 0) && (M2C_FIELD(M2C_FIELD(arg0, void **, 0x28E7C), s32 *, 0x5C) == 3)) {
        M2C_FIELD(arg0, s8 *, 0x2551) = 0;
        temp_r5 = M2C_FIELD(arg0, s32 *, 0x25C0);
        temp_r2 = NormalizeTransferMode(M2C_FIELD(arg0, s32 *, 0x25B8), (s32) (arg0 + 0x2000));
        outgoing_0 = temp_r5;
        outgoing_4 = &target_021a2d24;
        if (LoadSaveRecordFromArchive(&target_021a2d24, &target_021a5d24, temp_r2, 0U, outgoing_0, outgoing_4) == 0) {
            {
                struct Init_13 { u8 pad_0[9553]; s8 field_2551; u8 pad_2552[158010]; s8 field_28e8c; };
                struct Init_13 *state = (struct Init_13 *)arg0;
                state->field_2551 = 1;
                state->field_28e8c = 1;
            }
            return;
        }
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xf60);
    }
}

