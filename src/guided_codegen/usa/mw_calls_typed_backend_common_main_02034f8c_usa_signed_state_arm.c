/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JumpToScriptRecord main_02034f8c_usa_signed_state
#define CopyRecord target_02034ca8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 * CopyRecord(s32 *, s32 *);

void JumpToScriptRecord(void *arg0, s32 arg1) {
    if (arg1 >= (s32) M2C_FIELD(arg0, s32 *, 0xD8)) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0xD4) = arg1;
    int num=arg1;
    CopyRecord(arg0 + 8, (s32 *) ((M2C_FIELD(arg0, s32 *, 0xD4) * 0x44) + M2C_FIELD(arg0, s32 *, 4)));
}
