/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sakeiReadOutputRecords target_020775b4
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 sakeiReadOutputRecords();

void main_02077d50_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 *temp_r2;
    void *temp_ip;

    temp_ip = M2C_FIELD(arg0, void **, 8);
    temp_r2 = M2C_FIELD(arg0, s32 **, 0xC);
    sakeiReadOutputRecords(arg0, ((void *)temp_r2) + 4, temp_r2, M2C_FIELD(temp_ip, s32 *, 8), M2C_FIELD(temp_ip, s32 *, 4));
}

void main_02077e28_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 *temp_r2;
    void *temp_ip;

    temp_ip = M2C_FIELD(arg0, void **, 8);
    temp_r2 = M2C_FIELD(arg0, s32 **, 0xC);
    sakeiReadOutputRecords(arg0, ((void *)temp_r2) + 4, temp_r2, M2C_FIELD(temp_ip, s32 *, 8), M2C_FIELD(temp_ip, s32 *, 4));
}

void main_02077f30_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 *temp_r2;
    void *temp_ip;

    temp_ip = M2C_FIELD(arg0, void **, 8);
    temp_r2 = M2C_FIELD(arg0, s32 **, 0xC);
    sakeiReadOutputRecords(arg0, ((void *)temp_r2) + 4, temp_r2, M2C_FIELD(temp_ip, s32 *, 0x10), M2C_FIELD(temp_ip, s32 *, 0xC));
}

