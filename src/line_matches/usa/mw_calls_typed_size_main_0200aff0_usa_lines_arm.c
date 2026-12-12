/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneCharResource main_0200aff0_usa_lines
#define FreeHeapLocked target_0200274c
#define NNS_G2dLoadImage1DMapping target_02089710
#define FindBlockCHARAndInit target_020884bc
#define InitThreeSlotsInvalid target_020896ec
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
M2C_UNK FindBlockCHARAndInit();
M2C_UNK InitThreeSlotsInvalid();
M2C_UNK NNS_G2dLoadImage1DMapping();
M2C_UNK RegisterGraphicsResourceData();
u32 * LoadFile();
u32 * AllocWithFlags();

void LoadSceneCharResource(s32 arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    struct { u8 bytes[36]; } sp4;
    void *sp0;
    u32 *var_r6;
    s32 temp_r2;
    u32 *temp_r0;

    var_r6 = LoadFile(arg1, 0);
    if (arg3 != 0) {
        temp_r0 = AllocWithFlags((u32) *var_r6 >> 8, 0);
        RegisterGraphicsResourceData(var_r6, temp_r0);
        if (var_r6 != NULL) {
            FreeHeapLocked(var_r6);
        }
        var_r6 = temp_r0;
    }
    sp0 = NULL;
    FindBlockCHARAndInit(var_r6, &sp0);
    InitThreeSlotsInvalid(&sp4);
    temp_r2 = M2C_FIELD(sp0, s32 *, 8);
    if ((temp_r2 >= 0x10) && (temp_r2 <= 0x200010)) {
        if (arg0 & 0x10) {
            NNS_G2dLoadImage1DMapping(sp0, arg2, 1, &sp4);
        }
        if (arg0 & 0x20) {
            NNS_G2dLoadImage1DMapping(sp0, arg2, 2, &sp4);
        }
    }
    if (var_r6 != NULL) {
        FreeHeapLocked(var_r6);
    }
}

