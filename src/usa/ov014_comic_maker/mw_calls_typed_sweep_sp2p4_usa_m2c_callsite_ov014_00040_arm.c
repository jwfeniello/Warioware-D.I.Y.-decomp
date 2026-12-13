/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelPromptWindow target_020387d4
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;

extern M2C_UNK target_0219f010;
/* It takes only the scene. The retail code still has 0 and &data_0219f010
 * in r1 and r2 from the store before the call; passing them as arguments
 * gives the same register use. */
void target_021e1528_a3(ComicHome *home, s32, s32);
void CancelPromptWindow(void);

/* The saving window's `done` when saving before quitting
 * (COMIC_CB_SAVED_LEAVE, proposed FinishSaveAndLeave): closes the prompt
 * and leaves (LeaveComicHome). */
void ov014_021e1500_usa_m2c_callsite_sweep_sp2p4_natural(ComicHome *home) {
    CancelPromptWindow();
    *((s8 *)&target_0219f010 + COMIC_SYSTEM_BUSY) = 0;
    target_021e1528_a3(home, 0, (s32) &target_0219f010);
}
