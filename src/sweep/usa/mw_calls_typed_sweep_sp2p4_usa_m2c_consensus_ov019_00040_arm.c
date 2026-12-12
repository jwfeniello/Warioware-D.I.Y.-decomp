/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuRowsForCurrentMode ov019_021e62ac_usa_m2c_consensus_sweep_sp2p4_natural
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define DrawMenuRowMessages_021f7188 target_021f7188
#define LoadEditorModePanelTilemapA target_021f7d38
#define LoadEditorMenuRowsTilemap target_021f84ec
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshEditorSlotButtons target_021fccf0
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void DrawMenuRowMessages_021f6a54(void *);
void DrawMenuRowMessages_021f7188(void *);
void LoadEditorModePanelTilemapA(void *);
void LoadEditorMenuRowsTilemap(void *);
void RefreshObjectSlotEditButtons(void *);
void RefreshEditorSlotButtons(void *);

void DrawMenuRowsForCurrentMode(void *arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x2B730);
    switch (temp_r1) {
    case 0x1:
        DrawMenuRowMessages_021f6a54(arg0);
        LoadEditorModePanelTilemapA(arg0);
        RefreshObjectSlotEditButtons(arg0);
        break;
    case 0x40:
        DrawMenuRowMessages_021f7188(arg0);
        LoadEditorMenuRowsTilemap(arg0);
        RefreshEditorSlotButtons(arg0);
        break;
    }
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
}

