/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendCardCommand8B main_020030b4_usa_m2c
#define SendCardCommand85 main_020030a0_usa_m2c
#define SendCardCommand82 main_02003054_usa_m2c
#define ReadCardHeaderMemoryInfo main_02003110_usa_m2c
#define SendCardCommandB5 main_020030fc_usa_m2c
#define SendCardCommand84 main_020030e8_usa_m2c
#define PollCardTransferStep main_02003474_usa_m2c
#define CheckCardTransferWithError main_02003418_usa_m2c
#define CopyDefaultRect main_02003a88_usa_m2c
#define GetCardStatus main_02003ab4_usa_m2c
#define PollCardTransfer target_02003314
#define SendCardCommandWaitIdle target_02002c48
#define PrepareCardTransfer target_02003178
#define StartCardRead target_02003378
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


 SendCardCommandWaitIdle();
 PrepareCardTransfer();
 PollCardTransfer();
extern M2C_UNK target_020c94a8;
extern s32 StartCardRead();

void SendCardCommand8B(s32 arg0) {
    SendCardCommandWaitIdle(0x8B000000U, arg0);
}

void SendCardCommand85(s32 arg0) {
    SendCardCommandWaitIdle(0x85000000U, arg0);
}

void SendCardCommand82(s32 arg0) {
    SendCardCommandWaitIdle(0x82000000U, arg0);
}

void ReadCardHeaderMemoryInfo(void) {
    s32 temp_r0;

    M2C_FIELD(&target_020c94a8, s32 *, 0) = (s32) (M2C_FIELD((void *)0x027FFE94, u16 *, 0) << 0x11);
    M2C_FIELD(&target_020c94a8, s32 *, 4) = (s32) (M2C_FIELD((void *)0x027FFE94, u16 *, 2) << 0x11);
    M2C_FIELD(&target_020c94a8, s32 *, 0x20) = (s32) (0x20000 << M2C_FIELD((void *)0x027FFE94, u8 *, -0x80));
    temp_r0 = M2C_FIELD((void *)0x027FFE94, s32 *, -0x34) & 0x7F7FFF;
    M2C_FIELD(&target_020c94a8, s32 *, 0x40) = temp_r0;
    M2C_FIELD(&target_020c94a8, s32 *, 0x44) = (s32) (temp_r0 & 0x406000);
    PrepareCardTransfer();
}

void SendCardCommandB5(s32 arg0) {
    SendCardCommandWaitIdle(0xB5000000U, arg0);
}

void SendCardCommand84(s32 arg0) {
    SendCardCommandWaitIdle(0x84000000U, arg0);
}

s32 PollCardTransferStep(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_r3;

    if (((arg2 < 1) || (arg2 > 3)) && (arg2 != -1)) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 2;
        PollCardTransfer();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 1;
        return 0;
    }
    if ((arg3 - 1) != 0) {
        var_r3 = 1;
    } else {
        var_r3 = 0;
    }
    if (var_r3 & (arg0 | arg1)) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 0;
        PollCardTransfer();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 1;
        return 0;
    }
    if (arg1 == 0) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 1;
        PollCardTransfer();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 1;
        return 0;
    }
    if ((u32) (arg1 + (M2C_FIELD(&target_020c94a8, s32 *, 4) + arg0)) <= (u32) M2C_FIELD(&target_020c94a8, u32 *, 0x20)) {
        return 1;
    }
    PollCardTransfer();
    M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 1;
    return 0;
}

s32 CheckCardTransferWithError(u32 arg0) {
    if (PollCardTransfer() == 0) {
        PollCardTransfer();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x8E;
        return 0;
    }
    if (StartCardRead(arg0) != 0) {
        return 1;
    }
    PollCardTransfer();
    M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x83;
    return 0;
}

void CopyDefaultRect(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(&target_020c94a8, s32 *, 0x10);
    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(&target_020c94a8, s32 *, 0x14);
    M2C_FIELD(arg0, s32 *, 8) = (s32) M2C_FIELD(&target_020c94a8, s32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) M2C_FIELD(&target_020c94a8, s32 *, 0x1C);
}

s32 GetCardStatus(void) {
    s32 var_r0;

    var_r0 = M2C_FIELD(&target_020c94a8, s32 *, 0x28);
    if (var_r0 & 0x80) {
        var_r0 = 4;
    }
    return var_r0;
}

