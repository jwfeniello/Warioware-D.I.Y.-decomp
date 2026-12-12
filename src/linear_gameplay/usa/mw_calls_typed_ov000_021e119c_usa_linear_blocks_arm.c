/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTilePanelLargeAlt ov000_021e119c_usa_linear_blocks
#define LoadTileResourceAt target_02008fac
#define CopyTilesWithDefault target_01ff87cc
#define LoadScreenGraphicsByIndex target_021e1d7c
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


extern s32 LoadTileResourceAt(s32, s32, s32);
extern u8 target_021a0b34[];
extern u8 target_021e1ee8[];
extern u8 target_021e1f84[];
extern void CopyTilesWithDefault(void *, s32, s32);
extern void LoadScreenGraphicsByIndex(void *, s32, s32);

void LoadTilePanelLargeAlt(void * arg0, s32 arg1) {
    u32 value0 = *(u32 *)((((u32)target_021e1f84) + (arg1 << 2)));
    LoadScreenGraphicsByIndex((void *)(((u32)arg0)), 0x24u, value0);
    u32 value1 = *(u32 *)((((u32)target_021e1ee8) + (arg1 << 2)));
    CopyTilesWithDefault((void *)(((value1 * 0x28u) + (((u32)arg0) + 0x24e8))), 0x25u, 0);
    LoadTileResourceAt(((u32)target_021a0b34), 0, ((arg1 * 0x14u) + (((u32)arg0) + 0x28d0)));
}

