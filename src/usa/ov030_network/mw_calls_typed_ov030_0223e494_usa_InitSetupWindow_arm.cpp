/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSetupWindow ov030_0223e494_usa_InitSetupWindow
#define SetLayoutScroll target_0223eb30
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
struct Six {
  u8 data[6];
};
struct Window {
  void *base, *map, *extra[2], *text, *task;
  u8 pad[3];
  signed char state;
  u8 style, unused, mode;
};
extern "C" {
extern u8 target_0224ef24[], target_0224efd8[], target_0224efe0[],
    target_0224ef4a[], target_0224ef2e[], target_0223e834[], target_0223e894[];
extern u16 target_0224ef6a[], target_0224ef68[];
extern Window *target_022557bc;
extern int target_022556f8;
void *target_0222e034(int, int, int, int), *target_022438b4(int, int),
    *target_022427d8(int, int, int),
    *target_02242dc0(int, int, int, int, int *, int),
    *target_0224222c(int, int, int), *target_02244b80(int, u8 *, int, int);
void target_020913f0(void *, int, int), target_02242540(void *, int, int, int),
    target_02242630(void *, int, int),
    target_022432e8(void *, int, int, int, int, int, int, void *),
    target_022433bc(void *, int, int, void *, int),
    target_02243698(int, int, int, int), target_02243580(int, int, void *),
    SetLayoutScroll(int);
int target_0222a058();
}
extern "C" void InitSetupWindow(int message, int style,
                                                   u8 mode, int arg, int arg2) {
  Six colors = *(Six *)(target_0224ef24 + 4);
  void *text = target_0222e034(target_022556f8, message, arg, arg2);
  target_022557bc = (Window *)target_022438b4(32, 4);
  target_022557bc->style = style;
  target_022557bc->state = -2;
  target_022557bc->mode = mode;
  target_020913f0((void *)0x4000050, 31, 0);
  target_022557bc->base = target_022427d8(0, target_0224efd8[style], 0);
  target_02242540(target_022557bc->base, -1, 256, 0);
  target_02242630(target_022557bc->base, -1, 0);
  for (int i = 0; i < target_0224efe0[style]; i++) {
    target_022557bc->extra[i] =
        target_022427d8(0, target_0224ef4a[style * 2 + i], 0);
    target_02242540(target_022557bc->extra[i], -1, 256, 0);
    target_02242630(target_022557bc->extra[i], -1, 0);
  }
  int id;
  target_022557bc->text = target_02242dc0(0, 32, 12, 1, &id, 0);
  target_022557bc->map = target_0224222c(0, id, 0);
  target_022432e8(target_022557bc->text, 0, 0, target_0224ef68[style * 2],
                  target_0224ef6a[style * 2], 2, target_0222a058(), text);
  target_022433bc(target_022557bc->text, 256, 0, target_022557bc->map, 0);
  target_02243698(0, 0, 31, 0);
  target_02243698(0, 1, 31, colors.data[target_022557bc->style]);
  target_02243698(0, 3, 31, 1);
  target_02243580(0, 1, target_0224ef2e);
  SetLayoutScroll(192);
  *(volatile unsigned *)0x4000000 =
      (*(volatile unsigned *)0x4000000 & ~0xe000) | 0x6000;
  if (mode)
    target_022557bc->task = target_02244b80(1, target_0223e834, 0, 120);
  else
    target_022557bc->task = target_02244b80(1, target_0223e894, 0, 120);
}
