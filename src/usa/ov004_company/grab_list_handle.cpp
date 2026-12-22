typedef unsigned char u8;
#include "wwdiy/company.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
extern u8 gTouchInput[];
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
