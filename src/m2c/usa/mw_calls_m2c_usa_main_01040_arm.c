/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkConnectionStateDone main_02023a14_usa_m2c
#define QueueStateReset main_020234d8_usa_m2c
#define ResetStateFlags main_02024468_usa_m2c
#define GetActiveTransferHandle main_0202364c_usa_m2c
#define SetPendingConnectionOp main_020239a8_usa_m2c
#define GetPendingNegatedValue main_02023664_usa_m2c
#define ValidateAndQueueStateTransition main_02022e68_usa_m2c
#define QueueStateTransitionIfIdle main_02022ec4_usa_m2c
#define SetConnectionState main_020239dc_usa_m2c
#define MemClearWrapper target_02020b8c
#define IsTransferIdleState target_02022f04
#define QueueStateTransition target_02023130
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


 MemClearWrapper();
 QueueStateTransition();
 target_022171ec();
s32 IsTransferIdleState();
s32 target_02215a14();

void MarkConnectionStateDone(u8 *arg0) {
    s32 var_r2;
    u32 temp_r1;

    if (M2C_FIELD(arg0, s32 *, 0xF84) == 0) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0xF8E) != 0) {
        return;
    }
    temp_r1 = M2C_FIELD(arg0, u32 *, 0xF98);
    var_r2 = 0;
    switch (temp_r1) {
    default:
        break;
    case 2:
        var_r2 = 1;
        break;
    case 4:
        var_r2 = 1;
        break;
    case 5:
        var_r2 = 1;
        break;
    case 3:
    case 6:
        if ((M2C_FIELD(arg0, u8 *, 0xF60) == 0) && (M2C_FIELD(arg0, s32 *, 0xF20) == 3) && (M2C_FIELD(arg0, s32 *, 0xF1C) == 0)) {
            var_r2 = 1;
        } else {
            var_r2 = 0;
        }
        break;
    case 7:
        var_r2 = 1;
        break;
    }
    if (var_r2 != 0) {
        M2C_FIELD(arg0, u8 *, 0xF8E) = 1U;
    }
}

void QueueStateReset(u8 *arg0, s32 arg1, s32 arg2) {
    if (M2C_FIELD(arg0, s32 *, 0xF78) != 0) {
        MemClearWrapper(0xEE4);
    }
    if ((arg2 != 3) && (arg2 != M2C_FIELD(arg0, s32 *, 0xF20))) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xF61) = 1;
    if (arg1 != 0) {
        M2C_FIELD(arg0, s8 *, 0xF62) = 1;
    }
}

void ResetStateFlags(void *arg0) {
    target_022171ec();
    M2C_FIELD(arg0, s8 *, 0xF69) = 0;
    M2C_FIELD(arg0, s8 *, 0xF68) = 0;
    M2C_FIELD(arg0, s8 *, 0xF6A) = 0;
}

s32 GetActiveTransferHandle(void *arg0) {
    s32 temp_r0;

    if (M2C_FIELD(arg0, u8 *, 0xF8E) != 0) {
        temp_r0 = M2C_FIELD(arg0, s32 *, 0xF84);
        if (temp_r0 != 0) {
            return temp_r0;
        }
    }
    return 0;
}

void SetPendingConnectionOp(u8 *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, s32 *, 0xF84) != 0) {
        MemClearWrapper(0x1110);
    }
    if (M2C_FIELD(arg0, s32 *, 0xF84) == 0) {
        M2C_FIELD(arg0, s32 *, 0xF84) = arg1;
    }
}

s32 GetPendingNegatedValue(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0xF8E) != 0) && (M2C_FIELD(arg0, s32 *, 0xF84) != 0)) {
        return 0 - M2C_FIELD(arg0, s32 *, 0xF94);
    }
    return 0;
}

void ValidateAndQueueStateTransition(u8 *arg0) {
    if (*arg0 == 0) {
        MemClearWrapper(0xC61);
    }
    if (IsTransferIdleState(arg0) == 0) {
        MemClearWrapper(0xC63);
    }
    if (IsTransferIdleState(arg0) == 0) {
        return;
    }
    QueueStateTransition(arg0, 1);
}

void QueueStateTransitionIfIdle(u8 *arg0) {
    if (*arg0 == 0) {
        MemClearWrapper(0xC6D);
    }
    if (IsTransferIdleState(arg0) != 0) {
        return;
    }
    QueueStateTransition(arg0, 0);
}

void SetConnectionState(u8 *arg0, s32 arg1) {
    if ((arg1 != 4) && (arg1 != 5)) {
        MemClearWrapper(0x1122);
    }
    if (target_02215a14(0) == 0) {
        M2C_FIELD(arg0, s32 *, 0xF88) = arg1;
    }
}

