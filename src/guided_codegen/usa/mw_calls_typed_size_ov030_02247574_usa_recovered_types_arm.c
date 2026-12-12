/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK (*target_022566b4)();
extern M2C_UNK target_0225624c;
extern M2C_UNK target_02256254;
void  target_022470a0_a2(s32, s32);
void target_02247498(void *);

void ov030_02247574_usa_recovered_types(void) {
    s32 var_r1;

    var_r1 = M2C_FIELD(&target_0225624c, s32 *, 4);
    if (M2C_FIELD(&target_0225624c, s32 *, 0) == var_r1) {
        return;
    }
    do {
        target_022470a0_a2(0, *(u32 *)((u8 *)&target_02256254 + ((var_r1 * 8))));
        target_02247498(M2C_FIELD(((u8 *)&target_02256254 + (M2C_FIELD(&target_0225624c, s32 *, 4) * 8)), void **, 4));
        var_r1 = (M2C_FIELD(&target_0225624c, s32 *, 4) + 1) & 7;
        M2C_FIELD(&target_0225624c, s32 *, 4) = var_r1;
    } while (M2C_FIELD(&target_0225624c, s32 *, 0) != var_r1);
}
