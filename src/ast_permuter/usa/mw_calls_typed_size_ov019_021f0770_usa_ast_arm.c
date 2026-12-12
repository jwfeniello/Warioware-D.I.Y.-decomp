/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishEditorRectSelection ov019_021f0770_usa_ast
#define PlaySoundEffect target_02005ba4
#define SwapHalfwords_021f0844 target_021f0844
#define StopSoundHandle_02005be0 target_02005be0
#define StartEditorObjectMotionPreview target_021f908c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

void PlaySoundEffect(void *, int);
void StopSoundHandle_02005be0(void *, int);
void SwapHalfwords_021f0844(short *, short *);
void StartEditorObjectMotionPreview(MicrogameEditor *);

#define SOUND_AREA_MOVED 0x33
#define SOUND_AREA_DRAWN 0x30

/* Release handler of the stage where an area is drawn: when the touch was
 * held and an area is placed, orders its corners so that left <= right and
 * top <= bottom, restarts the motion preview (except in state 22), plays
 * sound 0x33 after a move or 0x30 after drawing, clears areaMoving and
 * stops the sound29E0 handle. */
void FinishEditorRectSelection(MicrogameEditor *editor, EditorControl *stage)
{
  /* Bit 6 is CONTROL_HELD, read with shifts (a bit-field read). */
  if ((((u32) (stage->touchState << 25)) >> 31) != 0 && editor->motionPreview != 0)
  {
    if (editor->areaLeft > editor->areaRight)
    {
      SwapHalfwords_021f0844(&editor->areaLeft, &editor->areaRight);
    }
    if (editor->areaTop > editor->areaBottom)
    {
      SwapHalfwords_021f0844(&editor->areaTop, &editor->areaBottom);
    }
    if (editor->state.current != 22)
    {
      StartEditorObjectMotionPreview(editor);
    }
    if (editor->areaMoving != 0)
    {
      PlaySoundEffect(editor->soundEffects, SOUND_AREA_MOVED);
    }
    else
    {
      PlaySoundEffect(editor->soundEffects, SOUND_AREA_DRAWN);
    }
    editor->areaMoving = 0;
    StopSoundHandle_02005be0(editor->sound29E0, 0);
  }
}
