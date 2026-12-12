/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetCardCommandRegisters main_02094164_usa_m2c_composed
#define SetCardCommandWord target_0209393c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 SetCardCommandWord();
extern s32 target_021d48d8;

s32 SetCardCommandRegisters(u32 arg0) {
    switch (arg0) {
    case 0:
        return 0x02256900;
    case 2:
        if ((M2C_FIELD(&target_021d48d8, s32 *, 4) == 0) || (((s32) SetCardCommandWord() & 3) == 1)) {
            return 0;
        }
        return 0x023E0000;
    case 3:
        return 0x01FFE240;
    case 4:
        return 0x027E0080;
    case 5:
        return 0x027FF000;
    case 6:
        return 0x037F8000;
    default:
        return 0;
    }
}

