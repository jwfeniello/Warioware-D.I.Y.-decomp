/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayTwoLineSceneMessage ov011_021e14fc_usa_DisplayTwoLineSceneMessage
#define SetControlVisibility target_0200ea20
#define strcpy target_020ab428
#define GetUtf8SequenceLength target_020011ec
#define BuildTextGlyphs target_020123a0
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "wwdiy/staff_roll.h"
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
char *GetMessageString(u8 *, int), *strcpy(char *, const char *);
int GetUtf8SequenceLength(const char *);
void SetControlVisibility(StaffCaption *, int),
    BuildTextGlyphs(StaffCaption *, int, int, int, int, int, int, int, int, char *, int,
                    u8 *, int, int, int);
}

/* Shows message `id` on the board: the text up to a line break in the
 * first caption and the rest in the second. One line is centred at
 * (STAFF_CAPTION_X, STAFF_CAPTION_Y) and the second caption hidden; two
 * lines go above and below it. captionShown records which are shown
 * (SetSceneViewModeControls restores them after the pause). */
extern "C" void DisplayTwoLineSceneMessage(StaffRoll *scene, int id) {
  char first[256], second[256];
  char *text = GetMessageString(gMessageBank, id);
  strcpy(first, text);
  second[0] = 0;
  int pos = 0;
  for (;;) {
    if (!*text)
      break;
    if (*text == '\n') {
      first[pos] = 0;
      strcpy(second, text + 1);
    }
    pos += GetUtf8SequenceLength(text);
    text += GetUtf8SequenceLength(text);
  }
  BuildTextGlyphs(&scene->captions[0], scene->sprites.palette, 0, 50, 6, 0, 32, 16, 16,
                  first, 0, scene->font, 12, 2, 2);
  SetControlVisibility(&scene->captions[0], 1);
  scene->captionShown[0] = 1;
  if (!second[0]) {
    scene->captions[0].x = STAFF_CAPTION_X;
    scene->captions[0].y = STAFF_CAPTION_Y;
    SetControlVisibility(&scene->captions[1], 0);
    scene->captionShown[1] = 0;
  } else {
    scene->captions[0].x = STAFF_CAPTION_X;
    scene->captions[0].y = STAFF_CAPTION_FIRST_Y;
    BuildTextGlyphs(&scene->captions[1], scene->sprites.palette, 0, 70, 6, 0, 32, 16, 16,
                    second, 0, scene->font, 12, 2, 2);
    scene->captions[1].x = STAFF_CAPTION_X;
    scene->captions[1].y = STAFF_CAPTION_SECOND_Y;
    SetControlVisibility(&scene->captions[1], 1);
    scene->captionShown[1] = 1;
  }
}
