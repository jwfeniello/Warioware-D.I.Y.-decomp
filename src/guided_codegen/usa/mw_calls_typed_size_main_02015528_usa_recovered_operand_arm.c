/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResizeCanvasBuffer main_02015528_usa_recovered_operand
#define FreeHeapLocked target_0200274c
#define FillBufferRange target_01ff8398
#define MemCopy32 target_020955c4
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

struct Data_FillBufferRange_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_ResizeCanvasBuffer_arg0 {
    u8 padding_0[20];
    u16 field_14;
};
struct Data_func_0201567c_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[8];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u8 padding_28[8];
    u32 field_30;
    u8 padding_34[12];
    u32 field_40;
    u32 field_44;
    u8 padding_48[12];
    u32 field_54;
    u8 padding_58[12];
    u32 field_64;
    u8 padding_68[8];
    u32 field_70;
    u8 padding_74[4];
    u32 field_78;
};
s32 target_0201567c(struct Data_func_0201567c_arg0 *, s32, s32);
void FillBufferRange(struct Data_FillBufferRange_arg0 *, s32);
void FreeHeapLocked(void);
void MemCopy32(u32 *, s32, u32);

s32 ResizeCanvasBuffer(struct Data_ResizeCanvasBuffer_arg0 *arg0) {
    s32 temp_r1;
    s32 temp_r1_2;

    if (arg0->field_14 == 0) {
        return 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x6C) == 0) {
        return 1;
    }
    if (M2C_FIELD(arg0, u32 **, 0x70) == NULL) {
        return 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x64) == 0) {
        return 1;
    }
    if (target_0201567c((struct Data_func_0201567c_arg0 *) arg0, M2C_FIELD(arg0, s32 *, 0x34), M2C_FIELD(arg0, s32 *, 0x58)) != 0) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x34) >= 0x12D92) {
            FillBufferRange((struct Data_FillBufferRange_arg0 *) arg0, M2C_FIELD(arg0, s32 *, 0x78));
            if (M2C_FIELD(arg0, s32 *, 0x6C) != 0) {
                FreeHeapLocked();
                M2C_FIELD(arg0, s32 *, 0x6C) = 0;
            }
            if (M2C_FIELD(arg0, u32 **, 0x70) != NULL) {
                FreeHeapLocked();
                M2C_FIELD(arg0, u32 **, 0x70) = NULL;
            }
            if (M2C_FIELD(arg0, s32 *, 0x64) != 0) {
                FreeHeapLocked();
                M2C_FIELD(arg0, s32 *, 0x64) = 0;
            }
            return 1;
        }
        MemCopy32(M2C_FIELD(arg0, u32 **, 0x70), M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, u32 *, 8));
        M2C_FIELD(arg0, s32 *, 0x60) = (s32) (M2C_FIELD(arg0, s32 *, 0x60) + 1);
        temp_r1 = M2C_FIELD(arg0, s32 *, 0x34) + M2C_FIELD(arg0, s32 *, 0x2C);
        M2C_FIELD(arg0, s32 *, 0x34) = temp_r1;
        if (temp_r1 >= 0xC90C) {
            M2C_FIELD(arg0, s32 *, 0x58) = (s32) ((M2C_FIELD(arg0, s32 *, 0x5C) * (((s32) M2C_FIELD(arg0, s32 *, 0x40) >> 6) + 1)) + M2C_FIELD(arg0, s32 *, 0x58));
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x34) >= 0x6486) {
            M2C_FIELD(arg0, s32 *, 0x58) = (s32) (M2C_FIELD(arg0, s32 *, 0x58) + M2C_FIELD(arg0, s32 *, 0x5C));
        
        } else {
            M2C_FIELD(arg0, s32 *, 0x58) = (s32) (M2C_FIELD(arg0, s32 *, 0x58) + ((s32) M2C_FIELD(arg0, s32 *, 0x5C) >> 3));

        }
        
    }
    return 0;
}
