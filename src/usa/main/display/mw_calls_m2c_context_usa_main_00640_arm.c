/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetHelpText main_020176c4_usa_context
#define RestartHelpText target_02017330
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 RestartHelpText();

void SetHelpText(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, s32 *, 0x40) == arg1) {
        return;
    }
    RestartHelpText(arg0);
    M2C_FIELD(arg0, s32 *, 0x40) = arg1;
}

