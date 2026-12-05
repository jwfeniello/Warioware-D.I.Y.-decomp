typedef unsigned char u8;
typedef int s32;

extern "C" s32 target_0203ce5c(u8 *obj, u8 *entry);

extern "C" s32 main_0203cc40_usa_Function(u8 *obj)
{
    s32 i;
    for (i = 0; i < *(s32 *)(obj + 0xb4d8); i++) {
        if (target_0203ce5c(obj, obj + 0xb4e0 + i * 3) != 0) {
            return 0;
        }
        for (s32 j = 0; j < 3; j++) {
            if (obj[0xb4e0 + i * 3 + j] != 0) {
                break;
            }
            if (j == 2) {
                return 0;
            }
        }
    }
    return 1;
}
