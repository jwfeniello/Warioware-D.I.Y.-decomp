typedef unsigned char u8;
typedef int s32;
typedef short s16;
struct Parent;
typedef void (Parent::*Binding)();
extern "C" {
extern Binding target_020bfc00;
extern u8 target_021cad24[];
void target_02005ba4(u8 *, int), target_02204278(u8 *, Binding);
void target_021fd4e8(u8 *);
void target_021f6a54(u8 *);
void target_021f7d38(u8 *);
void target_021fab54(u8 *);
void target_021fae68(u8 *);
void target_021f7188(u8 *);
void target_021f84ec(u8 *);
void target_021fccf0(u8 *);
void target_021fd060(u8 *);
void target_021e31d0(u8 *, int);
void target_0203064c(u8 *, int);
void target_0200ee2c(u8 *, int);
void target_0202dc20(u8 *, int);
void target_0202dd00(u8 *, int);
void target_02030708(u8 *, int);
void target_02030520(u8 *, int, int);
void target_021e93b8(u8 *, int, int);
void target_021fbc8c(u8 *, int, int);
void target_02030784(u8 *, int, int);
void target_021fd5b0(u8 *, int, int, int);
void target_021f1b0c(u8 *, int, int, int);
void target_021f33e4(u8 *, int, int, int);
void target_021f697c(u8 *, int, int, int, int);
void target_0200ef78(u8 *, u8 *);
}
struct Rule {
  u8 bytes[120];
};
struct Object {
  Rule rules[6];
};

extern "C" void ov019_021e94c8_usa_RemoveEditorScriptEntry(u8 *s) {
  s32 mode;

  s32 remainingRules;
  s32 remainingActions;

  target_021e31d0(s, 0);
  target_02005ba4(s + 0x29d8, 36);
  mode = *(s32 *)(s + 0x2B730);
  switch (mode) {
  case 0x0:
    target_0203064c((*(u8 **)(target_021cad24 + 0xb2c)), *(s32 *)(s + 0x2B768));
    target_02204278(s, target_020bfc00);
    target_021fd5b0(s, 1, 0, 0);
    return;
  case 0x1:
    target_02030520((*(u8 **)(target_021cad24 + 0xb2c)), *(s32 *)(s + 0x2B768),
                    *(s32 *)(s + 0x2B76C));
    target_021fd4e8(s);
    target_02204278(s, target_020bfc00);
    target_0200ee2c(s + 0x2F18, 0);
    target_021f6a54(s);
    target_021f7d38(s);
    target_021fab54(s);
    return;
  case 0xD: {
    u8 *selected = ((Object *)((*(u8 **)(target_021cad24 + 0xb2c)) +
                               0xbb89))[(*(s32 *)(s + 0x2B768))]
                       .rules[(*(s32 *)(s + 0x2B76C))]
                       .bytes;
    if (*(volatile int *)(s + 0x2b808) < 6) {
      target_0202dc20(selected, *(s32 *)(s + 0x2B808));
    } else {
      target_0202dd00(selected, *(s32 *)(s + 0x2B808) - 6);
    }
  }
    target_021fd4e8(s);
    *(s32 *)(s + 0x2B850) = *(s32 *)(s + 0x2B85C);
    target_021f1b0c(s, 0, 0x11, 1);
    *(s32 *)(s + 0x2B85C) = *(s32 *)(s + 0x2B850);
    target_021e93b8(s + 0x2B85C, 0,
                    *(s32 *)(s + 0x2B860) -
                        (*(s32 *)(s + 0x2B864) + *(s32 *)(s + 0x2B868)));
    *(s32 *)(s + 0x2B858) = *(s32 *)(s + 0x2B85C);
    remainingRules = *(s32 *)(s + 0x2B868);
    if (remainingRules != 0) {
      target_021f697c(s, 0x17, 1, *(s32 *)(s + 0x2B858) + *(s32 *)(s + 0x2B864),
                      remainingRules);
    }
    *(s16 *)(s + 0x15472) = (s16)((0 - *(s32 *)(s + 0x2B858)) * 8);
    target_0200ef78(s + 0x16650,
                    ((*(s32 *)(s + 0x2B808) * 0x170) + (s + 0x15510)));
    target_021fae68(s);
    target_021fbc8c(s, 0, 0);
    return;
  case 0x40:
    target_02030708((*(u8 **)(target_021cad24 + 0xb2c)), *(s32 *)(s + 0x2B76C));
    target_021fd4e8(s);
    target_02204278(s, target_020bfc00);
    target_021f7188(s);
    target_021f84ec(s);
    target_021fccf0(s);
    return;
  case 0x41:
    target_02030784((*(u8 **)(target_021cad24 + 0xb2c)), *(s32 *)(s + 0x2B76C),
                    *(s32 *)(s + 0x2B808));
    target_021fd4e8(s);
    *(s32 *)(s + 0x2B850) = *(s32 *)(s + 0x2B85C);
    target_021f33e4(s, 0, 0x11, 1);
    *(s32 *)(s + 0x2B85C) = *(s32 *)(s + 0x2B850);
    target_021e93b8(s + 0x2B85C, 0,
                    *(s32 *)(s + 0x2B860) -
                        (*(s32 *)(s + 0x2B864) + *(s32 *)(s + 0x2B868)));
    *(s32 *)(s + 0x2B858) = *(s32 *)(s + 0x2B85C);
    remainingActions = *(s32 *)(s + 0x2B868);
    if (remainingActions != 0) {
      target_021f697c(s, 0x17, 1, *(s32 *)(s + 0x2B858) + *(s32 *)(s + 0x2B864),
                      remainingActions);
    }
    *(s16 *)(s + 0x15472) = (s16)((0 - *(s32 *)(s + 0x2B858)) * 8);
    target_0200ef78(s + 0x16650,
                    ((*(s32 *)(s + 0x2B808) * 0x170) + (s + 0x15510)));
    target_021fd060(s);
    target_021fbc8c(s, 0, 0);
    return;
  }
}
