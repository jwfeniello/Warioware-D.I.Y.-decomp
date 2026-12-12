/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartDefaultMenuCursorTransition ov002_021e30ec_usa_StartDefaultMenuCursorTransition
#define ActivateButtonAndPlaySound target_02037bd4
#define ClearBuffer100 target_0202d760
#define CommitSaveWithWorkerSync target_0202c25c
#define StartCursorTransition target_021e63c8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern u8 target_021a2d24[], target_021cad24[], target_020c0b56;
extern int target_021a2c60;
extern MemberCallbackRecord target_021ef7c0[];
void ActivateButtonAndPlaySound(u8 *, int, int, int, int), ClearBuffer100(u8 *),
    CommitSaveWithWorkerSync(u8 *), StartCursorTransition(u8 *, MemberCallbackRecord, int);
}

extern "C" void StartDefaultMenuCursorTransition(u8 *scene,
                                                                    int arg) {
  ActivateButtonAndPlaySound(scene, arg, 0, 1, 0);
  u8 *data = target_021a2d24 + 0x3000;
  if (data)
    ClearBuffer100(data);
  target_020c0b56 = 1;
  if (target_021a2c60 == 0 && target_021cad24[0xb08])
    CommitSaveWithWorkerSync(target_021a2d24);
  MemberCallbackRecord p = target_021ef7c0[120];
  p.encodedThisAdjustment -= 112;
  StartCursorTransition(scene, p, 0);
}
