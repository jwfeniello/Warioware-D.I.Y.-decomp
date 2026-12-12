/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsifree target_0205122c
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
extern M2C_UNK target_020c5078;
extern s8 target_020c4f40;
extern s8 target_020c5064;
s32 target_02054564(void);
s32 target_02054b08(void);
s32 target_02054c74(s8 *);
s32 target_02054d1c(void);
s32 target_02054d4c(void);
s32 target_02060f68(s32 **, s32, void *, s32 *, s32, M2C_UNK *);
s32 target_02062b8c(void **, void *);
s32 target_0206723c_a1647642489(void **, void *, s32);
void  target_02066350_a2(void **, s32);
void target_02050014(s32);
void target_02050028(s32, s32);
void gsifree(void *);
void target_02060b9c(s32 **, void *, s8 *);
void target_02060bcc(s32 **, void *, s32);
void target_02065700(M2C_UNK **, u8 *);

void main_02062cfc_usa_m2c_repaired_sweep_sp2p4_byte(s32 **arg0, s32 arg1) {
    s32 *outgoing_4;
    s32 outgoing_0;
    s32 sp8;
    s32 *temp_r4;
    s32 temp_r0;
    s32 temp_r2;
    void *temp_r1;
    void *var_r6;

    temp_r4 = *arg0;
    temp_r2 = M2C_FIELD(temp_r4, s32 *, 0x1F4);
    if (temp_r2 == 4) {
        return;
    }
    if (temp_r2 != 0) {
        if ((arg1 != 0) && (temp_r2 == 3)) {
            target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &target_020c5064);
            target_02060bcc(arg0, ((void *)temp_r4) + 0x210, M2C_FIELD(temp_r4, s32 *, 0x198));
            target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &target_020c4f40);
        }
        outgoing_0 = 1;
        outgoing_4 = &target_020c5078;
        target_02060f68(arg0, M2C_FIELD(temp_r4, s32 *, 0x1F0), ((void *)temp_r4) + 0x210, &sp8, outgoing_0, outgoing_4);
        temp_r0 = M2C_FIELD(temp_r4, s32 *, 0x1F0);
        if (temp_r0 != -1) {
            target_02050028(temp_r0, 2);
            target_02050014(M2C_FIELD(temp_r4, s32 *, 0x1F0));
            M2C_FIELD(temp_r4, s32 *, 0x1F0) = -1;
        }
        M2C_FIELD(temp_r4, s32 *, 0x1F4) = 4;
        M2C_FIELD(temp_r4, s32 *, 0x19C) = 0;
        M2C_FIELD(temp_r4, s32 *, 0x1A0) = 0;
    }
    if (target_02054564() != 0) {
        target_02054c74((s8 *) (((void *)temp_r4) + 0x220));
        if ((target_02054d1c() != 0) && (target_02054d4c() != 0)) {
            target_02054b08();
        }
    }
    gsifree(M2C_FIELD(temp_r4, void **, 0x1F8));
    M2C_FIELD(temp_r4, void **, 0x1F8) = NULL;
    gsifree(M2C_FIELD(temp_r4, void **, 0x208));
    M2C_FIELD(temp_r4, void **, 0x208) = NULL;
    gsifree(M2C_FIELD(temp_r4, void **, 0x210));
    M2C_FIELD(temp_r4, void **, 0x210) = NULL;
    gsifree(M2C_FIELD(temp_r4, void **, 0x5E0));
    M2C_FIELD(temp_r4, void **, 0x5E0) = NULL;
    gsifree(M2C_FIELD(temp_r4, void **, 0x5F0));
    M2C_FIELD(temp_r4, void **, 0x5F0) = NULL;
    if (M2C_FIELD(temp_r4, u8 **, 0x5C4) != NULL) {
        do {
            target_02065700(arg0, M2C_FIELD(temp_r4, u8 **, 0x5C4));
        } while (M2C_FIELD(temp_r4, u8 **, 0x5C4) != NULL);
    }
    M2C_FIELD(temp_r4, u8 **, 0x5C4) = NULL;
    var_r6 = M2C_FIELD(temp_r4, void **, 0x5D4);
    if (var_r6 != NULL) {
        do {
            temp_r1 = var_r6;
            var_r6 = M2C_FIELD(var_r6, void **, 0x4C);
            target_02066350_a2((void **) arg0, (s32) temp_r1);
        } while (var_r6 != NULL);
    }
    M2C_FIELD(temp_r4, void **, 0x5D4) = NULL;
    do {

    } while (target_0206723c_a1647642489((void **) arg0, target_02062b8c, 0) == 0);
}

