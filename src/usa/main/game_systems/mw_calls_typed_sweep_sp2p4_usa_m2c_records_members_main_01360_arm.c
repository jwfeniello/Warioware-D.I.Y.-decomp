/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define VerifySaveRecordChecksum main_0202d2dc_usa_m2c_records_members_sweep_sp2p4_natural
#define gSaveMagic target_020b7c80
#define strncmp target_020ab684
#define ByteChecksum target_0202d3e8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

struct Data_VerifySaveRecordChecksum_arg0 {
    u8 padding_0[166684];
    u32 field_28b1c;
};
struct Data_VerifySaveRecordChecksum_arg1 {
    u32 field_0;
    u8 padding_4[12];
    u32 field_10;
};
extern s32 gSaveMagic;
s32 strncmp(s8 *, M2C_UNK *, s32);
u32 ByteChecksum(u8 *, u32);

s32 VerifySaveRecordChecksum(struct Data_VerifySaveRecordChecksum_arg0 *arg0, struct Data_VerifySaveRecordChecksum_arg1 *arg1) {
    u32 temp_r1;
    u32 temp_r2;
    u32 temp_r5;

    if (strncmp((s8 *) &arg1->padding_4[4], &gSaveMagic, 8) != 0) {
        return 0;
    }
    temp_r5 = arg1->field_10;
    arg1->field_10 = 0;
    if (temp_r5 != ByteChecksum((u8 *) arg1, 0x3000U)) {
        return 0;
    }
    arg1->field_10 = temp_r5;
    temp_r2 = arg1->field_0;
    if (temp_r2 > (u32) arg0->field_28b1c) {
        arg0->field_28b1c = temp_r2;
    }
    temp_r1 = arg1->field_0;
    if (temp_r1 < 0xEU) {
        return 0;
    }
    arg0->field_28b1c = temp_r1;
    return 1;
}

