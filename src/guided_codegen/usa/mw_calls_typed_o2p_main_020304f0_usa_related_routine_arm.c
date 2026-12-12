/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitBothTrackEntries main_020304f0_usa_related_routine
#define InitTrackEntries target_0202e688
#define ClampInt_0203e654 target_0203e654
#define HandleTouchDragCallback target_02040520
#define _s32_div_f target_020b3f68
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


 InitTrackEntries();
 ClampInt_0203e654();
s32 HandleTouchDragCallback();
s32 _s32_div_f();

void InitBothTrackEntries(s32 arg0) {
    s32 var_r6;

    var_r6 = 0;
    do {
        InitTrackEntries((var_r6 * 0x114) + ((s32)((u8*)arg0+0xb95a)+7));
        var_r6 += 1;
    } while (var_r6 < 2);
}
