/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyBytes target_020a8c44
#define Strlen_020ab40c target_020ab40c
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
typedef struct st_206fcb0_0 {
    int field_0;
    char padding_4[4];
    unsigned int field_8;
    unsigned int field_c;
    char padding_10[52];
    unsigned int field_44;
} st_206fcb0_0;



extern char target_020c5b3c;
extern char target_020c5b3d;
extern char target_020c5b3e;
extern char target_020c5b3f;
extern char target_020c5b48;
extern char target_020c5b49;
extern char target_020c5b4a;
extern char target_020c5b4b;
extern char target_020c5b4c;
extern char target_020c5b4d;
extern char target_021ccaf8;
extern char target_021cd45c;
extern char target_021cd45d;
extern char target_021cd45e;
extern char target_021cd45f;
extern int target_0206fbc4();
extern int MemCopyBytes();
extern int Strlen_020ab40c();
extern unsigned int target_021cd47c;

void main_0206fcb0_usa_angr(st_206fcb0_0 *a0)
{
    char v20;  
    unsigned int v21;  
    char v0;  
    char v1;  
    char v2;  
    char v3;  
    char v4;  
    char v5;  
    char v6;  
    char v7;  
    unsigned int v8;  
    char v9;  
    char v10;  
    char v11;  
    char v12;  
    char v13;  
    char v14;  
    char v15;  
    char v16;  
    char v17;  
    char v18;  
    char v19[53];  

    v20 = target_020c5b4b;
    v4 = target_020c5b4c;
    v0 = target_020c5b48;
    v1 = target_020c5b49;
    v2 = target_020c5b4a;
    v3 = target_020c5b4b;
    v6 = 3;
    v7 = 13;
    v5 = target_020c5b4d;
    v21 = a0->field_8;
    v8 = v21 * 0x1000000 & 0xff000000 | v21 * 0x100 & 0xff0000 | v21 >> 24 & 0xff | v21 >> 8 & 0xff00;
    v9 = a0->field_c;
    if (!a0->field_44)
    {
        v20 = 1;
        if (!a0->field_44)
            goto LABEL_206fd6a;
LABEL_206fd69:
        v20 = 0;
    }
    else
    {
        if (a0->field_44)
            goto LABEL_206fd69;
LABEL_206fd6a:
    }
    v10 = v20;
    v11 = target_020c5b3c;
    v12 = target_020c5b3d;
    v13 = target_020c5b3e;
    v14 = target_020c5b3f;
    v15 = target_021cd45c;
    v16 = target_021cd45d;
    v17 = target_021cd45e;
    v18 = target_021cd45f;
    if (Strlen_020ab40c(&target_021ccaf8))
        MemCopyBytes(v19, &target_021ccaf8, 50);
    target_0206fbc4(a0->field_0, target_021cd47c, 27901, &v0, 73);
    return;
}

