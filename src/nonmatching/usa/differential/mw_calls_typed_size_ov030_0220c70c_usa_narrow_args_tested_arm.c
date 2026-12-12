/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void * target_0220c9b8(s32);
void MemFill32_0209561c(u32, s32, u32);
void MemCopyAsm(void *, u32, u32);

void ov030_0220c70c_usa_narrow_args(u8 *arg0, void *arg1, u8 arg2) {
    s32 var_r2;
    u32 var_r2_2;
    u8 temp_r1;
    void *temp_r0;
    void *temp_r0_2;

    temp_r0 = target_0220c9b8(0x10);
    M2C_FIELD(temp_r0, u8 *, 0xD0C) = (u8) ((M2C_FIELD(temp_r0, u8 *, 0xD0C) & ~0xF) | 1);
    MemFill32_0209561c((u32) temp_r0, 0, 0xF0U);
    var_r2 = 0;
loop_1:
    temp_r1 = arg0[var_r2];
    if (temp_r1 != 0) {
        temp_r0_2 = temp_r0 + var_r2;
        var_r2 += 1;
        M2C_FIELD(temp_r0_2, u8 *, 0x40) = temp_r1;
        if (var_r2 < 0x20) {
            goto loop_1;
        }
    }
    if ((arg1 != NULL) && (arg2 != 0)) {
        if (arg2 == 1) {
            var_r2_2 = 5;
        } else if (arg2 == 2) {
            var_r2_2 = 0xD;
        } else {
            var_r2_2 = 0x10;
        }
        MemCopyAsm(arg1, (u32) (temp_r0 + 0x80), var_r2_2);
        M2C_FIELD(temp_r0, u8 *, 0xE6) = (u8) ((M2C_FIELD(temp_r0, u8 *, 0xE6) & ~3) | (arg2 & 3));
        return;
    }
    M2C_FIELD(temp_r0, u8 *, 0xE6) = (u8) (M2C_FIELD(temp_r0, u8 *, 0xE6) & ~3);
}

