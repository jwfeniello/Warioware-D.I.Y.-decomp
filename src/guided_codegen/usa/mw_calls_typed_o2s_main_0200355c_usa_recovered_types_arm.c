/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferCardData main_0200355c_usa_recovered_types
#define PollCardTransfer target_02003314_a2
#define WaitCardReadStatus target_02003274
#define PollOrStartCardRead target_020033c8_a1
#define WriteCardPages target_02002efc
#define SendCardCommand82 target_02003054_a2344212220
#define SendCardCommand85 target_020030a0_a2485757849
#define SendCardCommand84 target_020030e8_a2344212220
#define CheckCardTransferWithError target_02003418
#define PollCardTransferStep target_02003474
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020c94a8;
s32  target_02003314_a1(s32);
s32  PollCardTransfer(s32, s32);
s32  PollOrStartCardRead(s32);
s32 WriteCardPages(u32, s32 *, s32, s32);
s32 SendCardCommand82(s32);
s32 SendCardCommand85(s32, s32);
s32 SendCardCommand84(s32);
s32 WaitCardReadStatus(s32);
s32 target_02003314(void);
s32 CheckCardTransferWithError(u32);
s32 PollCardTransferStep(s32, s32, s32, s32);

s32 TransferCardData(s32 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    s32 *var_r9;
    s32 temp_r0;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r1_3;
    s32 temp_r1_4;
    s32 var_r5;
    s32 var_r6;
    u32 var_r8;

    var_r8 = arg2;
    var_r9 = arg0;
    if (PollCardTransferStep((s32) arg1, (s32) var_r8, arg3, 0x800) == 0) {
        return 0;
    }
    var_r5 = M2C_FIELD(&target_020c94a8, s32 *, 4) + arg1;
    if (PollOrStartCardRead(var_r5) == 0) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 0;
        return 0;
    }
    M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 0;
loop_5:
    temp_r1 = M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 0x10;
    M2C_FIELD(&target_020c94a8, s32 *, 0x38) = temp_r1;
    if (SendCardCommand85(M2C_FIELD(&target_020c94a8, s32 *, 0x44), temp_r1) == 0) {
        target_02003314();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x87;
        return 0;
    }
    if (WaitCardReadStatus(-1) == 0) {
        target_02003314();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x84;
        return 0;
    }
    if (!(M2C_FIELD(&target_020c94a8, s32 *, 0x30) & 0x10)) {
        temp_r0 = M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 1;
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = temp_r0;
        target_02003314_a1(temp_r0);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x8B;
        return 0;
    }
var_r6 = 3;
while (var_r6 != 0) {
    if (WriteCardPages((u32) var_r5, var_r9, arg3, M2C_FIELD(&target_020c94a8, s32 *, 0x44)) == 0) {
        target_02003314();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x89;
        return 0;
    }
    if (WaitCardReadStatus(-1) == 0) {
        temp_r1_2 = M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 1;
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = temp_r1_2;
        PollCardTransfer((s32) &target_020c94a8, temp_r1_2);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x84;
        return 0;
    }
    if (SendCardCommand82(M2C_FIELD(&target_020c94a8, s32 *, 0x44)) != 1) {
        target_02003314();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x8C;
        return 0;
    }
    if (WaitCardReadStatus(-1) == 0) {
        temp_r1_3 = M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 2;
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = temp_r1_3;
        PollCardTransfer((s32) &target_020c94a8, temp_r1_3);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x84;
        return 0;
    }
if (!(M2C_FIELD(&target_020c94a8, s32 *, 0x30) & 1)) break;
var_r6--;
}

    if (var_r6 == 0) {
        temp_r1_4 = M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 1;
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = temp_r1_4;
        PollCardTransfer((s32) &target_020c94a8, temp_r1_4);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x8C;
        return 0;
    }
    var_r8 -= 0x800;
    if (var_r8 != 0) {
        var_r5 += 0x800;
        if (!(var_r5 & 0x1FFFF) && (CheckCardTransferWithError((u32) var_r5) == 0)) {
            M2C_FIELD(&target_020c94a8, s32 *, 0x38) = (s32) (M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 1);
            return 0;
        }
        var_r9 = (void *)((u8 *)var_r9 + 0x800);
        goto loop_5;
    }
    if (SendCardCommand84(M2C_FIELD(&target_020c94a8, s32 *, 0x44)) == 0) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 0;
        PollCardTransfer((s32) &target_020c94a8, 0);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x88;
        return 0;
    }
    if (WaitCardReadStatus(-1) == 0) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 3;
        PollCardTransfer((s32) &target_020c94a8, 3);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x84;
        return 0;
    }
    if (M2C_FIELD(&target_020c94a8, s32 *, 0x30) & 0x10) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 1;
        PollCardTransfer((s32) &target_020c94a8, 1);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x88;
        return 0;
    }
    if (target_02003314() != 0) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = var_r5;
        return 1;
    }
    M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 2;
    PollCardTransfer((s32) &target_020c94a8, 2);
    M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x8E;
    return 0;
}
