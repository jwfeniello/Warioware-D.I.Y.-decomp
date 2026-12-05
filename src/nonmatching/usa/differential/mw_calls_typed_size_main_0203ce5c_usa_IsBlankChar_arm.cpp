typedef unsigned char u8;
typedef int s32;

extern "C" s32 main_0203ce5c_usa_IsBlankChar(void *obj, u8 *c)
{
    if (c[0] == 0 && c[1] == 0 && c[2] == 0) {
        return 1;
    }
    if (c[0] == 0x20 && c[1] == 0 && c[2] == 0) {
        return 1;
    }
    if (c[0] == 0xe3 && c[1] == 0x80 && c[2] == 0x80) {
        return 1;
    }
    return 0;
}
