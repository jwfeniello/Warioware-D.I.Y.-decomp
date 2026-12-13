/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdCloseSceneMeter main_0204bbd4_usa_m2c_tables_sweep_sp2p4_array5
#define ResolveScriptVariableOperandS32 target_0204ce94
#define DynamicCast target_020b6384
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK target_021e023c();
extern M2C_UNK target_020b83b8;
extern M2C_UNK target_020b83bc;
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c27b0;
extern u32 target_021cc99c;
s32 ResolveScriptVariableOperandS32();
void ** DynamicCast();

s32 ScriptCmdCloseSceneMeter(void **arg0) {
    s32 sp0;
    void **var_r0;

    sp0 = 0;
    ResolveScriptVariableOperandS32(arg0, &sp0, &target_021cc99c);
    var_r0 = M2C_FIELD(arg0, void ***, 8);
    if (var_r0 != NULL) {
        var_r0 = DynamicCast(var_r0, &target_020c0544, &target_020c27b0, -1);
    }
    if (var_r0 != NULL) {
        if ((sp0 >= 0) && (sp0 < 2)) {
            target_021e023c(var_r0, *(u32 *)((u8 *)&target_020b83b8 + ((sp0 * 8))), *(u32 *)((u8 *)&target_020b83bc + ((sp0 * 8))));
        } else {
            target_021e023c(var_r0, 0, 0);
        }
    }
    return 1;
}

