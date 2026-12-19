/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiPostXmlStateDoPosting main_0205afa8_usa_narrow_args
#define ghiAppendDataToBuffer target_02056f1c
#define ghiEncryptDataToBuffer target_0205701c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_func_02055200_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_02057304_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u32 field_10;
    u8 padding_14[12];
    u32 field_20;
};
struct Data_func_02057324_arg0 {
    u8 padding_0[76];
    u32 field_4c;
};
struct Data_func_02057848_arg0 {
    u8 padding_0[404];
    u32 field_194;
};
struct Data_ghiPostXmlStateDoPosting_arg1 {
    u8 padding_0[352];
    u32 field_160;
};
s32 target_020551f8(u32 *);
s32 target_02055200(struct Data_func_02055200_arg0 *);
s32 ghiAppendDataToBuffer(void *, M2C_UNK *, s32);
s32 ghiEncryptDataToBuffer(void *, M2C_UNK *, u32);
s32 target_02057324(struct Data_func_02057324_arg0 *);
s32 target_02057848(struct Data_func_02057848_arg0 *, s8 *, u32);
void target_02057304(struct Data_func_02057304_arg0 *);

#pragma always_inline on

s32 ghiPostXmlStateDoPosting(u32 *arg0, struct Data_ghiPostXmlStateDoPosting_arg1 *arg1) {
    s8 sp0[3];
    s8 *buf;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 var_r0;
    struct Data_func_02055200_arg0 *temp_r4;
    u32 temp_r0;
    u32 temp_r1;
    u32 var_r5;

    buf = sp0;
    temp_r4 = M2C_FIELD(*arg0, struct Data_func_02055200_arg0 **, 8);
    var_r5 = 0;
    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    if (M2C_FIELD(arg1->field_160, s32 *, 0x14) != 0) {
        var_r5 = 4 - target_02055200(temp_r4) % 4;
        if (var_r5 == 4) {
            var_r5 = 0;
        }
    }
    if (M2C_FIELD(arg1, s32 *, 0x194) == 0) {
        temp_r7 = target_020551f8((u32 *) temp_r4);
        if (target_02057848((struct Data_func_02057848_arg0 *) arg1, (s8 *) temp_r7, (u32) target_02055200(temp_r4)) == 0) {
            return 0;
        }
        return !!target_02057848((struct Data_func_02057848_arg0 *) arg1, sp0, var_r5);
    }
    temp_r7_2 = target_020551f8((u32 *) temp_r4);
    if ((ghiAppendDataToBuffer(&arg1->padding_0[0x78], (s32 *) temp_r7_2, target_02055200(temp_r4)) == 0) || (ghiAppendDataToBuffer(&arg1->padding_0[0x78], (s32 *) sp0, (s32) var_r5) == 0) || (ghiEncryptDataToBuffer(&arg1->padding_0[0x54], M2C_FIELD(arg1, s32 **, 0x7C), M2C_FIELD(arg1, u32 *, 0x84)) == 0)) {
        return 0;
    }
    target_02057304((struct Data_func_02057304_arg0 *) &arg1->padding_0[0x78]);
    if (target_02057324((struct Data_func_02057324_arg0 *) arg1) == 0) {
        return 0;
    }
    if (M2C_FIELD(arg1, s32 *, 0x64) == M2C_FIELD(arg1, s32 *, 0x60)) {
        target_02057304((struct Data_func_02057304_arg0 *) &arg1->padding_0[0x54]);
    }
    return 1;
}

