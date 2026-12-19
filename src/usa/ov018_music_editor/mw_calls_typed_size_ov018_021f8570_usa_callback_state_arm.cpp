/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetPromptMessageAndShow ov018_021f8570_usa_callback_state
#define ShowSongGeneratorIntro target_021f8ac0
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoIMenuBase target_020c165c
#define __dynamic_cast target_020b6384
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
/* The receiver of the panel's callbacks; MusicCallback holds a member
 * function pointer of this shape. */
struct Receiver {};
typedef void (Receiver::*Callback)(void *);
extern "C" u8 gTypeInfoCDisplayObject[], gTypeInfoIMenuBase[];
extern "C" u8 *__dynamic_cast(void *, void *, void *, int);
extern "C" void ShowSongGeneratorIntro(SongGeneratorPanel *);

/* Sets the prompt parameters of the song generator panel (promptE8,
 * promptE2 and the first message id), calls onStep on the parent and,
 * if the parent is of class 020c165c, stores the panel at its +0x154 and
 * shows the first prompt (ShowSongGeneratorIntro). */
extern "C" void SetPromptMessageAndShow(SongGeneratorPanel *panel, int promptE8, short promptE2,
                                        int messageBase) {
  panel->promptE8 = promptE8;
  panel->promptE2 = promptE2;
  panel->messageBase = messageBase;
  {
    Receiver *obj = (Receiver *)panel->parent;
    if (obj && (*(Callback *)&panel->onStep))
      (obj->*(*(Callback *)&panel->onStep))(panel);
  }
  u8 *p = (u8 *)panel->parent;
  if (p)
    p = __dynamic_cast(p, gTypeInfoCDisplayObject, gTypeInfoIMenuBase, -1);
  if (p) {
    *(void **)(p + 0x154) = panel;
    ShowSongGeneratorIntro(panel);
  }
}
