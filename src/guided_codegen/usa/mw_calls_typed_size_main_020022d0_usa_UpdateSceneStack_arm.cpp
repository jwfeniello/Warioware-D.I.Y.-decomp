/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneStack main_020022d0_usa_UpdateSceneStack
#define CreateSceneForMode target_02002620
/* NAMES END */
#pragma always_inline on
#include "wwdiy/system.h"
typedef unsigned char u8;

/* A scene (SceneBase in wwdiy/scene.h) as the manager sees it. */
struct SceneObject {
  virtual ~SceneObject();
  virtual void slot2();
  virtual void slot3();
  virtual void enter();            /* starts a newly built scene */
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void update(int frameTime);
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void suspend();          /* before another scene is pushed on it */
  virtual void resume();           /* back on top after a pop */
  u8 pad4[12];
  SceneManager *manager;           /* 0x10 */
  int mode;                        /* 0x14 */
  int parameters[SCENE_PARAMETERS]; /* 0x18 */
};
/* The factory's notifications, by mode (slot 0, create, is called by
 * CreateSceneForMode). */
struct SceneFactory {
  virtual void create();
  virtual void left(int mode);
  virtual void suspended(int mode);
  virtual void resumed(int mode);
};
extern "C" void CreateSceneForMode(SceneManager *, int);

/* The active scene goes away for a request: on a push it is suspended and
 * either kept on the stack or deleted (`keep`), and its mode is pushed; on
 * any other request it is deleted. */
static inline void transition(SceneManager *m) {
  if (m->active) {
    if (m->push) {
      m->previousMode = m->active->mode;
      m->active->suspend();
      m->modes[m->depth] = m->active->mode;
      if (m->keep) {
        m->suspended[m->depth] = m->active;
        m->factory->suspended(m->modes[m->depth]);
      } else {
        m->suspended[m->depth] = 0;
        if (m->active) {
          delete m->active;
          m->active = 0;
        };
        m->factory->suspended(m->modes[m->depth]);
      }
      ++m->depth;
    } else if (m->replace || m->pop || m->unwind || m->reset) {
      int mode = m->active->mode;
      m->previousMode = mode;
      if (m->active) {
        delete m->active;
        m->active = 0;
      };
      m->factory->left(mode);
    }
  }
}

/* The scene manager's frame: carries out the pending request, then updates
 * the active scene with the frame time.
 * - reset: the stack is emptied (the suspended modes except the bottom
 *   one are told they left) and the scene of rootMode is built and
 *   started;
 * - push or replace: the scene of nextMode is built and started;
 * - pop (and unwind, which first leaves the suspended modes above the one
 *   equal to `destination`): the top of the stack comes back, the kept
 *   scene with the pending parameters or a newly built one, and resumes. */
extern "C" void UpdateSceneStack(SceneManager *m) {
  transition(m);
  if (m->reset) {
    m->reset = 0;
    if (--m->depth >= 1) {
      while (m->depth >= 1) {
        m->factory->left(m->modes[m->depth]);
        --m->depth;
      }
    }
    CreateSceneForMode(m, m->rootMode);
    m->active->enter();
  } else if (m->push || m->replace) {
    m->push = 0;
    m->replace = 0;
    CreateSceneForMode(m, m->nextMode);
    m->active->enter();
  } else if (m->pop || m->unwind) {
    if (m->unwind) {
      m->unwind = 0;
      if (m->depth >= 1) {
        while (m->depth >= 1) {
          int mode = m->modes[m->depth - 1];
          if (m->destination == mode)
            break;
          m->factory->left(mode);
          --m->depth;
        }
      }
    }
    m->pop = 0;
    if (m->depth >= 1) {
      --m->depth;
      if (m->suspended[m->depth]) {
        m->active = m->suspended[m->depth];
        for (int i = 0; i < SCENE_PARAMETERS; i++) {
          m->active->parameters[i] = m->parameters[i];
          m->parameters[i] = 0;
        }
        m->factory->resumed(m->active->mode);
      } else {
        CreateSceneForMode(m, m->modes[m->depth]);
      }
      m->active->resume();
    }
  }
  if (m->active)
    m->active->update(m->task.frameTime);
}
