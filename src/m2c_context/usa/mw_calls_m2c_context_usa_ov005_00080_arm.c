/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetFlagAndRefresh_021e5b18 ov005_021e5b18_usa_context
#define CloseTransferPromptAndTransition target_021e5c08
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CloseTransferPromptAndTransition();

void SetFlagAndRefresh_021e5b18(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x25DE) = 1;
    CloseTransferPromptAndTransition(arg0);
}

