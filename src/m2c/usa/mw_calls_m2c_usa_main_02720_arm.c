/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeEntryListWithCallbacks target_0204f7b8
#define gsimalloc target_020511fc
#define gsifree target_0205122c
#define PollDiscoveryPackets target_0206f480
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


 FreeEntryListWithCallbacks();
 target_0204fc98();
 target_02050014();
 target_02050660();
 gsimalloc();
 gsifree();
 target_0206c584();
 target_0206e734();
 PollDiscoveryPackets();
s32 target_0204feec();
s32 target_02050664();
s32 target_0206dfc4();
s32 target_0206e0b8();
s32 target_0206f080();

s32 main_0206e43c_usa_m2c(void *arg0) {
    s32 sp0;

    if (target_0206dfc4(arg0, 7, M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44) + 7, &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    if (target_0206e0b8(arg0) != 0) {
        return 1;
    }
    return 0;
}

s32 main_0206e3d8_usa_m2c(void *arg0) {
    s32 sp0;

    if (target_0206dfc4(arg0, 6, M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44) + 7, &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    if (target_0206e0b8(arg0) != 0) {
        return 1;
    }
    return 0;
}

s32 main_0206f0d8_usa_m2c(void *arg0) {
    s32 sp0;

    sp0 = target_02050664();
    if (target_0204feec(M2C_FIELD(arg0, s32 *, 0xC), target_0206f080, &sp0) == 0) {
        return 1;
    }
    return 0;
}

void main_0206eb88_usa_m2c(void) {
    gsimalloc(0xA0);
}

s32 main_0206e2f4_usa_m2c(void *arg0) {
    s32 sp0;

    if (target_0206dfc4(arg0, 4, M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44) + 7, &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    if (target_0206e0b8(arg0) != 0) {
        return 1;
    }
    return 0;
}

void main_0206f7c0_usa_m2c(void) {
    PollDiscoveryPackets();
}

void main_0206e8b0_usa_m2c(s32 *arg0) {
    target_0206c584(*arg0);
}

void main_0206e718_usa_m2c(void *arg0) {
    target_0206e734(M2C_FIELD(arg0, void **, 8), M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, u16 *, 4));
}

void main_0206eb3c_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x1C) != 0) {
        M2C_FIELD(arg0, s32 *, 0x14) = 1;
        return;
    }
    target_02050014(M2C_FIELD(arg0, s32 *, 0));
    target_0204fc98(M2C_FIELD(arg0, s32 *, 0xC));
    FreeEntryListWithCallbacks(M2C_FIELD(arg0, s32 *, 0x10));
    gsifree(arg0);
    target_02050660();
}

