/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeEditorOverlayWidgets ov019_021f8960_usa_InitializeEditorOverlayWidgets
/* NAMES END */
typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene;
struct Point {
  int x, y;
};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" Action target_0220b5e0[];
struct Widget {
  u8 pad[32];
  union {
    u8 flags;
    struct {
      unsigned char low : 5, show : 1, unused : 1, hide : 1;
    };
  };
  u8 gap[55];
  void *parent;
  u8 gap2[16];
  Callback cb;
  u8 gap3[104];
  int active;
  u8 rest[56];
  void bind(Parent *p, Callback c) {
    parent = p;
    cb = c;
  }
  void setFlags() {
    hide = 0;
    show = 1;
  }
};

struct Scene : Receiver, Parent {
  u8 pad[0x5db98 - 60];
  Widget widgets[15];
};

extern "C" void InitializeEditorOverlayWidgets(Scene *s) {
  Widget *w;
  int i = 0;
  do {
    w = s->widgets + i;
    w->parent = (Parent *)s;
    w->cb = static_cast<Callback>(target_0220b5e0[172]);
    w->flags &= ~128;
    w->show = 1;
    w->active = 1;
  } while (++i < 15);
}
