/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateJobEditor ov015_021ded20_usa_ScrollSceneLayerDiagonally
#define IncrementCounter target_02039d4c
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
/* NAMES END */
#include "wwdiy/job_editor.h"
typedef unsigned char u8;
extern "C" {
void UpdateSceneLayerScroll(JobEditor *), UpdateScrollWithSpeedButton(JobEditor *),
    IncrementCounter(JobEditor *, int);
}
/* The scene's control (SceneBase.control) seen through its vtable: slot 3
 * updates it with the frame time. */
struct Control {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void update(int);
};

/* The pointer moves 0-15 pixels along the diagonal, a pixel every four
 * frames. */
#define POINTER_STEP 0x400
#define POINTER_WRAP 0x10000
#define POINTER_X 120
#define POINTER_Y 88

/* The scene's per-frame update: scrolls the layers, moves the pointer
 * sprite down and left in a loop, updates the scene's control and, while
 * the saving sprite's unknown170 is 0, probably counts a frame
 * (IncrementCounter). */
extern "C" void UpdateJobEditor(JobEditor *editor) {
  UpdateSceneLayerScroll(editor);
  int *phase = &editor->pointerPhase;
  int sum = (*phase += POINTER_STEP);
  /* The store through a volatile pointer keeps the retail reload. */
  if (sum >= POINTER_WRAP)
    *(volatile int *)phase -= POINTER_WRAP;
  int displacement = editor->pointerPhase >> 12;
  editor->widgets130F4[JOB_WIDGET_POINTER].x = POINTER_X - displacement;
  editor->widgets130F4[JOB_WIDGET_POINTER].y = POINTER_Y + displacement;
  u8 *control = (u8 *)&editor->base.control;
  /* The argument is read through the virtual-base offset at vtable[-3]
   * (+28), as the retail code does; probably the frame time. */
  u8 *self = (u8 *)editor;
  ((Control *)control)->update(*(int *)(self + *(int *)(*(u8 **)self - 12) + 28));
  UpdateScrollWithSpeedButton(editor);
  if (!editor->savingSprite.state)
    IncrementCounter(editor, 0);
}
