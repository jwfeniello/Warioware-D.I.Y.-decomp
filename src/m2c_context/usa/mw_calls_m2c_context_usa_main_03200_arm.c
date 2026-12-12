/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02093600();
extern M2C_UNK target_021d4680;

void main_0207febc_usa_context(u32 arg0) {
    if (arg0 >= 0x20U) {
        return;
    }
    target_02093600(M2C_FIELD(&target_021d4680, s32 *, 4), (s32) arg0);
}

