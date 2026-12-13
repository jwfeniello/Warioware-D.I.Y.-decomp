/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishPromptSprite main_0203a394_usa_callback_event
#define PlaySoundEffect target_02005ba4
#define gLid target_021a2b3c
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
/* The sprite ConstructPromptSprite (0x02039e10) builds (vtable 020c1844,
 * update UpdatePreviewPageWidget): a MenuSprite followed by its state,
 * 0 when idle. Its other fields (0x174, 0x188, 0x18C) are not used here. */
struct PromptSprite {
  MenuSprite sprite;
  int state;                      /* 0x170 */
};
struct Receiver {};
typedef void (Receiver::*Callback)(void *);
extern "C" void PlaySoundEffect(void *, int);
/* A main-binary global; this sets bit 2 of its byte 5. Meaning unknown. */
extern "C" u8 gLid[];
#define PROMPT_SPRITE_SOUND 89

/* Ends the sprite's current state: sets it to 0, calls its `done`
 * callback, plays sound 89 and sets bit 2 of byte 5 of the global at
 * 021a2b3c. UpdatePreviewPageWidget calls it when the byte at 0x188 is
 * set and the sprite's timer has reached 0x3C000 (60 in 20.12). */
extern "C" void FinishPromptSprite(PromptSprite *self) {
  self->state = 0;
  Receiver *receiver = (Receiver *)self->sprite.receiver;
  if (receiver && (*(Callback *)&self->sprite.done)) {
    (receiver->*(*(Callback *)&self->sprite.done))(self);
  }
  PlaySoundEffect(self->sprite.sound, PROMPT_SPRITE_SOUND);
  gLid[5] |= 4;
}
