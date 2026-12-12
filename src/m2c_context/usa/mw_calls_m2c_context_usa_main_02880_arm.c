
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02073918();

void main_020743d8_usa_context(void *arg0, s8 *arg1) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x7D8);
    if (temp_r1 == 0) {
        target_02073918(arg1, 0);
    } else {
        target_02073918(arg1, temp_r1);
    }
    M2C_FIELD(arg0, s32 *, 0x7D8) = (s32) arg1;
}

