/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IncrementRecordCounter33ECAndInit main_0202b380_usa_recovered_types
#define ResetSceneRecordSlots target_020308a0
#define ClearTrackEntryFlags target_02032028
#define DoNothing_020321e4 target_020321e4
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
extern M2C_UNK target_021a33e0;
extern M2C_UNK target_021a33ec;
extern M2C_UNK target_021cad24;
extern s32 ResetSceneRecordSlots();
extern s32 ClearTrackEntryFlags();
extern s32 DoNothing_020321e4(void *);

void IncrementRecordCounter33ECAndInit(s32 arg0, s32 arg1) {
    *(u32 *)((u8 *)&target_021a33ec + ((arg1 * 4))) = *(u32 *)((u8 *)&target_021a33ec + ((arg1 * 4))) + 1;
    switch (arg1) {
    case 0:
        ResetSceneRecordSlots(M2C_FIELD(&target_021cad24, void **, 0xB2C));
        return;
    case 1:
        ClearTrackEntryFlags(M2C_FIELD(&target_021cad24, void **, 0xB2C));
        return;
    case 2:
        DoNothing_020321e4(M2C_FIELD(&target_021cad24, void **, 0xB2C));
        return;
    }
}
