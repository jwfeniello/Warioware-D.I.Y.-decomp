typedef unsigned char u8;
struct Direction {
  signed char x, y;
};
#include "src/guided_codegen/usa/prompt_char_canvas.h"
extern "C" {
extern u8 target_021a2760[], target_021a0a38[], target_021a5a00[];
extern const signed char target_021e00b0[];
int target_021dffc8(u8 *, int), target_021e0018(u8 *, int),
    target_0200aa84(u8 *);
u8 *target_0200c3cc(u8 *, int);
void target_0208b0c4(CharCanvas *, u8 *, int, int, int),
    target_0203734c(TextCanvas *, CharCanvas *, void *, int, int),
    target_0208b7c8(TextCanvas *, int, int, int, int, u8 *, Direction),
    target_0208b5ac(TextCanvas *, int, int, int, u8 *, u8 **, Direction),
    target_0200c034(u8 *), target_0200c250(u8 *, int, u8 *),
    target_0200c084(u8 *, u8 *), target_0200c05c(u8 *),
    target_0200ea20(u8 *, int), target_0200aa2c(u8 *, short);
Direction target_02037360(void *);
}

extern "C" void ov010_021dfa3c_usa_ShowSceneGridEntryDetails(u8 *s) {
  int locked = 0;
  if (target_021dffc8(s, (*(int *)(s + 0x27314))))
    locked = 1;
  u8 *title =
      target_0200c3cc(target_021a2760, (*(int *)(s + 0x27314)) + 0x390001);
  if (locked)
    title = target_0200c3cc(target_021a2760, 0x390079);
  if (title) {
    CharCanvas ch;
    TextCanvas tx;
    target_0208b0c4(&ch, (u8 *)(0x6600000 + (target_0200aa84(s + 0x5bfc) << 7)),
                    24, 2, 4);
    ch.methods->clear(&ch, 0);
    target_0203734c(&tx, &ch, target_021a0a38, 0, 1);
    if (locked)
      target_0208b7c8(&tx, 0, 4, 2, 0x209, title, target_02037360(tx.font));
    else
      target_0208b7c8(&tx, 0, 4, 1, 0x209, title, target_02037360(tx.font));
    target_0200ea20(s + 0x5b34, 1);
  } else
    target_0200ea20(s + 0x5b34, 0);
  u8 msg[76];
  target_0200c034(msg);
  if (locked)
    target_0200c084(msg, target_0200c3cc(target_021a2760,
                                         (*(int *)(s + 0x27314)) + 0x3900f3));
  else {
    int index = (*(int *)(s + 0x27314));
    if (index >= 30 && index <= 35)
      target_0200c250(msg, 11, target_021a5a00 + (index - 30) * 25);
    target_0200c084(msg, target_0200c3cc(target_021a2760,
                                         (*(int *)(s + 0x27314)) + 0x39007a));
  }
  u8 *next = 0;
  if ((*(u8 **)(msg + 4))) {
    CharCanvas ch;
    TextCanvas tx;
    target_0208b0c4(&ch, (u8 *)(0x6600000 + (target_0200aa84(s + 0x5d6c) << 7)),
                    24, 2, 4);
    ch.methods->clear(&ch, 0);
    target_0203734c(&tx, &ch, target_021a0a38, 0, 1);
    if (locked) {
      u8 *line = (*(u8 **)(msg + 4));
      target_0208b5ac(&tx, 0, 4, 2, (u8 *)line, &next,
                      target_02037360(tx.font));
    } else {
      u8 *line = (*(u8 **)(msg + 4));
      target_0208b5ac(&tx, 0, 4, 1, (u8 *)line, &next,
                      target_02037360(tx.font));
    }
    target_0200ea20(s + 0x5ca4, 1);
  } else
    target_0200ea20(s + 0x5ca4, 0);
  if (next) {
    CharCanvas ch;
    TextCanvas tx;
    target_0208b0c4(&ch, (u8 *)(0x6600000 + (target_0200aa84(s + 0x5edc) << 7)),
                    24, 2, 4);
    ch.methods->clear(&ch, 0);
    target_0203734c(&tx, &ch, target_021a0a38, 0, 1);
    if (locked) {
      u8 *line = next;
      target_0208b5ac(&tx, 0, 4, 2, (u8 *)line, 0, target_02037360(tx.font));
    } else {
      u8 *line = next;
      target_0208b5ac(&tx, 0, 4, 1, (u8 *)line, 0, target_02037360(tx.font));
    }
    target_0200ea20(s + 0x5e14, 1);
  } else
    target_0200ea20(s + 0x5e14, 0);
  target_0200c05c(msg);
  target_0200aa2c(s + 24652, (((*(int *)(s + 0x27314)) + 1) / 100) % 10 + 158);
  target_0200aa2c(s + 25020, (((*(int *)(s + 0x27314)) + 1) / 10) % 10 + 158);
  target_0200aa2c(s + 25388, (((*(int *)(s + 0x27314)) + 1) / 1) % 10 + 158);
  target_0200ea20(s + 24452, 1);
  target_0200ea20(s + 24820, 1);
  target_0200ea20(s + 25188, 1);
  int index = (*(int *)(s + 0x27314));
  int icon = target_021e00b0[index];
  int show = 0;
  if (target_021e0018(s, index))
    show = 1;
  if (show && icon >= 0) {
    target_0200aa2c(s + 0x649c, icon + 187);
    target_0200ea20(s + 0x63d4, 1);
  }
}
