
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define NULL 0

extern M2C_UNK target_020c41cc;
extern M2C_UNK target_021cca7c;
extern M2C_UNK target_021ccab8;
extern s32 target_021cca94;
extern u8 target_021ccaa4;
s32  target_0207a358_a3(s32, s32, s32);

static inline void* fieldAddress(const void *base, unsigned offset){return (void*)((const unsigned char*)base+offset); }

s32 * main_020503d0_usa_RecoveredRoutine_v0(void) {
    extern void target_0207ad40_a3366970971(s32, u8 *);
    (*(M2C_UNK **)fieldAddress((const void*)(&target_021cca7c),  0x18)) = &target_020c41cc;
    (*(M2C_UNK **)fieldAddress((const void*)(&target_021cca7c),  0x1C)) = &target_021cca7c;
    (*(s16 *)fieldAddress((const void*)(&target_021cca7c),  0x20)) = 2;
    (*(s16 *)fieldAddress((const void*)(&target_021cca7c),  0x22)) = 0;
    (*(M2C_UNK **)fieldAddress((const void*)(&target_021cca7c),  0x24)) = &target_021ccab8;
    (*(s32 *)fieldAddress((const void*)(&target_021cca7c),  0x28)) = 0;
    target_0207ad40_a3366970971(target_0207a358_a3((s32) &target_021cca7c, (s32) &target_021ccab8, 0), &target_021ccaa4);
    if ((*(s32 *)fieldAddress((const void*)(&target_021cca7c),  0x28)) == 0) {
        return NULL;
    }
    (*(u8 **)fieldAddress((const void*)(&target_021cca7c),  0x3C)) = &target_021ccaa4;
    (*(s16 *)fieldAddress((const void*)(&target_021cca7c),  0x22)) = 4;
    (*(s32 *)fieldAddress((const void*)(&target_021cca7c),  0x40)) = 0;
    return &target_021cca94;
}
