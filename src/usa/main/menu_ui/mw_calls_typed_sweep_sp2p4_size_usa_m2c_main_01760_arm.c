/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearKeyboardText main_0203ca04_usa_m2c_sweep_sp2p4_natural_s
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void ClearKeyboardText(void *arg0) {
    s32 var_ip;
    s32 var_lr;
    void *temp_r1;

    var_ip = 0;
    M2C_FIELD(arg0, s32 *, 0xB4DC) = 0;
    do {
        var_lr = 0;
loop_2:
        temp_r1 = arg0 + (var_ip * 3) + var_lr;
        M2C_FIELD(temp_r1, s8 *, 0xB4E0) = 0;
        var_lr += 1;
        M2C_FIELD(temp_r1, s8 *, 0xB54C) = 0;
        if (var_lr < 3) {
            goto loop_2;
        }
        var_ip += 1;
    } while (var_ip < 0x24);
}

