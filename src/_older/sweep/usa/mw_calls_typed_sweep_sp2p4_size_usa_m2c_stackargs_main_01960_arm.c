/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdSelectMessage main_0204796c_usa_m2c_stackargs_sweep_sp2p4_natural_s
#define ResolveScriptVariableOperandS32 target_0204ce94
#define SelectMessageEntry target_02044bc4
#define ClearFlag4AndUpdate target_02044c94
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern u32 target_021cc99c;
s32 ResolveScriptVariableOperandS32(void **, s32 *, u32 *);
void SelectMessageEntry(void *, s32);
void ClearFlag4AndUpdate(void *);

u8 ScriptCmdSelectMessage(void *arg0) {
    s32 sp0;

    if (M2C_FIELD(arg0, void **, 0x11C) == NULL) {
        return 1U;
    }
    sp0 = 0;
    ResolveScriptVariableOperandS32((void **) arg0, &sp0, &target_021cc99c);
    if (sp0 != -1) {
        if (M2C_FIELD(arg0, u8 *, 0xD5) == 0) {
            M2C_FIELD(arg0, u8 *, 0xD5) = 1U;
            SelectMessageEntry(M2C_FIELD(arg0, void **, 0x11C), sp0);
        }
        if (((u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x11C), u8 *, 0x1400) << 0x1D) >> 0x1F) == 0) {
            return 0U;
        }
        goto block_8;
    }
    ClearFlag4AndUpdate(M2C_FIELD(arg0, void **, 0x11C));
block_8:
    M2C_FIELD(arg0, u8 *, 0xD5) = 0U;
    return 0U;
}

