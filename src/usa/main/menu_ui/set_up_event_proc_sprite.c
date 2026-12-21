#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 LoadCanvasCharFile();
extern s32 SetRomDirectory();
/* The event processor's files: a resource pair and the characters of
 * its image. */
extern u8 str_Menu_Misc_020c28ac[];
extern u8 str_Hand_NCGR[];
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();
extern void AddDisplayChild();
extern void SetSpriteAnimParams();

/* Sets up the event processor's sprite, when sprite files are given: it
 * shows `animation`, hidden, at screen point (EVENT_PROC_SPRITE_X, _Y)
 * (its position is relative to the processor's). Then loads the
 * processor's image and attaches the sprite. */
void SetUpEventProcSprite(EventProc *proc, int palette, int characters, int firstTile, short animation)
{
  short y;
  if ((palette != 0) && (characters != 0))
  {
    SetSpriteAnimParams(&proc->sprite, palette, characters, firstTile);
    y = proc->list.y;
    proc->sprite.sprite.x = EVENT_PROC_SPRITE_X - proc->list.x;
    proc->sprite.sprite.y = EVENT_PROC_SPRITE_Y - y;
    SetSpriteAnimationIndex(proc->sprite.sprite.image, animation);
    proc->sprite.sprite.receiver = proc;
    SetControlVisibility(&proc->sprite, 0);
  }
  SetRomDirectory((u32) str_Menu_Misc_020c28ac);
  LoadCanvasCharFile(&proc->image, (u32) str_Hand_NCGR, 0, 0);
  AddDisplayChild(proc, &proc->sprite);
  return;
}
