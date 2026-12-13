/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferSessionCheckState ov005_021effe0_usa_compiler_settings
#define RefreshTransferRecordList target_021f43c0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern void *target_021a2b90;
void RefreshTransferRecordList();

void UpdateTransferSessionCheckState(void *arg0) {
    s32 temp_r1;
    s32 temp_r3_2;
    s32 var_ip;
    void *temp_r3;

    var_ip = 0;
    temp_r1 = M2C_FIELD(target_021a2b90, s32 *, 0xF64);
    temp_r3 = target_021a2b90 + 0xF64;
    switch (temp_r1) {
    case 2:
        var_ip = (M2C_FIELD(temp_r3, s32 *, 0x30) * 0x30) + (s32) (temp_r3 + 0x14B64);
        break;
    case 0:
        var_ip = (s32) (temp_r3 + 0x7C54);
        break;
    case 1:
        var_ip = (s32) (temp_r3 + 0xE948);
        break;
    }
    if (var_ip == 0) {
        return;
    }
    temp_r3_2 = M2C_FIELD(temp_r3, s32 *, 0x24);
    if (temp_r3_2 < 0) {
        return;
    }
    *(u8 *)((u8 *)var_ip + temp_r3_2) = 2;
    RefreshTransferRecordList(arg0, -1);
    M2C_FIELD(arg0, s8 *, 0x25DC) = 1;
}
