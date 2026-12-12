/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecoveredRoutine_0220dbc0 ov030_0220dbc0_usa_RecoveredRoutine
#define MemCopyAsm target_020956d8
#define strncmp target_020ab684
#define SearchAround target_0220e254
#define SearchDifferentChannel target_0220e340
#define SearchStealth target_0220e468
#define RestartSearch target_0220e124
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
extern M2C_UNK target_0224bc24;
extern M2C_UNK target_0224bc34;
extern M2C_UNK target_0224bc40;
extern M2C_UNK target_0224f1c0;
extern s32 target_0224bc2c;
s32 target_02084c60(void *, M2C_UNK *);
s32 target_020856c0(void);
s32 strncmp(s8 *, M2C_UNK *, s32);
s32 target_0220eba8(void *);
u32 target_0220ca70(void);
u8 target_0220cb6c(u32);
u8 target_0220dae0(s32);
u8 target_0220dd0c(void *);
u8 target_0220e204(void *);
u8 SearchAround(void *);
u8 target_0220e2f8(void *);
u8 SearchDifferentChannel(void *);
u8 SearchStealth(void *);
u8 target_0220e64c(void *, u8);
u8 target_0220e710(void *);
void * target_0220c9b8(s32);
void target_0207a9a8(u32 *, u32 *);
void target_02084f54(M2C_UNK *, s32, s32);
void MemCopyAsm(void *, u32, u32);
void target_0220ca8c(s32);
void target_0220d1d0(void *);
void RestartSearch(u8);


typedef struct Entry { u8 a; u8 b; u8 c; u8 d; u8 data[0x20]; } Entry;
u8 RecoveredRoutine_0220dbc0(void *arg0) {
    Entry *entry = (Entry *)((u8 *)arg0 + 0x300);
    u8 index = target_0220dd0c(arg0);
    u32 mode;
    entry += index;
    mode = (u32)(M2C_FIELD(arg0, u8 *, 0xD0C) << 0x1C) >> 0x1C;
    if (mode == 0 || mode == 6) {
        MemCopyAsm(&target_0224bc2c, (u32)entry->data, 8U);
        entry->d = 8;
        entry->b = 8;
        index += 1;
    }
    return index;
}