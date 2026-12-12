/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureWidgetPriority main_0200fab4_usa_ConfigureWidgetPriority
#define gNoCallback target_020bfc00
#define DynamicCast target_020b6384
#define SetWidgetSpritePriority target_0200a90c
/* NAMES END */
typedef unsigned char u8;
class Receiver;
typedef void (Receiver::*Callback)();
struct Priority {
  unsigned short reserved : 10, priority : 2, rest : 4;
};
struct Enabled {
  unsigned char enabled : 1, rest : 7;
};
extern "C" {
extern char target_020c0544[], target_020c0588[];
extern Callback target_020c050c, gNoCallback;
u8 *DynamicCast(void *, void *, void *, int);
void SetWidgetSpritePriority(void *);
}

extern "C" void ConfigureWidgetPriority(u8 *obj, int enable,
                                                          int priority) {
  u8 *w = obj;
  if (w)
    w = DynamicCast(w, target_020c0544, target_020c0588, -1);
  if (!w)
    return;
  ((Priority *)(w + 0x164))->priority = (u8)priority;
  if (enable) {
    ((Enabled *)(w + 0xdf))->enabled = 1;
    SetWidgetSpritePriority(w + 0xc8);
    *(int *)(w + 12) = 0;
    *(Callback *)(w + 0x5c) = target_020c050c;
  } else {
    ((Enabled *)(w + 0xdf))->enabled = 0;
    *(Callback *)(w + 0x5c) = gNoCallback;
  }
}
