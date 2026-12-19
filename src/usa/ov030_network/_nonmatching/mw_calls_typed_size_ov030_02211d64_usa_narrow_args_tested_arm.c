/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Http_AllocBuffer ov030_02211d64_usa_narrow_args
#define str_ALLOC_buf_buffer target_0224f5f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_func_ov030_02211d64_arg0 {
    u8 padding_0[4112];
    u32 field_1010;
};
extern M2C_UNK str_ALLOC_buf_buffer;

s32 DWCi_Http_AllocBuffer(struct Data_func_ov030_02211d64_arg0 *arg0, s8 *arg1, s32 arg2) {
    s32 temp_r0;

    if (arg2 == 0) {
        return 0;
    }
    temp_r0 = ((s32 (*)(M2C_UNK *, s32)) arg0->field_1010)(&str_ALLOC_buf_buffer, arg2);
    M2C_FIELD(arg1, s32 *, 0) = temp_r0;
    if (temp_r0 == 0) {
        return 0;
    }
    M2C_FIELD(arg1, s32 *, 4) = temp_r0;
    M2C_FIELD(arg1, s32 *, 0xC) = arg2;
    M2C_FIELD(arg1, s32 *, 8) = (s32) (M2C_FIELD(arg1, s32 *, 0) + arg2);
    return 1;
}

