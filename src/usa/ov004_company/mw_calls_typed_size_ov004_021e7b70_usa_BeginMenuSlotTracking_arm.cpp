/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GrabListHandle ov004_021e7b70_usa_BeginMenuSlotTracking
#define gTouchInput target_020c97d8
#define PlaySoundEffect target_02005ba4
#define ShowButtonStateAndPlaySound target_02037bd4
#define GetCurrentTouchY target_021e7c00
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gTouchInput[];
void PlaySoundEffect(u8 *, int), ShowButtonStateAndPlaySound(CompanyScene *, CompanySprite *, int, int, int);
/* The touch's y (from gTouchInput). */
short GetCurrentTouchY(u8 *);
}

/* listSprites[1]-[10]: the scroll handle and its pieces. */
#define HANDLE 1
#define HANDLE_LAST 10

/* The scroll handle grabbed (press of listSprites[1]-[8]): marks it
 * dragged, remembers the touch y and the handle's screen y, and sets the
 * handle's pieces to the bar animation. */
extern "C" void GrabListHandle(CompanyScene *s) {
  PlaySoundEffect(s->base.sounds[0], COMPANY_SOUND_GRAB);
  s->dragging = 1;
  s->dragTouchY = GetCurrentTouchY(gTouchInput);
  s->dragHandleY = s->listSprites[HANDLE].screenY;
  for (int i = HANDLE; i <= HANDLE_LAST; ++i)
    ShowButtonStateAndPlaySound(s, &s->listSprites[i], s->barAnimation, 1, 0);
}
