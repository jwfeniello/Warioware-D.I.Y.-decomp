/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMenuSubPage main_020411f4_usa_m2c_stackargs_sweep_sp2p4_natural
#define DrawMenuSubPageEntry target_02040e78
#define LayoutKeyboardTextControls target_020422a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void DrawMenuSubPageEntry(void *, void *, s32);
void LayoutKeyboardTextControls(void *, s32);

void OpenMenuSubPage(void *arg0, void *arg1, s32 arg2) {
    if (arg1 == NULL) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x1C5) = 0;
    if (M2C_FIELD(arg0, s32 *, 0x1C8) != 2) {
        LayoutKeyboardTextControls(arg0, 2);
    }
    DrawMenuSubPageEntry(arg0, arg1, arg2);
}

