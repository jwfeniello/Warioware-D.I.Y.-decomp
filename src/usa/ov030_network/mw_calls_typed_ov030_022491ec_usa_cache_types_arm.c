
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK target_0224a734();
extern M2C_UNK target_02256694;
s32 target_0224a708();

M2C_UNK * ov030_022491ec_usa_cache_types(M2C_UNK *arg0) {
    unsigned char *temp_r0;
    s32 temp_r0_2;

    temp_r0_2 = target_0224a708();
    temp_r0 = M2C_FIELD(&target_02256694, M2C_UNK *(**)(s32, M2C_UNK), 0xC)(temp_r0_2 + 1, 4);
    if (temp_r0 != NULL) {
        target_0224a734(temp_r0, arg0, temp_r0_2);
        *(temp_r0 + temp_r0_2) = 0;
    }
    return temp_r0;
}
