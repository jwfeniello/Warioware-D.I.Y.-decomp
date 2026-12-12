/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecrementCurrentEditorCounter ov017_021e93ec_usa_m2c_arity_frames_sweep_sp2p4_natural_o2p
#define IncrementCurrentEditorCounter ov017_021e944c_usa_m2c_arity_frames_sweep_sp2p4_natural_o2p
#define ApplyGraphicsListSelection target_021e94ac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 ApplyGraphicsListSelection();

void DecrementCurrentEditorCounter(void *arg0, s32 arg1) {
    s16 temp_r2;

    temp_r2 = M2C_FIELD(arg0, s16 *, 0x2C62);
    switch (temp_r2) {
    case 6:
        M2C_FIELD(arg0, s32 *, 0x1DE10) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DE10) - 1);
        break;
    case 7:
        M2C_FIELD(arg0, s32 *, 0x1DE28) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DE28) - 1);
        break;
    default:
        M2C_FIELD(arg0, s32 *, 0x1DDF4) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DDF4) - 1);
        break;
    }
    ApplyGraphicsListSelection(arg0, (void *) arg1);
}

void IncrementCurrentEditorCounter(void *arg0, s32 arg1) {
    s16 temp_r2;

    temp_r2 = M2C_FIELD(arg0, s16 *, 0x2C62);
    switch (temp_r2) {
    case 6:
        M2C_FIELD(arg0, s32 *, 0x1DE10) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DE10) + 1);
        break;
    case 7:
        M2C_FIELD(arg0, s32 *, 0x1DE28) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DE28) + 1);
        break;
    default:
        M2C_FIELD(arg0, s32 *, 0x1DDF4) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DDF4) + 1);
        break;
    }
    ApplyGraphicsListSelection(arg0, (void *) arg1);
}

