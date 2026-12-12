/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAllNodeEntries main_02011d3c_usa_angr
#define ResetNodeAndUpdate target_02089b3c
#define DynamicCast target_020b6384
#define GetEntryAt target_0201168c
#define SetEntryAnimation target_02011960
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
typedef struct st_201168c_0 {
    char padding_0[200];
    struct st_201168c_1 *field_c8;
    unsigned int field_cc;
} st_201168c_0;

typedef struct st_201168c_1 {
    unsigned int field_0;
} st_201168c_1;



extern int ResetNodeAndUpdate(unsigned int *);
extern int DynamicCast(int *, int *, int *, int);
extern int target_020c0544;
extern int target_020c0594;
extern void * GetEntryAt(void *, unsigned int);
extern void SetEntryAnimation(void *, int, int);

void ResetAllNodeEntries(st_201168c_0 *a0, unsigned int a1, unsigned int a2, unsigned int a3)
{
    unsigned int i;  
    unsigned int v2;  
    unsigned int v0;  

    v0 = a3;
    for (i = 0; i < a0->field_cc; i += 1)
    {
        v2 = GetEntryAt(a0, i);
        if (v2)
            v2 = DynamicCast(v2, &target_020c0544, &target_020c0594, -0x1);
        SetEntryAnimation(v2, 1, 0);
        ResetNodeAndUpdate(v2 + 232);
    }
    return;
}

