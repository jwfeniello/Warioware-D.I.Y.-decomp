/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTrackSelectionControls ov018_021ea1b8_usa_context
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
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


 UpdateNoteSelectionHighlight_021eaf3c();

void ShowTrackSelectionControls(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x2BF18) == -1) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x2B762) = 1;
    M2C_FIELD(arg0, u8 *, 0x3FD8) = (u8) (M2C_FIELD(arg0, u8 *, 0x3FD8) & ~1);
    M2C_FIELD(arg0, u8 *, 0x4148) = (u8) ((M2C_FIELD(arg0, u8 *, 0x4148) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x42B8) = (u8) ((M2C_FIELD(arg0, u8 *, 0x42B8) & ~1) | 1);
    UpdateNoteSelectionHighlight_021eaf3c(arg0);
}

