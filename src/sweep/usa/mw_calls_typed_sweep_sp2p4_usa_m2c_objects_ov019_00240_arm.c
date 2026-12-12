/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionEditorListAndPanel ov019_02203a20_usa_m2c_objects_sweep_sp2p4_args
#define PositionEditorPanel_022041c0 target_022041c0
#define PositionEditorList target_02203818
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK PositionEditorPanel_022041c0();
extern M2C_UNK target_020bfc00;
void PositionEditorList();

void PositionEditorListAndPanel(void *arg0) {
    PositionEditorList();
    PositionEditorPanel_022041c0(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

