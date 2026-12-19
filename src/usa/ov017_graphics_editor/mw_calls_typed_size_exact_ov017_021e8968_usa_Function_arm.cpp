/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleGraphicsToolOptionButton ov017_021e8968_usa_Function
#define PushMotionKeyframe target_0200d78c
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define __dynamic_cast target_020b6384
#define ClearMotion target_0200d814
#define PlaySoundEffect target_02005ba4
#define gPaintScreenCallbacks target_02202600
#define ApplyGraphicsSelection target_021f1dd4
#define NNS_G2dGetAnimSequenceByIdx target_02088374
#define GetAnimationFrameCount target_0204f2b4
#define ShowTimedButtonHint target_02037cf8
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
#include "wwdiy/graphics_editor.h"

extern "C" {
int FinishGraphicsToolStep_021f4ea4(GraphicsEditor *editor);
u8 *__dynamic_cast(u8 *p, void *src, void *dst, int flags);
void ApplyGraphicsSelection(GraphicsEditor *editor);
void *NNS_G2dGetAnimSequenceByIdx(void *res, int id);
int GetAnimationFrameCount(void *s);
void ClearMotion(u8 *w);
void PushMotionKeyframe(u8 *w, u16 x, int id, int a3, int s0, int s1, int s2);
void ShowTimedButtonHint(GraphicsEditor *editor, u8 *obj, int a, int b);
void PlaySoundEffect(GraphicsSound *p, int v);

extern u8 gTypeInfoCDisplayObject[]; /* RTTI descriptors for __dynamic_cast */
extern u8 gTypeInfoCSprite[];
extern u8 gPaintScreenCallbacks[]; /* member function pointer table */
}

/* Length of sprite animation `id` of the scene's animation resource
 * (spriteParams[1]): the sum of its frame durations. */
#define ANIMATION_LENGTH(editor, id) GetAnimationFrameCount(NNS_G2dGetAnimSequenceByIdx(*(void **)&(editor)->spriteParams[1], (id)))
union Vec { struct { s32 x, y; } p; };
/* Sets the button's callbackA4 to the table entry at
 * `off` with its this adjustment lowered by 0x70. */
#define POS(off) \
    { Vec v; \
      v.p.x = ((Vec *)(gPaintScreenCallbacks + (off)))->p.x; \
      v.p.y = ((Vec *)(gPaintScreenCallbacks + (off)))->p.y - 0x70; \
      *(Vec *)&button->callbackA4 = v; }

/* Plays animation idA then idB on the button, sets its callback and plays
 * sound `snd`. */
#define TWO(idA, idB, posoff, snd)                                        \
    {                                                                     \
        a = ANIMATION_LENGTH(editor, idA);                                \
        b = a + ANIMATION_LENGTH(editor, idB);                            \
        button->active = 0;                                               \
        ClearMotion(button->motion);                              \
        PushMotionKeyframe(button->motion, 0, idA, 0, 0, 0, 1);             \
        PushMotionKeyframe(button->motion, (u16)a, idB, 0, 0, 0, 9);        \
        PushMotionKeyframe(button->motion, (u16)b, -1, 0, 0, 0, 9);         \
        POS(posoff)                                                       \
        PlaySoundEffect(&editor->soundEffects, snd);                      \
    }

/* Press handler of main button 25, the tool option. Ignored while a step
 * is pending; finishes the running step. When the option is not available
 * (undoAvailable 0) the button plays animations 0xD9, 0xD3 with the
 * refusal prompt and sound 3; otherwise undoDone is toggled, with
 * animations 0xD7, 0xD6 and sound 0x11 when turned on, 0xD8, 0xD5 and
 * sound 0x12 when turned off. The button's callback comes from the table at
 * 02202600, and the scene is marked busy until it runs. */
extern "C" void HandleGraphicsToolOptionButton(GraphicsEditor *editor, u8 *obj)
{
    int a, b; u16 length; GraphicsWidget *button;

    if (FinishGraphicsToolStep_021f4ea4(editor) != 0)
        return;
    button = (GraphicsWidget *)obj; if (obj != 0) button = (GraphicsWidget *)__dynamic_cast(obj, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
    if (editor->undoAvailable == 0) {
        length = (u16)ANIMATION_LENGTH(editor, 0xd9);
        button->active = 0;
        ClearMotion(button->motion);
        PushMotionKeyframe(button->motion, 0, 0xd9, 0, 0, 0, 1);
        PushMotionKeyframe(button->motion, length, 0xd3, 0, 0, 0, 9);
        POS(0x240)
        ShowTimedButtonHint(editor, obj, 0, 0);
        PlaySoundEffect(&editor->soundEffects, 3);
    } else if (editor->undoDone == 0) {
        editor->undoDone = 1;
        TWO(0xd7, 0xd6, 0x370, 0x11);
    } else {
        editor->undoDone = 0;
        TWO(0xd8, 0xd5, 0x480, 0x12);
    }
    editor->controlFlags |= GRAPHICS_SCENE_BUSY;
}
