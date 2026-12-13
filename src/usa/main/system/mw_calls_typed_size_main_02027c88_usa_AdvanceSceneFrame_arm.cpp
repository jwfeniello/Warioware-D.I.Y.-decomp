/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateGameApp main_02027c88_usa_AdvanceSceneFrame
/* NAMES END */
#include "wwdiy/scene_manager.h"
typedef unsigned char u8;

/* CGameApp (GameApp) with the virtual slot this file calls. */
struct App {
  virtual void slot0();
  virtual void slot1();
  virtual void start();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void updateChildren();   /* slot 7, 0x02001604 */
  u8 pad4[0x10 - 0x4];
  SceneManager *manager;           /* 0x10 */
  int unknown14;
  unsigned frames;                 /* 0x18 */
  u8 countFrames;                  /* 0x1C */
};

/* Slot 8 of CGameApp (update): unless its Task is paused, counts the frame,
 * stores the frame time and adds it to the Task's time, runs the base
 * update (slot 7) and copies the manager's frame count into its Task. The
 * Task is a virtual base, reached through the vtable's offset (TASK_OF). */
extern "C" void UpdateGameApp(App *app, unsigned frameTime) {
  if (TASK_OF(app)->paused)
    return;
  if (app->countFrames)
    app->frames++;
  TASK_OF(app)->frameTime = frameTime;
  Task *task = TASK_OF(app);
  task->time += task->frameTime;
  app->updateChildren();
  TASK_OF(app)->frames = app->manager->task.frames;
}
