
typedef int s32;
typedef unsigned char u8;

struct Data_func_ov030_0220e2f8_arg0 {
    u8 padding_0[3339];
    u8 field_d0b;
    u8 padding_d0c[5];
    u8 field_d11;
    u8 padding_d12[3];
    u8 field_d15;
};
u8 target_0220dae0(s32);

u8 ov030_0220e2f8_usa_recovered_types(struct Data_func_ov030_0220e2f8_arg0 *arg0) {
    u8 temp_r2;

    arg0->field_d15 = 0;
    temp_r2 = arg0->field_d0b;
    ((struct { unsigned char pad:4; unsigned char count:4; } *)&arg0->field_d0b)->count++;
    target_0220dae0(0);
    arg0->field_d11 = 1;
    return 3U;
}
