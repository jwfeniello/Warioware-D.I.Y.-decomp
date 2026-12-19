/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiPeerAddOp main_02066b64_usa_m2c_abi_sweep_sp2p4_natural
#define ArrayLength target_0204f800
#define ArrayDeleteAt target_0204f97c
#define gpiSendServerBuddyMessage target_0205ffb4
#define DestructAndReturnSelf_020a8cb0 target_020a8cb0
#define gpiDestroyPeer target_02066350
#define gsimalloc target_020511fc
#define ArrayNew target_0204f760
#define gsiTimeInSec target_02050548
#define ArrayNth target_0204f808
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK ArrayDeleteAt();
M2C_UNK gpiSendServerBuddyMessage();
M2C_UNK DestructAndReturnSelf_020a8cb0();
extern s32 gpiDestroyPeer();
s32 * gsimalloc();
s32 ArrayNew();
s32 ArrayLength();
s32 gsiTimeInSec();
void * ArrayNth();
void target_0206656c();

void main_0206639c_usa_m2c_abi_sweep_sp2p4_natural(void **arg0, void *arg1) {
    s32 temp_r2;
    void *temp_r0;
    void *temp_r1;
    void *var_r0;
    void *var_r2;

    temp_r1 = *arg0;
    if (arg1 != NULL) {
        var_r2 = M2C_FIELD(temp_r1, void **, 0x5D4);
        if (var_r2 != NULL) {
            if (var_r2 == arg1) {
                M2C_FIELD(temp_r1, void **, 0x5D4) = (void *) M2C_FIELD(arg1, void **, 0x4C);
                goto block_11;
            }
            var_r0 = M2C_FIELD(var_r2, void **, 0x4C);
            if (var_r0 != arg1) {
loop_7:
                if (var_r0 == NULL) {
                    return;
                }
                var_r2 = var_r0;
                var_r0 = M2C_FIELD(var_r0, void **, 0x4C);
                if (var_r0 == arg1) {
                    goto block_10;
                }
                goto loop_7;
            }
block_10:
            M2C_FIELD(var_r2, void **, 0x4C) = (void *) M2C_FIELD(arg1, void **, 0x4C);
block_11:
            if (ArrayLength(M2C_FIELD(arg1, s32 *, 0x3C)) != 0) {
                do {
                    temp_r0 = ArrayNth(M2C_FIELD(arg1, s32 *, 0x3C), 0);
                    temp_r2 = M2C_FIELD(temp_r0, s32 *, 0x10);
                    if (temp_r2 < 0x64) {
                        gpiSendServerBuddyMessage(arg0, M2C_FIELD(arg1, s32 *, 0x10), temp_r2, M2C_FIELD(temp_r0, s32 *, 0) + M2C_FIELD(temp_r0, s32 *, 0x14));
                    }
                    ArrayDeleteAt(M2C_FIELD(arg1, s32 *, 0x3C), 0);
                } while (ArrayLength(M2C_FIELD(arg1, s32 *, 0x3C)) != 0);
            }
            gpiDestroyPeer(arg0, arg1);
        }
    }
}

s32 * main_02066588_usa_m2c_abi_sweep_sp2p4_natural(void **arg0, s32 arg1, s32 arg2) {
    s32 *temp_r0;
    void *temp_r5;

    temp_r5 = *arg0;
    temp_r0 = gsimalloc(0x50);
    if (temp_r0 == NULL) {
        return NULL;
    }
    DestructAndReturnSelf_020a8cb0(temp_r0, 0, 0x50);
    M2C_FIELD(temp_r0, s32 *, 0) = 0x64;
    M2C_FIELD(temp_r0, s32 *, 4) = arg2;
    M2C_FIELD(temp_r0, s32 *, 0x10) = arg1;
    M2C_FIELD(temp_r0, s32 *, 0x14) = (s32) (gsiTimeInSec(0) + 0x2710);
    M2C_FIELD(temp_r0, s32 **, 0x4C) = (s32 *) M2C_FIELD(temp_r5, s32 **, 0x5D4);
    M2C_FIELD(temp_r0, s32 *, 0x3C) = ArrayNew(0x18, 0, target_0206656c);
    M2C_FIELD(temp_r5, s32 **, 0x5D4) = temp_r0;
    M2C_FIELD(temp_r0, s32 *, 0x44) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x48) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x40) = 0;
    return temp_r0;
}

void gpiPeerAddOp(void *arg0, void *arg1) {
    void *temp_r2;
    void *temp_r3;

    if ((arg0 != NULL) && (arg1 != NULL)) {
        if (M2C_FIELD(arg0, void **, 0x40) == NULL) {
            M2C_FIELD(arg0, void **, 0x44) = arg1;
            M2C_FIELD(arg0, void **, 0x48) = arg1;
            M2C_FIELD(arg0, void **, 0x40) = arg1;
            return;
        }
        temp_r3 = M2C_FIELD(arg0, void **, 0x48);
        temp_r2 = M2C_FIELD(arg0, void **, 0x44);
        if (temp_r2 == temp_r3) {
            M2C_FIELD(temp_r2, void **, 0xC) = arg1;
            M2C_FIELD(arg0, void **, 0x48) = arg1;
            return;
        }
        M2C_FIELD(temp_r3, void **, 0xC) = arg1;
        M2C_FIELD(arg0, void **, 0x48) = arg1;
    }
}

