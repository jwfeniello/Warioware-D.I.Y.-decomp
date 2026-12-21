typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern unsigned int JumpObjectMotionToEnd();
extern void * GetDisplayChild();

/* Ends the animation of widget list `list` and of every control attached
 * to it (its count is the word at 0xCC of the list). The scene is not
 * used. */
void  FinishListAnimations(ShopScene *scene, int list)
{
  unsigned int i;
  void *child;

  JumpObjectMotionToEnd((void *)list);
  for ( i = 0; i < *(u32 *)(list + 0xCC); ++i )
  {
    child = GetDisplayChild((void *)list, i);
    JumpObjectMotionToEnd(child);
  }
}
