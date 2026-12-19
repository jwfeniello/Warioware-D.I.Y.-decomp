/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiProcessIncomingFileData target_0205cc78
#define current_time target_02050664
#define gsifree target_0205122c
#define ghiAppendDataToBuffer target_02056f1c
#define ghiDecryptReceivedData target_0205756c
#define ghiDoReceive target_020576ac
#define gsimalloc target_020511fc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK gsifree();
extern s32 ghiProcessIncomingFileData();
s32 current_time();
s32 ghiAppendDataToBuffer();
s32 ghiDecryptReceivedData();
s32 ghiDoReceive();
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

    temp_r7 = current_time();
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
        temp_r0_2 = ghiDoReceive(arg0, temp_r0, &sp0);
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
                if (ghiAppendDataToBuffer(arg0 + 0xC0, temp_r0, sp0) != 0) {
                    M2C_FIELD(arg0, s32 *, 0xA8) = (s32) M2C_FIELD(arg0, s32 *, 0xAC);
                    if (ghiDecryptReceivedData(arg0) == 0) {
                        M2C_FIELD(arg0, s32 *, 0x120) = 1;
                        M2C_FIELD(arg0, s32 *, 0x3C) = 0x11;
                    } else {
                        temp_r3 = M2C_FIELD(arg0, s32 *, 0xAC);
                        temp_r2 = M2C_FIELD(arg0, s32 *, 0xA8) - temp_r3;
                        if (temp_r2 != 0) {
                            if (ghiProcessIncomingFileData(arg0, M2C_FIELD(arg0, s32 *, 0xA0) + temp_r3, temp_r2) != 0) {
                                goto block_20;
                            }
                        } else {
                            goto block_20;
                        }
                    }
                }
            } else if (ghiProcessIncomingFileData(arg0, temp_r0, (s32) sp0) != 0) {
block_20:
                var_r8 = current_time() - temp_r7;
                goto loop_21;
            }
            break;
        }
    }
    gsifree(temp_r0);
}
