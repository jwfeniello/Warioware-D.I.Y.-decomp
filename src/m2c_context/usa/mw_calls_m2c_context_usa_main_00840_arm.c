/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkChannelPeerActive main_0201de24_usa_context
#define ResetChannelFlags main_0201ea30_usa_context
#define ClearChannelCounters target_0201ea74
#define GetChannelSlotState target_0201f214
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


 ClearChannelCounters();
extern s32 GetChannelSlotState();

void MarkChannelPeerActive(void *arg0, s32 arg1) {
    void *temp_r0;

    if (arg1 == 0) {
        return;
    }
    if (GetChannelSlotState((s32) arg0, (u32) arg1) == 0) {
        return;
    }
    temp_r0 = M2C_FIELD(arg0, void **, 0x1750);
    M2C_FIELD(temp_r0, u16 *, 0x1518) = (u16) (M2C_FIELD(temp_r0, u16 *, 0x1518) | (1 << arg1));
}

void ResetChannelFlags(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x1C90) = 0;
    M2C_FIELD(arg0, s8 *, 0x1C91) = 0;
    M2C_FIELD(arg0, s8 *, 0x1C92) = 0;
    ClearChannelCounters((s32) arg0);
}

