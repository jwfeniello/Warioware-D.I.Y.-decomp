/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadExceptionActionEntry main_020b66c8_usa_recovered_locals
#define DecodeUnsignedNumber target_020b4a08
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Data_ReadExceptionActionEntry_arg1 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_ReadExceptionActionEntry_arg0 {
    u8 padding_0[104];
    u16 field_68;
    u8 field_6a;
    u8 field_6b;
    u8 field_6c;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

void * DecodeUnsignedNumber(u8 *, s32 *);

void ReadExceptionActionEntry(struct Data_ReadExceptionActionEntry_arg0 *arg0, struct Data_ReadExceptionActionEntry_arg1 *arg1) {
    u32 temp_r1;
    u8 var_r2;
    u8 var_r0;
    s32 temp_r4;
    u8 var_r2_2;
    u8 temp_r0;
    u8 *temp_r0_2;
    s32 temp_r5;

    temp_r1 = arg1->field_4;
    temp_r0 = VOL_FIELD(temp_r1, u8 *, 0);
    temp_r4 = temp_r0 & 0x40;
    if (temp_r4 != 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    arg0->field_6b = var_r2;
    if (temp_r0 & 0x20) {
        var_r2_2 = 1;
    } else {
        var_r2_2 = 0;
    }
    temp_r5 = temp_r0 & 0x80;
    arg0->field_6a = var_r2_2;
    if (temp_r5 != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    arg0->field_6c = var_r0;
    arg0->field_68 = VOL_FIELD(temp_r1, u8 *, 1) * 0x10;
    arg0->field_68 |= 0x4000;
    temp_r0_2 = DecodeUnsignedNumber(temp_r1 + 2, (s32 *) &arg0->padding_0[0x60]);
    if (temp_r4 != 0) {
        DecodeUnsignedNumber(temp_r0_2, (s32 *) &arg0->padding_0[0x64]);
    }
    if (temp_r4 != 0) {
        if (temp_r5 != 0) {
            VOL_FIELD(arg0, s32 *, 0x18) = (s32) VOL_FIELD(arg0, s32 *, 0x38);
        } else {
            VOL_FIELD(arg0, s32 *, 0x18) = (s32) VOL_FIELD(arg0, s32 *, 0x48);
        }
        return;
    }
    VOL_FIELD(arg0, s32 *, 0x18) = (s32) VOL_FIELD(arg0, s32 *, 0x14);
}
