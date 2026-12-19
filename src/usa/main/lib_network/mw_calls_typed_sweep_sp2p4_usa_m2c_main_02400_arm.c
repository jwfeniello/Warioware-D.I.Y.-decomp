/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiParseChunkSize main_0205cbfc_usa_m2c_sweep_sp2p4_byte
#define ghiAppendToChunkHeaderBuffer main_0205cc24_usa_m2c_sweep_sp2p4_byte
#define MemCopyBytes target_020a8c44
#define ghiParseChunkSize_data_020c47d4 target_020c47d4
#define STD_TSScanf target_020a67b8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemCopyBytes();
extern M2C_UNK ghiParseChunkSize_data_020c47d4;
s32 STD_TSScanf();

s32 ghiParseChunkSize(void *arg0) {
    s32 sp0;

    if (STD_TSScanf(((void *)arg0) + 0x138, &ghiParseChunkSize_data_020c47d4, &sp0) != 1) {
        return -1;
    }
    return sp0;
}

void ghiAppendToChunkHeaderBuffer(void *arg0, u8 *arg1, s32 arg2) {
    s32 temp_r0;
    s32 temp_r3;
    s32 var_r4;

    if (arg2 == 0) {
        return;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x144);
    if (temp_r3 >= 0xA) {
        return;
    }
    var_r4 = 0xA - temp_r3;
    if (var_r4 >= arg2) {
        var_r4 = arg2;
    }
    MemCopyBytes(((void *)arg0) + 0x138 + temp_r3, arg1, var_r4);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x144) + var_r4;
    M2C_FIELD(arg0, s32 *, 0x144) = temp_r0;
    M2C_FIELD((((void *)arg0) + temp_r0), s8 *, 0x138) = 0;
}

