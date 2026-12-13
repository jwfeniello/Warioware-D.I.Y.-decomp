
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK target_022438d8();
M2C_UNK target_02244c28();
extern void *target_022557ac;

void ov030_0223d1b4_usa_calls(void) {
    target_02244c28(0, M2C_FIELD(target_022557ac, s32 *, 0x9C));
    target_022438d8(((void *)0x22557acu));
}

