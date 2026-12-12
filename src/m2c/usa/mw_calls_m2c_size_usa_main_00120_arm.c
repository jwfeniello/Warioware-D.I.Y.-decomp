/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadCardWithRetry main_02003928_usa_m2c
#define GetCardStatus_02003acc main_02003acc_usa_m2c
#define PollCardTransfer target_02003314
#define ReadCardSector target_02002cf0
#define CardReadStatusByte target_02003068
#define PollOrStartCardRead target_020033c8
#define CheckCardTransferWithError target_02003418
#define PollCardTransferStep target_02003474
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


 PollCardTransfer();
extern M2C_UNK target_020c94a8;
extern s32 ReadCardSector();
extern s32 CardReadStatusByte();
extern s32 PollOrStartCardRead();
extern s32 CheckCardTransferWithError();
extern s32 PollCardTransferStep();

s32 ReadCardWithRetry(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_r6;
    s32 var_r7;
    u32 var_r4;

    var_r7 = arg0;
    var_r6 = arg2;
    if ((M2C_FIELD(&target_020c94a8, s32 *, 0x28) == 5) || (M2C_FIELD(&target_020c94a8, s32 *, 0x28) & 0x80)) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 5;
        return 0;
    }
    if (PollCardTransferStep(arg1, var_r6, arg3, 0x200) == 0) {
        return 0;
    }
    var_r4 = M2C_FIELD(&target_020c94a8, s32 *, 4) + arg1;
    if (PollOrStartCardRead(var_r4) == 0) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 0;
        return 0;
    }
    M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 0;
loop_8:
    M2C_FIELD(&target_020c94a8, s32 *, 0x38) = (s32) (M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 0x10);
    if (ReadCardSector(var_r4, var_r7, arg3, M2C_FIELD(&target_020c94a8, s32 *, 0x40)) == 0) {
        PollCardTransfer();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x8D;
        return 0;
    }
    var_r6 -= 0x200;
    if (var_r6 != 0) {
        var_r4 += 0x200;
        if (!(var_r4 & 0x1FFFF) && (CheckCardTransferWithError(var_r4) == 0)) {
            M2C_FIELD(&target_020c94a8, s32 *, 0x38) = (s32) (M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 1);
            return 0;
        }
        var_r7 += 0x200;
        goto loop_8;
    }
    if (PollCardTransfer() != 0) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = var_r7;
        return 1;
    }
    M2C_FIELD(&target_020c94a8, s32 *, 0x38) = (s32) (M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 2);
    PollCardTransfer();
    M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x8E;
    return 0;
}

s32 GetCardStatus_02003acc(void) {
    s32 temp_r0;
    u32 temp_r0_2;

    if ((M2C_FIELD(&target_020c94a8, s32 *, 0x28) == 5) || (M2C_FIELD(&target_020c94a8, s32 *, 0x28) & 0x80)) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 5;
        return -1;
    }
    temp_r0_2 = (u32) CardReadStatusByte(M2C_FIELD(&target_020c94a8, s32 *, 0x44));
    M2C_FIELD(&target_020c94a8, u32 *, 0x30) = temp_r0_2;
    if (!(temp_r0_2 & 0x80)) {
        temp_r0 = (temp_r0_2 >> 2) & 3;
        M2C_FIELD(&target_020c94a8, s32 *, 0x2C) = temp_r0;
        return temp_r0;
    }
    PollCardTransfer();
    M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x85;
    return -1;
}

