/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiSendOrBufferStringLen main_02060ce8_usa_m2c_sweep_sp2p4_byte
#define gsUdpEngineSendMessage target_020549a0
#define gsUdpEngineGetPeerOutBufferFreeSpace target_02054da8
#define gpiAppendStringToBufferLen target_02060af8
#define ArrayLength target_0204f800
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 gsUdpEngineSendMessage();
 gpiAppendStringToBufferLen();
s32 ArrayLength();
u32 gsUdpEngineGetPeerOutBufferFreeSpace();

s32 gpiSendOrBufferStringLen(s32 **arg0, void *arg1, s8 *arg2, s32 arg3) {
    s32 *temp_r4;
    s32 temp_r0;
    s32 var_r5;
    s32 var_r6;
    u32 temp_r0_2;

    temp_r4 = *arg0;
    var_r6 = arg3;
    var_r5 = 0;
    if (var_r6 == 0) {
        return 0;
    }
    if (((M2C_FIELD(arg1, s32 *, 0x34) - M2C_FIELD(arg1, s32 *, 0x38)) == 0) && (ArrayLength(M2C_FIELD(arg1, s32 *, 0x3C)) == 0)) {
        if (var_r6 <= (s32) (gsUdpEngineGetPeerOutBufferFreeSpace(M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, u16 *, 0xC)) - 0x17)) {
            gsUdpEngineSendMessage(M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, u16 *, 0xC), ((void *)temp_r4) + 0x220, arg2, var_r6, 1);
            var_r5 = var_r6;
            var_r6 = 0;
        } else {
            temp_r0_2 = gsUdpEngineGetPeerOutBufferFreeSpace(M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, u16 *, 0xC));
            if (temp_r0_2 > 0x17U) {
                var_r5 = temp_r0_2 - 0x17;
                gsUdpEngineSendMessage(M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, u16 *, 0xC), ((void *)temp_r4) + 0x220, arg2, var_r5, 1);
                var_r6 -= var_r5;
            }
        }
    }
    if (var_r6 != 0) {
        temp_r0 = gpiAppendStringToBufferLen(arg0, ((void *)arg1) + 0x2C, &arg2[var_r5], var_r6);
        if (temp_r0 != 0) {
            return temp_r0;
        }
    }
    return 0;
}

