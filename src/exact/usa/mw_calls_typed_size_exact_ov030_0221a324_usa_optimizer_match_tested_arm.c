/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define memcmp target_020a8d1c
#define strcmp target_020ab570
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


M2C_UNK target_0205d9e0();
M2C_UNK target_0205da30();
M2C_UNK target_02092cfc();
M2C_UNK target_02244f70();
M2C_UNK target_02244fa0();
M2C_UNK target_02245758();
M2C_UNK target_0224578c();
extern M2C_UNK target_02250840;
extern M2C_UNK target_02252a08;
s32 memcmp();
unsigned short strcmp();
s32 target_02219f1c();
s32 target_02244e10();
s32 target_02244edc();
s32 target_02245634();
void * target_02218530();

#pragma optimize_for_size off
void ov030_0221a324_usa_optimizer_match(M2C_UNK arg0, void *arg1) {
    struct { u8 bytes[23]; } sp11;
    struct { u8 bytes[5]; } spC;
    s32 temp_r8;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    u32 temp_r1_2;
    void *temp_r1;

    var_r6 = 0;
    if (M2C_FIELD(arg1, s32 *, 0) != 0) {
        return;
    }
    var_r5 = 0;
    if ((s32) M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x14) > 0) {
        var_r7 = 0;
        do {
            if (target_02244edc(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7) == 1) {
                target_0224578c(target_02218530(), M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7, &sp11);
                if (strcmp(&sp11, arg1 + 0x8E) == 0) {
                    target_0205d9e0(arg0, M2C_FIELD(arg1, s32 *, 4));
                    target_02245758(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7, M2C_FIELD(arg1, s32 *, 4));
                    target_02244f70(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7, 1);
                    if (target_02244e10(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7) != 0) {
                        target_02244fa0(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7, 1);
                    }
                    var_r6 = 1;
                }
            } else if ((target_02244edc(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7) == 3) || (target_02244edc(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7) == 2)) {
                temp_r1_2 = M2C_FIELD(target_02218530(), u32 *, 0x24);
                target_02092cfc(&spC, 5, &target_02250840, (u8) (temp_r1_2 >> 0x18), (s32) (u8) (temp_r1_2 >> 0x10), (s32) (u8) (temp_r1_2 >> 8), (s32) (u8) temp_r1_2);
                s32 field_value_33;
                field_value_33 = M2C_FIELD(arg1, s32 *, 4);
                temp_r8 = field_value_33;
                if ((temp_r8 == target_02245634(target_02218530(), M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7)) && (memcmp(&spC, arg1 + 0x97, 4) == 0)) {
                    target_0205d9e0(arg0, temp_r8);
                    target_02244f70(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7, 1);
                    if (target_02244e10(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7) != 0) {
                        target_02244fa0(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r7, 1);
                    }
                    var_r6 = 1;
                }
            }
            var_r7 += 0xC;
            var_r5 += 1;
        } while (var_r5 < (s32) M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x14));
    }
    if (var_r6 != 0) {
        target_02219f1c(M2C_FIELD(arg1, s32 *, 4));
        return;
    }
    target_0205da30(arg0, M2C_FIELD(arg1, s32 *, 4));
}
