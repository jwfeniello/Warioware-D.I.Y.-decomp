typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern int target_021a2c24;
extern u8 target_020c97d8[];
extern u32 target_021a59d4[];
}

extern "C" void main_02039d4c_usa_IncrementCounter(void *self, int index) {
    if (target_021a2c24 != 0)
        return;
    if (*(u32 *)(target_020c97d8 + 0x818) < 0x2a30) {
        u32 v = target_021a59d4[index];
        if (v < 0xffffffffu)
            target_021a59d4[index] = v + 1;
    }
}
