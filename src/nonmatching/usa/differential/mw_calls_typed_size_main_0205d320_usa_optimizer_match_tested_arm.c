/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsifree target_0205122c
#define gsimalloc target_020511fc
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


M2C_UNK gsifree();
extern s32 target_0205cc78();
s32 target_02050664();
s32 target_02056f1c();
s32 target_0205756c();
s32 target_020576ac();
u8 * gsimalloc();

void main_0205d320_usa_optimizer_match(void *arg0) {
    u8 *temp_r0;
    s32 temp_r7;
    u32 var_r8;
    s32 temp_r3;
    s32 temp_r2;
    s32 temp_r1;
    s32 temp_r0_2;
    u32 sp0;

    temp_r7 = target_02050664();
    var_r8 = 0;
    temp_r0 = gsimalloc(0x2000);
    if (temp_r0 == NULL) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 1;
        return;
    }
loop_21:
    if ((M2C_FIELD(arg0, s32 *, 0x120) == 0) && (var_r8 < (u32) M2C_FIELD(arg0, u32 *, 0x184))) {
        sp0 = 0x2000;
        temp_r0_2 = target_020576ac(arg0, temp_r0, &sp0);
        switch (temp_r0_2) {
        case 3:
        case 2:
            M2C_FIELD(arg0, s32 *, 0x120) = 1;
            temp_r1 = M2C_FIELD(arg0, s32 *, 0x128);
            if (temp_r1 > 0) {
                if ((s32) M2C_FIELD(arg0, s32 *, 0x124) < temp_r1) {
                    M2C_FIELD(arg0, s32 *, 0x3C) = 0xF;
                }
            }
            break;
        case 1:
            break;
        default:
            if (M2C_FIELD(arg0, s32 *, 0x194) != 0) {
                if (target_02056f1c(arg0 + 0xC0, temp_r0, sp0) != 0) {
                    M2C_FIELD(arg0, s32 *, 0xA8) = (s32) M2C_FIELD(arg0, s32 *, 0xAC);
                    if (target_0205756c(arg0) == 0) {
                        M2C_FIELD(arg0, s32 *, 0x120) = 1;
                        M2C_FIELD(arg0, s32 *, 0x3C) = 0x11;
                    } else {
                        temp_r3 = M2C_FIELD(arg0, s32 *, 0xAC);
                        temp_r2 = M2C_FIELD(arg0, s32 *, 0xA8) - temp_r3;
                        if (temp_r2 != 0) {
                            if (target_0205cc78(arg0, M2C_FIELD(arg0, s32 *, 0xA0) + temp_r3, temp_r2) != 0) {
                                goto block_20;
                            }
                        } else {
                            goto block_20;
                        }
                    }
                }
            } else if (target_0205cc78(arg0, temp_r0, (s32) sp0) != 0) {
block_20:
                var_r8 = target_02050664() - temp_r7;
                goto loop_21;
            }
            break;
        }
    }
    gsifree(temp_r0);
}
