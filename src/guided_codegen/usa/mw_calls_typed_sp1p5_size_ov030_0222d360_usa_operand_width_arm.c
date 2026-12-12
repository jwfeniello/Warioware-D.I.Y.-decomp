/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_0224e94e;
extern M2C_UNK target_0224e950;
extern s32 target_02242408();
extern s32 target_02242540();
extern s32 target_02242630();
extern s32 target_02242718();
extern void *target_022556c0;

void ov030_0222d360_usa_operand_width(void) {
    s32 temp_ip;
    s32 var_r4;

    if ((s32) M2C_FIELD(target_022556c0, s8 *, 0x63) <= 0xB) {
        var_r4 = 0x44;
    } else {
        var_r4 = 0x45;
    }
    target_02242718(0, var_r4, (void *) target_02242408(M2C_FIELD(target_022556c0, u32 *, 0x58), 0U));
    target_02242630((void *) M2C_FIELD(target_022556c0, u32 *, 0x58), -1, 2);
    temp_ip = M2C_FIELD(target_022556c0, s8 *, 0x63) * 4;
    target_02242540((void *) M2C_FIELD(target_022556c0, u32 *, 0x58), -1, (s32) *(u16 *)((u8 *)&target_0224e94e + temp_ip), (s32) *(u16 *)((u8 *)&target_0224e950 + temp_ip));
}
