/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitLidState main_0202695c_usa_InitLidState
/* NAMES END */
typedef unsigned char u8;
struct Lid {
  int delay;
  u8 state;
  u8 awake : 1, changed : 1, allowSleep : 1, blocked : 1, armed : 1, hold : 1,
      audio : 1, extra : 1;
  u8 mainScreen, subScreen;
};

extern "C" void InitLidState(Lid *s) {
  s->delay = 1;
  s->state = 0;
  s->awake = 1;
  s->changed = 0;
  s->allowSleep = 1;
  s->blocked = 0;
  s->armed = 0;
  s->hold = 0;
  s->audio = 1;
  s->extra = 1;
  s->mainScreen = 1;
  s->subScreen = 1;
}
