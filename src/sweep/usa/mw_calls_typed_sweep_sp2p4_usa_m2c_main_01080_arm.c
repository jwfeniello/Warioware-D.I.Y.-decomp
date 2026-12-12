/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetConnectionEntryState main_02024770_usa_m2c_sweep_sp2p4_flags_var_r4_2
#define GetNetworkStatusFlags main_020249b4_usa_m2c_sweep_sp2p4_flags_var_r4
#define BeginWorkerUpdate main_020251f4_usa_m2c_sweep_sp2p4_byte
#define MemClearWrapper target_02020b8c
#define BeginPendingOperation target_02025620
#define ClearPendingOperationFlag_02025678 target_02025678
#define IsTransferReadyToSend target_02025148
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 MemClearWrapper();
 BeginPendingOperation();
 ClearPendingOperationFlag_02025678();
extern s32 IsTransferReadyToSend();
s32 target_02216bbc();
s32 target_02244e10();
s32 target_02245434();
s32 target_02245464();
s32 target_022454a8();
s32 target_022454d8();
s32 target_02245598();
u32 target_02244edc();

s32 ResetConnectionEntryState(void *arg0) {
    s32 var_r4;
    s32 var_r4_2;

    if (M2C_FIELD(arg0, u8 *, 0) == 0) {
        MemClearWrapper(0x1720);
    }
    if (M2C_FIELD(arg0, s32 *, 0x78) == 0) {
        MemClearWrapper(0x1721);
    }
    var_r4_2 = 0;
    if (target_02245464(M2C_FIELD(arg0, s32 *, 0x78)) != 0) {
        var_r4_2 |= 1;
    }
    if (target_022454a8(M2C_FIELD(arg0, s32 *, 0x78)) != 0) {
        var_r4 = var_r4_2 | 4;
        if (target_022454d8(M2C_FIELD(arg0, s32 *, 0x78)) != 0) {
            var_r4 |= 2;
        }
    } else {
        var_r4 = var_r4_2 | 2;
    }
    if (target_02245598(M2C_FIELD(arg0, s32 *, 0x78)) == 0) {
        var_r4 |= 0x8000;
    }
    return var_r4;
}

s32 GetNetworkStatusFlags(s32 arg0) {
    s32 var_r4;
    u32 temp_r0;

    var_r4 = 0;
    if (arg0 == 0) {
        return 0;
    }
    if (target_02245434() != 0) {
        var_r4 |= 1;
    }
    if (target_02244e10(arg0) != 0) {
        var_r4 |= 2;
    }
    temp_r0 = target_02244edc(arg0);
    switch (temp_r0) {
    case 0:
        break;
    default:
        break;
    case 3:
        var_r4 |= 0x4000;
        
    case 2:
        var_r4 |= 0x2000;
        
    case 1:
        var_r4 |= 0x1000;
        break;
    }
    return var_r4;
}

void BeginWorkerUpdate(void *arg0) {
    if (IsTransferReadyToSend() == 0) {
        M2C_FIELD(arg0, s8 *, 0xFC7) = 1;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0xFD0) = 0;
    M2C_FIELD(arg0, s32 *, 0xFCC) = 0;
    M2C_FIELD(arg0, s8 *, 0xFDC) = 0;
    BeginPendingOperation(arg0);
    if (target_02216bbc(((void *)arg0) + 0xFD0) != 0) {
        return;
    }
    ClearPendingOperationFlag_02025678(arg0);
}

