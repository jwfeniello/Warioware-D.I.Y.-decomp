/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCharacterDataFile main_0200897c_usa_m2c_abi_sweep_sp2p4_natural_s
#define FreeHeapLocked target_0200274c
#define FlushCopyGraphicsTiles target_020086d8
#define FindBlockCHARAndInit target_020884bc
#define RegisterGraphicsResourceData target_02095860
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK FreeHeapLocked();
M2C_UNK FlushCopyGraphicsTiles();
M2C_UNK FindBlockCHARAndInit();
M2C_UNK RegisterGraphicsResourceData();
u32 * LoadFile();
u32 * AllocWithFlags();

void LoadCharacterDataFile(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3, s32 arg4, u8 arg5) {
    void *sp0;
    u32 *temp_r0;
    u32 *var_r4;

    var_r4 = LoadFile(arg1, 0);
    if (arg5 != 0) {
        temp_r0 = AllocWithFlags((u32) *var_r4 >> 8, 0);
        RegisterGraphicsResourceData(var_r4, temp_r0);
        if (var_r4 != NULL) {
            FreeHeapLocked(var_r4);
        }
        var_r4 = temp_r0;
    }
    sp0 = NULL;
    FindBlockCHARAndInit(var_r4, &sp0);
    FlushCopyGraphicsTiles(arg0, M2C_FIELD(sp0, s32 *, 0x14) + arg3, arg2, arg4);
    if (var_r4 != NULL) {
        FreeHeapLocked(var_r4);
    }
}

