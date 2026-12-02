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

extern "C" int main_02048e68_usa_ShowScriptMessage(u8 *script) {
  if (!script[0xd5]) {
    script[0xd5] = 1;
    int message = 0;
    target_0204ce94(script, &message, target_021cc99c);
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
        const char *text = target_0200c3cc(target_021a2760, message);
        target_020388fc(object, *(u8 **)(script + 0x110), text,
                        *(unsigned short *)(script + 0xd8), 1, 11, 12, 20);
        target_02038514(object, target_020bfc00, target_020bfc00);
      }
    }
  }
  target_02049064(script);
  if (!script[0xd5]) {
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = target_020b6384(object, target_020c0544, target_020c27c8, -1);
      if (object) {
        target_021ea214(object);
        target_021ea640(object);
        target_021ebde8(object, 1);
      }
    }
    {
      u8 *object = *(u8 **)(script + 8);
      if (object)
        object = target_020b6384(object, target_020c0544, target_020c2840, -1);
      if (object)
        object[0x22458] = 1;
    }
  }
  return 0;
}
