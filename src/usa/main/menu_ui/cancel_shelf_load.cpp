#include "wwdiy/save_access.h"

extern "C" void CancelPendingSaveOperation(SaveManager *);

/* The shelf as far as this file needs it. A step is a member function the
 * shelf runs every frame, kept as a member pointer. */
struct CShelf {
  typedef void (CShelf::*Step)();

  unsigned char before[0x8938];
  Step step;

  Step GetStep() const { return step; }

  void UpdateShelfStrip(), ShowNextShelfPage(), PressShelfPageTab(), SwingShelfSprite9534(), WaitShelfLoad(),
      StartShelfLoad(), FollowShelfSprite9534(), ShowPreviousShelfPage(), WaitShelfLoadQuietly();

  /* CodeWarrior keeps the member-pointer literals of a source file in one
   * table, in the order it meets them: first those of a class's inline
   * member functions. Only what IsWaitingForLoad did with its literal is
   * known; the others are the table's other entries (0x020c1bf4). */
  static Step Literal0() { return &CShelf::UpdateShelfStrip; }
  static Step Literal1() { return &CShelf::ShowNextShelfPage; }
  static Step Literal2() { return &CShelf::PressShelfPageTab; }
  static Step Literal3() { return &CShelf::SwingShelfSprite9534; }
  static Step Literal4() { return &CShelf::PressShelfPageTab; }
  bool IsWaitingForLoad() const { return GetStep() == &CShelf::WaitShelfLoad; }
  static Step Literal6() { return &CShelf::PressShelfPageTab; }
  static Step Literal7() { return &CShelf::WaitShelfLoad; }
  static Step Literal8() { return &CShelf::StartShelfLoad; }
  static Step Literal9() { return &CShelf::FollowShelfSprite9534; }
  static Step Literal10() { return &CShelf::ShowPreviousShelfPage; }
};

/* Cancels the load the shelf is waiting for: WaitShelfLoadQuietly then only
 * waits for it to end. Returns 1, or 0 when no load is running. */
extern "C" int CancelShelfLoad(CShelf *shelf) {
  if (!shelf->IsWaitingForLoad())
    return 0;
  CancelPendingSaveOperation(&gSaveManager);
  shelf->step = &CShelf::WaitShelfLoadQuietly;
  return 1;
}
