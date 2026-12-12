/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetWidgetMotion_021e27dc ov016_021e27dc_usa_related_routine
#define gNoCallback target_020bfc00
#define DynamicCast target_020b6384
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern s32 target_020c0544;
extern s32 target_020c0570;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);

void ResetWidgetMotion_021e27dc(void *arg0, s32 *arg1) {
    s32 *item = arg1;
    if (item != NULL) {
        item = (s32 *)DynamicCast(item, &target_020c0544, &target_020c0570, -1);
    }
    if (item == NULL) {
        return;
    }
    M2C_FIELD(item, s32 *, 0xC8) = 48;
    M2C_FIELD(item, Copy2 *, 0xB4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0);
}
