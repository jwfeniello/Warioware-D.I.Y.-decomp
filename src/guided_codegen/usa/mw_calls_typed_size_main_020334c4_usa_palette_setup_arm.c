/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPreviewCanvasResources main_020334c4_usa_palette_setup
#define LoadSceneResourceDefault target_02007a58
#define InitCanvasSurface target_01ff82f0
#define LoadTwoResources target_0200136c
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define InitPreviewDescriptor target_02016854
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

typedef unsigned char uint8_t; typedef signed char int8_t;
typedef unsigned short uint16_t; typedef signed short int16_t;
typedef unsigned int uint32_t; typedef int int32_t;
typedef unsigned long long uint64_t; typedef long long int64_t;
typedef _Bool bool;
#define false 0
#define true 1
typedef struct st_20334c4_1 {
    char padding_0[256];
    unsigned short field_100;
} st_20334c4_1;

typedef struct st_20334c4_0 {
    char padding_0[4096];
    char field_1000;
    char padding_1001[127];
    char field_1080;
    char padding_1081[11];
    char field_108c;
    char padding_108d[95];
    char field_10ec;
    char padding_10ed[19];
    unsigned short field_1100;
    char padding_1102[106];
    char field_116c;
    char padding_116d[11];
    int field_1178;
} st_20334c4_0;


extern int InitCanvasSurface();
extern int LoadTwoResources();
extern int AllocWithFlags();
extern int FreeHeapLocked();
extern int LoadSceneResourceDefault();
extern int InitPreviewDescriptor();


extern const char target_020c0f50[]; /* Menu/Misc */

extern const char target_020c0f5c[]; /* BNorm.NCLR */

extern const char target_020c0f68[]; /* BNega.NCLR */

void LoadPreviewCanvasResources(st_20334c4_0 *a0)
{
    unsigned int v0;  
    unsigned int v1;  
    st_20334c4_1 *v3;  

    LoadTwoResources(target_020c0f50);
    v0 = 14;
    do
    {
        v1 = v0;
        a0->padding_0[212 + 280 * v1] = v1;
        v0 = v1 - 1;
    } while ((int)(v1 - 1) >= 0);
    LoadSceneResourceDefault(&a0->field_1080, target_020c0f5c, 0);
    LoadSceneResourceDefault(&a0->field_108c, target_020c0f68, 0);
    a0->field_1100 = 0;
    InitCanvasSurface(&a0->field_10ec, 24, 16);
    InitPreviewDescriptor(&a0->field_116c, &a0->field_10ec, 23, 1);
    v3 = (st_20334c4_1 *)(&a0->field_1000);
    if (*(int *)&v3[1].padding_0[118])
    {
        FreeHeapLocked(*(int *)&v3[1].padding_0[118]);
        a0->field_1178 = 0;
    }
    a0->field_1178 = (unsigned int)AllocWithFlags(0x8000, 0);
    return;
}
