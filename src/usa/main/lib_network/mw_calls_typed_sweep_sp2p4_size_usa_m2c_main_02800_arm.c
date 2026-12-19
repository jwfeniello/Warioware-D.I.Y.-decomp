/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define qr2_expire_ip_verify main_020722a8_usa_m2c_sweep_sp2p4_natural_s
#define current_time target_02050664
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

u32 current_time();

void qr2_expire_ip_verify(s32 arg0) {
    s32 var_r4;
    u32 temp_r0;
    void *temp_r3;

    var_r4 = 0;
    temp_r0 = current_time();
    do {
        temp_r3 = arg0 + (var_r4 * 0x10);
        if ((M2C_FIELD(temp_r3, s32 *, 0x118) != 0) && ((u32) (temp_r0 - M2C_FIELD(temp_r3, s32 *, 0x120)) > 0xFA0U)) {
            M2C_FIELD(temp_r3, s32 *, 0x118) = 0;
        }
        var_r4 += 1;
    } while (var_r4 < 0xC8);
}

