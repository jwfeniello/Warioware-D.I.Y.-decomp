
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_020a84b0();

void main_0205ac24_usa_m2c(void *arg0) {
    s32 temp_r0;

    temp_r0 = *M2C_FIELD(arg0, s32 **, 0);
    switch (temp_r0) {
    case 0:
        return;
    case 1:
        if (M2C_FIELD(arg0, s32 *, 8) != 0) {
            target_020a84b0();
        }
        M2C_FIELD(arg0, s32 *, 8) = 0;
        return;
    }
}

