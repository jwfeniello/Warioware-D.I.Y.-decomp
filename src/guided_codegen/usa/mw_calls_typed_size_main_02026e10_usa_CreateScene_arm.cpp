typedef unsigned char u8;
extern "C" {
extern char target_0219f920, target_021a0ad0, target_021a0a6c, target_021a2d24,
    target_0000001e, target_02206b34, target_02206b90;
extern void *target_0220644c[];
void target_020076b4(void *), target_02027794(void *, unsigned),
    target_02009b64(void *), target_02009b20(void *), target_02007e24(void *),
    target_02007de0(void *), target_0202b1a4(void *),
    target_020997cc(int, unsigned), target_021e09f0(), target_0200138c(void *),
    target_02027398(void *, void *);
int target_021e09b8();
u8 *target_02002840(unsigned);
u8 *target_020284c0(u8 *);
u8 *target_0204d474(u8 *);
u8 *target_021de4e0(u8 *);
u8 *target_021de508(u8 *);
u8 *target_021de824(u8 *);
u8 *target_021dee3c(u8 *);
u8 *target_021df008(u8 *);
u8 *target_021e039c(u8 *);
u8 *target_021e8080(u8 *);
u8 *target_021e80a8(u8 *);
u8 *target_021ec4d4(u8 *);
u8 *target_021f669c(u8 *);
}

extern "C" u8 *main_02026e10_usa_CreateScene(void *manager, unsigned scene) {
  target_020076b4(&target_0219f920);
  target_02027794(manager, scene);
  u8 *object = 0;
  switch (scene) {
  case 0:
    object = target_02002840(0x5c);
    if (object)
      object = target_020284c0(object);
    break;
  case 1:
    object = target_02002840(0x9860);
    if (object)
      object = target_021de508(object);
    break;
  case 2:
    target_02009b64(&target_021a0ad0);
    target_02009b20(&target_021a0ad0);
    target_02007e24(&target_021a0a6c);
    target_02007de0(&target_021a0a6c);
    target_0202b1a4(&target_021a2d24);
    object = target_02002840(0x44c8);
    if (object)
      object = target_021de4e0(object);
    break;
  case 3:
    object = target_02002840(0x3b1c0);
    if (object)
      object = target_021de4e0(object);
    break;
  case 4:
    object = target_02002840(0x2ea88);
    if (object)
      object = target_021de824(object);
    break;
  case 5:
    object = target_02002840(0x4c8c);
    if (object)
      object = target_021de4e0(object);
    break;
  case 6:
    object = target_02002840(0x23ec8);
    if (object)
      object = target_021dee3c(object);
    break;
  case 7:
    if (!target_021e09b8())
      target_020997cc(0, (unsigned)&target_0000001e);
    target_021e09f0();
    object = target_02002840(0x4bbc0);
    if (object)
      object = target_021df008(object);
    break;
  case 8:
    object = target_02002840(0x5c);
    if (object) {
      target_0200138c(object + 0x38);
      void **table = (void **)target_0220644c;
      target_02027398(object, ((void **)table + 1));
      *(void **)object = ((void **)table)[0];
      *(void **)(object + *(int *)((char *)*(void **)object - 12)) =
          ((void **)table)[3];
      *(int *)(object + 0x10) = 0;
      *(int *)(object + 0x14) = 0;
      for (int index = 0; index < 8; ++index)
        ((int *)(object + 0x18))[index] = 0;
      *(void **)object = &target_02206b34;
      *(void **)(object + 0x38) = &target_02206b90;
    }
    break;
  case 9:
    object = target_02002840(0x11c14);
    if (object)
      object = target_021de4e0(object);
    break;
  case 10:
    object = target_02002840(0x29ed0);
    if (object)
      object = target_021de4e0(object);
    break;
  case 11:
    object = target_02002840(0x23e80);
    if (object)
      object = target_021de4e0(object);
    break;
  case 12:
    object = target_02002840(0x3056c);
    if (object)
      object = target_021e039c(object);
    break;
  case 13:
    object = target_02002840(0x5ff00);
    if (object)
      object = target_021de4e0(object);
    break;
  case 14:
    object = target_02002840(0x1b254);
    if (object)
      object = target_021f669c(object);
    break;
  case 15:
    object = target_02002840(0x21acc);
    if (object)
      object = target_021de4e0(object);
    break;
  case 16:
    object = target_02002840(0x18670);
    if (object)
      object = target_021de4e0(object);
    break;
  case 17:
    object = target_02002840(0x22480);
    if (object)
      object = target_021ec4d4(object);
    break;
  case 18:
    object = target_02002840(0x12990);
    if (object)
      object = target_021de4e0(object);
    break;
  case 20:
    object = target_02002840(0x461d4);
    if (object)
      object = target_021e8080(object);
    break;
  case 21:
    object = target_02002840(0x44474);
    if (object)
      object = target_021e8080(object);
    break;
  case 22:
    object = target_02002840(0x46090);
    if (object)
      object = target_021e8080(object);
    break;
  case 23:
    object = target_02002840(0x4632c);
    if (object)
      object = target_021e80a8(object);
    break;
  case 24:
    object = target_02002840(0x45020);
    if (object)
      object = target_021e8080(object);
    break;
  case 19:
    object = target_02002840(0x43e8c);
    if (object)
      object = target_021e8080(object);
    break;
  case 25:
    object = target_02002840(0xd200);
    if (object)
      object = target_021de4e0(object);
    break;
  case 26:
    object = target_02002840(0x19078);
    if (object)
      object = target_021de4e0(object);
    break;
  case 27:
    object = target_02002840(0x3290);
    if (object)
      object = target_021de508(object);
    break;
  case 28:
    object = target_02002840(0x17d64);
    if (object)
      object = target_021de4e0(object);
    break;
  case 29:
    object = target_02002840(0xca78);
    if (object)
      object = target_0204d474(object);
    break;
  case 30:
    object = target_02002840(0x112dc);
    if (object)
      object = target_021de4e0(object);
    break;
  case 31:
    object = target_02002840(0x274b8);
    if (object)
      object = target_021de4e0(object);
    break;
  case 32:
    object = target_02002840(0x150f4);
    if (object)
      object = target_021de508(object);
    break;
  }
  return object;
}
