/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateEditorPanelForMode ov019_02205014_usa_m2c_objects_sweep_sp2p4_args
#define PositionEditorList target_02203818
#define SetControlPositionAndRefresh target_0200ef44
#define ShowEditorItemList target_022036f0
#define ConfigureEditorCursor target_02203a44
#define ActivateEditorPanel_02203c30 target_02203c30
#define ActivateEditorPanel_02203d00 target_02203d00
#define ActivateEditorPanel_02203dd0 target_02203dd0
#define ActivateEditorPanel_02203ea0 target_02203ea0
#define PositionEditorSelectionList target_02203fc4
#define PositionEditorPanel_022041c0 target_022041c0
#define RestoreEditorModeControls target_022051d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK SetControlPositionAndRefresh();
M2C_UNK ShowEditorItemList();
M2C_UNK PositionEditorList();
M2C_UNK ConfigureEditorCursor();
extern M2C_UNK target_020bfc00;
extern s32 ActivateEditorPanel_02203c30();
extern s32 ActivateEditorPanel_02203d00();
extern s32 ActivateEditorPanel_02203dd0();
extern s32 ActivateEditorPanel_02203ea0();
extern s32 PositionEditorSelectionList();
extern s32 PositionEditorPanel_022041c0();
void RestoreEditorModeControls();

void ActivateEditorPanelForMode(void *arg0) {
    u32 temp_r0;

    SetControlPositionAndRefresh(arg0 + 0xEC00, 0, 0x93);
    temp_r0 = M2C_FIELD(arg0, u32 *, 0x2B730);
    switch (temp_r0) {
    default:
        break;
    case 0x0:
        ShowEditorItemList(arg0);
        break;
    case 0x1:
    case 0x2:
        PositionEditorList(arg0);
        PositionEditorPanel_022041c0(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
        break;
    case 0x8:
    case 0x9:
    case 0xB:
    case 0x16:
    case 0x22:
    case 0x24:
    case 0x26:
    case 0x2C:
    case 0x2D:
    case 0x2F:
    case 0x33:
    case 0x34:
    case 0x36:
        ConfigureEditorCursor(arg0);
        break;
    case 0x3:
    case 0x4:
    case 0x1A:
    case 0x3A:
    case 0x3B:
        ActivateEditorPanel_02203dd0(arg0);
        break;
    case 0x5:
    case 0x6:
    case 0x7:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x19:
    case 0x1B:
    case 0x1E:
    case 0x20:
    case 0x21:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x32:
    case 0x39:
    case 0x3C:
    case 0x3D:
    case 0x3E:
        PositionEditorList(arg0);
        break;
    case 0x40:
        PositionEditorSelectionList(arg0);
        break;
    case 0x27:
    case 0x28:
    case 0x37:
        ActivateEditorPanel_02203c30(arg0);
        break;
    case 0x18:
    case 0x38:
    case 0x43:
        ActivateEditorPanel_02203d00(arg0);
        break;
    case 0x1F:
    case 0x25:
    case 0x31:
        ActivateEditorPanel_02203ea0(arg0);
        break;
    }
    RestoreEditorModeControls(arg0);
}

