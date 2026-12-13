/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SubmitSpriteOamEntries main_0200a514_usa_SubmitSpriteOamEntries
#define NNS_G2dEntryOamManExOam target_020892c4
#define gOamManagers target_021a0ba8
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned char u8;
extern "C" void NNS_G2dEntryOamManExOam(OamManagerEx *, SpriteOam *, int);

/* Enters `count` OAM entries of a sprite image (BuildSpriteOamEntries'
 * output) in the extended OAM manager of the engine in `target`, last
 * entry first, at the image's priority, and adds them to the engine's
 * entry count. A hidden image (no cell or no sequence) enters nothing.
 * The manager is picked by a byte offset, as the retail code does. */
extern "C" void SubmitSpriteOamEntries(SpriteImage *image, unsigned target,
                                       SpriteOam *entries, int count) {
  int i;
  if (image->animations && image->sequence < 0)
    return;
  if (!image->animations && image->cell < 0)
    return;
  unsigned main = target & GRAPHICS_MAIN_ENGINE;
  unsigned offset = (main ? SCREEN_MAIN : SCREEN_SUB) * sizeof(OamManagerEx);
  i = count - 1;
  while (i >= 0) {
    NNS_G2dEntryOamManExOam((OamManagerEx *)((u8 *)gOamManagers + offset), entries + i,
                            image->priority);
    --i;
  }
  gOamEntryCounts[main ? SCREEN_MAIN : SCREEN_SUB] += count;
}
