/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishRoundAndStartCursorTransition ov002_021e4fc8_usa_pair_parameter
#define StartClosingFade target_021e63c8_a3935904891
#define CancelPromptWindow target_020387d4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))

/* A callback copied as two words. */
typedef struct {
  u32 word[2];
} Copy2;
/* data_0219f010 + 0xD3: a flag of main that StartClosingFade also
 * clears (FocusSelectedMenuSlot sets it when data_021a2b68 is set). */
extern M2C_UNK target_0219f010;
extern M2C_UNK gShopSteps;
void CancelPromptWindow();

/* Done callback of the prompt sprite at 0x21B0C (step 58): hides the
 * prompt's controls, clears the flag at data_0219f010 + 0xD3 and starts
 * the closing transition into SaveAndReleaseScene (SHOP_STEP_RELEASE_B).
 * The table entry is read by byte offset, as the matched code was
 * compiled. */
void FinishRoundAndStartCursorTransition(ShopScene *scene) {
  extern void StartClosingFade(ShopScene *, Copy2, int);
  Copy2 step;

  CancelPromptWindow();
  M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
  step = M2C_FIELD(&gShopSteps, const Copy2 *, SHOP_STEP_RELEASE_B * 8);
  step.word[1] -= SCENE_CALLBACK_ADJUST;
  StartClosingFade(scene, step, 0);
}
