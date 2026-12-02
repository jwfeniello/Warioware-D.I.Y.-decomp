#include "src/guided_codegen/usa/member_callback.h"
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_021cc99c[], target_020c27c8[], target_020c2840[],
    target_020c165c[], target_021a2760[];
void target_021ea640(u8 *), target_021ebde8(u8 *, int),
    target_021e6f48(u8 *, int), target_021ea214(u8 *);
const char *target_0200c3cc(u8 *, int);
void target_020388fc(u8 *, u8 *, const char *, int, int, int, int, int);
void target_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord);
extern MemberCallbackRecord target_020bfc00;
void target_02049064(u8 *);
}
extern "C" {
extern MemberCallbackRecord target_020c2294[], target_020c22b4, target_020c22a4;
void target_02038290(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord);
void target_02038340(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord,
                     MemberCallbackRecord, MemberCallbackRecord);
}

extern "C" int main_0204cac4_usa_ShowScriptChoice(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  if (!script[0xd5]) {
    script[0xd5] = 1;
    int message = 0;
    target_0204ce94(script, &message, command + 4);
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = target_020b6384(object, target_020c0544, target_020c27c8, -1);
      if (object) {
        target_021ea640(object);
        target_021ebde8(object, 0);
        target_021e6f48(object, 1);
      }
    }
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = target_020b6384(object, target_020c0544, target_020c2840, -1);
      if (object)
        object[0x22458] = 0;
    }
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = target_020b6384(object, target_020c0544, target_020c165c, -1);
      if (object) {
        *(u8 **)(object + 0x154) = script;
        switch (*(int *)command) {
        case 23: {
          const char *text = target_0200c3cc(target_021a2760, message);
          target_020388fc(object, *(u8 **)(script + 0x110), text,
                          *(unsigned short *)(script + 0xd8), 1, 11, 12, 20);
          target_02038290(object, 0, target_020c22b4, target_020c2294[1],
                          target_020bfc00, target_020bfc00, target_020bfc00);
          break;
        }
        case 24: {
          const char *text = target_0200c3cc(target_021a2760, message);
          target_020388fc(object, *(u8 **)(script + 0x110), text,
                          *(unsigned short *)(script + 0xd8), 1, 11, 12, 40);
          target_02038340(object, 0, target_020c22a4, target_020c2294[3],
                          target_020c2294[0], target_020bfc00, target_020bfc00,
                          target_020bfc00);
          break;
        }
        }
      }
    }
  }
  u8 *pending = *(u8 **)(script + 0x114);
  if (pending && (((unsigned)pending[0x20] << 28) >> 31)) {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = target_020b6384(object, target_020c0544, target_020c165c, -1);
    if (object)
      *(u8 **)(object + 0x154) = *(u8 **)(script + 8);
    script[0x21] &= ~1;
    return 0;
  }
  u8 first = 0, second = 0, third = 0;
  target_0204c6d4(script, &first, command + 12);
  target_0204c6d4(script, &second, command + 20);
  target_0204c6d4(script, &third, command + 28);
  switch (*(int *)(target_021cc990 + 0x50)) {
  case 0:
    target_02034f04(target_021cc990, first, 0);
    break;
  case 1:
    target_02034f04(target_021cc990, second, 0);
    break;
  case 2:
    target_02034f04(target_021cc990, third, 0);
    break;
  }
  {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = target_020b6384(object, target_020c0544, target_020c27c8, -1);
    if (object) {
      target_021ea214(object);
      target_021ea640(object);
      target_021ebde8(object, 1);
      target_021e6f48(object, 0);
    }
  }
  {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = target_020b6384(object, target_020c0544, target_020c2840, -1);
    if (object)
      object[0x22458] = 1;
  }
  script[0xd5] = 0;
  return 0;
}
