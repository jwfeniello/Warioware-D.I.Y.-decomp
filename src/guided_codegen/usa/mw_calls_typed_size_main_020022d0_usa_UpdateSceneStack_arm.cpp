/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneStack main_020022d0_usa_UpdateSceneStack
#define CreateChildSceneObject target_02002620
/* NAMES END */
#pragma always_inline on
typedef unsigned char u8;
struct GameScene {
  virtual ~GameScene();
  virtual void slot2();
  virtual void slot3();
  virtual void enter();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void update(int);
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void suspend();
  virtual void resume();
  u8 storage[16];
  int id, parameters[8];
};
struct SceneEvents {
  virtual void unused();
  virtual void leave(int);
  virtual void suspend(int);
  virtual void resume(int);
};
struct SceneManager {
  u8 reserved[28];
  int updateArg, unknown;
  GameScene *active;
  SceneEvents *events;
  GameScene *saved[8];
  int ids[8], depth, next, previous, root, parameters[8], destination;
  u8 replace, push, pop, unwind, reset, keep;
};
extern "C" void CreateChildSceneObject(SceneManager *, int);

static inline void transition(SceneManager *m) {
  if (m->active) {
    if (m->push) {
      m->previous = m->active->id;
      m->active->suspend();
      m->ids[m->depth] = m->active->id;
      if (m->keep) {
        m->saved[m->depth] = m->active;
        m->events->suspend(m->ids[m->depth]);
      } else {
        m->saved[m->depth] = 0;
        if (m->active) {
          delete m->active;
          m->active = 0;
        };
        m->events->suspend(m->ids[m->depth]);
      }
      ++m->depth;
    } else if (m->replace || m->pop || m->unwind || m->reset) {
      int id = m->active->id;
      m->previous = id;
      if (m->active) {
        delete m->active;
        m->active = 0;
      };
      m->events->leave(id);
    }
  }
}

extern "C" void UpdateSceneStack(SceneManager *m) {
  transition(m);
  if (m->reset) {
    m->reset = 0;
    if (--m->depth >= 1) {
      while (m->depth >= 1) {
        m->events->leave(m->ids[m->depth]);
        --m->depth;
      }
    }
    CreateChildSceneObject(m, m->root);
    m->active->enter();
  } else if (m->push || m->replace) {
    m->push = 0;
    m->replace = 0;
    CreateChildSceneObject(m, m->next);
    m->active->enter();
  } else if (m->pop || m->unwind) {
    if (m->unwind) {
      m->unwind = 0;
      if (m->depth >= 1) {
        while (m->depth >= 1) {
          int id = m->ids[m->depth - 1];
          if (m->destination == id)
            break;
          m->events->leave(id);
          --m->depth;
        }
      }
    }
    m->pop = 0;
    if (m->depth >= 1) {
      --m->depth;
      if (m->saved[m->depth]) {
        m->active = m->saved[m->depth];
        for (int i = 0; i < 8; i++) {
          m->active->parameters[i] = m->parameters[i];
          m->parameters[i] = 0;
        }
        m->events->resume(m->active->id);
      } else {
        CreateChildSceneObject(m, m->ids[m->depth]);
      }
      m->active->resume();
    }
  }
  if (m->active)
    m->active->update(m->updateArg);
}
