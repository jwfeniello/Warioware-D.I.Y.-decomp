/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishListAnimations ov002_021ea6d4_usa_typed
#define SeekControlAnimationToEnd target_0200e360
#define GetEntryAt target_0201168c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern unsigned int SeekControlAnimationToEnd();
extern void * GetEntryAt();

/* Ends the animation of widget list `list` and of every control attached
 * to it (its count is the word at 0xCC of the list). The scene is not
 * used. */
void  FinishListAnimations(ShopScene *scene, int list)
{
  unsigned int i;
  void *child;

  SeekControlAnimationToEnd((void *)list);
  for ( i = 0; i < *(u32 *)(list + 0xCC); ++i )
  {
    child = GetEntryAt((void *)list, i);
    SeekControlAnimationToEnd(child);
  }
}
