/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnableTransferPromptAndOpen ov005_021fdadc_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferPromptEnabled target_02201bec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_022055f8;
void RefreshTransferPanelEntrySprites();
void SetTransferPromptEnabled();

void EnableTransferPromptAndOpen(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s8 *, 0x25A1) = 1;
    SetTransferPromptEnabled(arg0, 1, 0);
    RefreshTransferPanelEntrySprites(arg0, arg1, M2C_FIELD(&target_022055f8, const Copy2 *, 0x0));
}

