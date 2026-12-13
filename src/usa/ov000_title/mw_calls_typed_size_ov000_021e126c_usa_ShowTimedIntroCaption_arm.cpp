/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowOpeningCaption ov000_021e126c_usa_ShowTimedIntroCaption
#define gMessageBank target_021a2760
#define BuildTextGlyphs target_020123a0
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
void BuildTextGlyphs(TitleCaption *, int, int, int, int, int, int, int, int, u8 *, int,
                     u8 *, int, int, int),
    SetControlVisibility(TitleCaption *, int);
u8 *GetMessageString(u8 *, int);
}

/* Shows caption `number` once the step has run longer than `time` (whole
 * ticks), unless a caption with that number or a higher one is shown:
 * builds the text of message number - 1 into the first caption with the
 * captions' font, and for TITLE_CAPTION_LABS also "Crygor" into the
 * second ("Crygor Labs"). */
extern "C" void ShowOpeningCaption(TitleScreen *title, int number,
                                      int time) {
  int elapsed = title->sequence.time >> 12;
  int shown = title->caption;
  if ((shown < number) && (elapsed > time)) {
    BuildTextGlyphs(&title->captions[0], title->sprites[0].palette, 0, 43, 6, 0, 16, 16, 16,
                    GetMessageString(gMessageBank, TITLE_MESSAGE(number - 1)), 0,
                    title->font, 12, 2, 2);
    SetControlVisibility(&title->captions[0], 1);
    title->caption = number;
    if (number == TITLE_CAPTION_LABS) {
      BuildTextGlyphs(&title->captions[1], title->sprites[0].palette, 0, 50, 6, 0, 16, 16, 16,
                      GetMessageString(gMessageBank, TITLE_MESSAGE(TITLE_MESSAGE_CRYGOR)), 0,
                      title->font, 12, 2, 2);
      SetControlVisibility(&title->captions[1], 1);
    }
  }
}
