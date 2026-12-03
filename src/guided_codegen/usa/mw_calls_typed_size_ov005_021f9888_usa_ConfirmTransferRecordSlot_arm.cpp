typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern Binding target_020bfc00;
extern Action target_02204fa0[];
extern u8 target_021a2760[], *target_021a2b90, target_021a2b5f;
extern int target_021a2b84, target_021a2bc8;
u8 *target_020263b8();
int target_02026664(u8 *, u8 *), target_0202669c(u8 *, u8 *, int *, int, int),
    target_02026634(u8 *, int);
void target_020266c4(u8 *, u8 *, int), target_020266d4(u8 *, int),
    target_020956d8(u8 *, u8 *, int), target_021f8634(u8 *),
    target_021f8284(u8 *), target_020b68d0(u8 *, int),
    target_0200c250(u8 *, int, u8 *), target_0200c084(u8 *, u8 *),
    target_021fcb2c(u8 *, u8 *, u8 *, u8 *),
    target_02038514(u8 *, Binding, Binding), target_021fff00(u8 *);
u8 *target_0200c3cc(u8 *, int);
}

extern "C" void ov005_021f9888_usa_ConfirmTransferRecordSlot(u8 *s) {
  int slot = 0;
  u8 *context = target_020263b8();
  int entry = target_021a2b84 + target_021a2bc8 * 5;
  int old = target_02026664(context, target_021a2b90 + 0x80),
      current = target_02026664(context, target_021a2b90 + 0x74);
  if (old == current)
    old = -1;
  if (old < 0 && current < 0) {
    if (!target_0202669c(context, target_021a2b90 + 0x74, &slot, entry, 0)) {
      target_020956d8(*(u8 **)(s + 0x39fb0),
                      target_021a2b90 + 0x2e4 + entry * 19, 19);
      target_021f8634(s);
    }
  } else if (old >= 0 && current < 0) {
    slot = old;
    target_020266c4(context, target_021a2b90 + 0x74, old);
    target_021a2b5f = 1;
  } else if (old < 0 && current >= 0) {
    slot = current;
    if (!target_02026634(context, current)) {
      target_020266c4(context, target_021a2b90 + 0x74, current);
      target_021a2b5f = 1;
    }
  } else if (old != current) {
    slot = current;
    target_020266d4(context, old);
    target_021a2b5f = 1;
  }
  target_021f8284(s);
  u8 digits[7];
  target_020b68d0(digits, 7);
  int status = *(int *)(target_021a2b90 + 0x74c);
  int message;
  if (!status && !*(int *)(target_021a2b90 + 0x750))
    message = 0x70074;
  else if (!*(int *)(target_021a2b90 + 0x750))
    message = 0x70073;
  else if (!status)
    message = 0x70074;
  else
    message = 0x70073;
  if (message == 0x70073) {
    signed char *alphabet = (signed char *)target_0200c3cc(target_021a2760, 31);
    int used;
    int number = slot + 1;
    used = 0;
    if (number >= 10) {
      int j = 0;
      signed char *src = alphabet + (number / 10) * 3;
      do {
        signed char digit = src[j];
        ++j;
        digits[used] = digit;
        ++used;
      } while (j < 3);
    }
    int j = 0;
    signed char *src = alphabet + (number % 10) * 3;
    do {
      signed char digit = src[j];
      ++j;
      digits[used] = digit;
      ++used;
    } while (j < 3);
    digits[used] = 0;
  }
  target_0200c250(s + 0x28cc8, 0, *(u8 **)(s + 0x39fb0));
  target_0200c250(s + 0x28cc8, 1, digits);
  target_0200c084(s + 0x28cc8, target_0200c3cc(target_021a2760, message));
  target_021fcb2c(s, *(u8 **)(s + 0x28ccc), s + 0x28610, s + 0x28b4c);
  target_02038514(s, static_cast<Binding>(target_02204fa0[115]),
                  target_020bfc00);
  target_021fff00(s);
}
