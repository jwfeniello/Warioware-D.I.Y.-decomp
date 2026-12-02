#ifndef OV019_EDITOR_PANEL_H
#define OV019_EDITOR_PANEL_H

typedef unsigned char u8;
#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern MemberCallbackRecord target_0220b5e0[], target_020bfc00;
void target_0200ea20(u8 *sprite, int visible);
void target_02034430(u8 *control, int value);
void target_02204164(u8 *editor, MemberCallbackRecord position);
}
class EditorControl {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void setState(int);
};
#endif
