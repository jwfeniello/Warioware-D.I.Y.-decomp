/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPaletteFile_02007f28 main_02007f28_usa_relations
#define LoadPaletteData target_02007a08
#define LoadFile target_02001304
#define FreeHeapLocked target_0200274c
#define FindBlockPLTTAndInit target_02088554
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

extern int LoadFile();
extern int FreeHeapLocked();
extern int LoadPaletteData();
extern int FindBlockPLTTAndInit();

void LoadPaletteFile_02007f28(int a0, unsigned int a1, int a2, int a3, int a4, int a5)
{
    int v1;  
    int v2;  
    unsigned int v3;  
    unsigned int v4;  
    int *v0;  

    v0 = NULL;
    v1 = LoadFile(a2, 0);
    FindBlockPLTTAndInit(v1, &v0);
    v2 = v0[2];
    if (!a5)
        a5 = v2 - a4;
    if ((unsigned int)a5 > (unsigned int)v2)
        a5 = v2;
    if (a1 & 16)
    {
        v3 = a1 & 12;
        if (v3 == 4)
            LoadPaletteData(a0, a3, v0[3], a4, a5);
        if (v3 == 8)
            LoadPaletteData(a0 + 12, a3, v0[3], a4, a5);
    }
    if (a1 & 32)
    {
        v4 = a1 & 12;
        if (v4 == 4)
            LoadPaletteData(a0 + 24, a3, v0[3], a4, a5);
        if (v4 == 8)
            LoadPaletteData(a0 + 36, a3, v0[3], a4, a5);
    }
    if (v1)
        FreeHeapLocked(v1);
    return;
}

