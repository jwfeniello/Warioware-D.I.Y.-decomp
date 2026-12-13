/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32 target_02095568
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemFill32();
extern s32 target_022438b4();
extern void *target_0225580c;
s32 target_02242854();
s32 target_02244b80();
void target_0224432c();

void ov030_02244290_usa_m2c_sweep_sp2p4_natural_s(void) {
    s32 temp_r0_2;
    s32 var_r5;
    s32 var_r6;
    void *temp_r0;
    void *temp_r1;

    temp_r0 = target_022438b4(0x80C, 4);
    target_0225580c = temp_r0;
    MemFill32(0x200, temp_r0, 0x800);
    var_r5 = 0;
    var_r6 = 0;
    do {
        temp_r0_2 = target_02242854(0x40, target_0225580c + var_r6, 8);
        var_r6 += 0x400;
        temp_r1 = target_0225580c + (var_r5 * 4);
        var_r5 += 1;
        M2C_FIELD(temp_r1, s32 *, 0x800) = temp_r0_2;
    } while (var_r5 < 2);
    M2C_FIELD(target_0225580c, s32 *, 0x808) = target_02244b80(1, target_0224432c, 0, 0xC8);
}

