/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunSceneLoopStep main_02004e3c_usa_m2c_sweep_sp2p4_natural_s
#define InitColorTableEntries main_02004f60_usa_m2c_sweep_sp2p4_byte_s
#define CopyHalfwordQuad target_02004fdc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CopyHalfwordQuad();
extern u16 target_020b7500;

void RunSceneLoopStep(void *arg0) {
    s32 temp_ip_2;
    s32 temp_ip_3;
    s32 var_r2;
    s32 var_r3;
    u16 temp_r1;
    void *temp_ip;
    void *temp_lr;

    temp_r1 = ((*(u16 *)0x04000130 | *(u16 *)0x027FFFA8) ^ 0x2FFF) & 0x2FFF;
    M2C_FIELD(arg0, s32 *, 4) = (s32) ((M2C_FIELD(arg0, s32 *, 0) ^ temp_r1) & temp_r1);
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (~temp_r1 & (M2C_FIELD(arg0, s32 *, 0) ^ temp_r1));
    M2C_FIELD(arg0, s32 *, 0) = (s32) temp_r1;
    var_r3 = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    var_r2 = 1;
    do {
        if ((M2C_FIELD(arg0, s32 *, 4) & var_r2) || !(M2C_FIELD(arg0, s32 *, 0) & var_r2)) {
            temp_ip = arg0 + (var_r3 * 4);
            M2C_FIELD(temp_ip, s32 *, 0x10) = 0;
            M2C_FIELD(temp_ip, s32 *, 0x40) = 0;
        }
        temp_lr = arg0 + (var_r3 * 4);
        temp_ip_2 = M2C_FIELD(temp_lr, s32 *, 0x10);
        if (temp_ip_2 != 0) {
            temp_ip_3 = temp_ip_2 - 1;
            M2C_FIELD(temp_lr, s32 *, 0x10) = temp_ip_3;
            if (temp_ip_3 == 0) {
                M2C_FIELD(temp_lr, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 0x74);
                M2C_FIELD(temp_lr, s32 *, 0x40) = (s32) (M2C_FIELD(temp_lr, s32 *, 0x40) + 1);
                M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) | var_r2);
            }
        } else if (M2C_FIELD(arg0, s32 *, 0) & var_r2) {
            M2C_FIELD(temp_lr, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 0x70);
            M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) | var_r2);
        }
        var_r3 += 1;
        var_r2 *= 2;
    } while (var_r3 < 0xC);
}

void * InitColorTableEntries(void *arg0) {
    s32 var_r6;

    M2C_FIELD(arg0, s32 *, 0) = -1;
    CopyHalfwordQuad(((void *)arg0) + 0x808, &target_020b7500);
    var_r6 = 0;
    do {
        CopyHalfwordQuad(((void *)arg0) + 8 + (var_r6 * 8), &target_020b7500);
        var_r6 += 1;
    } while (var_r6 < 0x100);
    M2C_FIELD(arg0, s8 *, 0x810) = 0;
    M2C_FIELD(arg0, s8 *, 0x811) = 0;
    M2C_FIELD(arg0, s8 *, 0x812) = 0;
    M2C_FIELD(arg0, s8 *, 0x813) = 0;
    M2C_FIELD(arg0, s32 *, 0x814) = 0;
    M2C_FIELD(arg0, s32 *, 0x818) = 0;
    M2C_FIELD(arg0, s32 *, 0x81C) = 0;
    M2C_FIELD(arg0, s32 *, 0x820) = 0;
    M2C_FIELD(arg0, s32 *, 0x824) = 0;
    M2C_FIELD(arg0, s32 *, 0x828) = 0;
    return arg0;
}

