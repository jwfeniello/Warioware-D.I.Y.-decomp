#include "wwdiy/save_access.h"

struct SaveRecord;
struct SceneReceiver {};
typedef void (SceneReceiver::*ShelfCallback)(void *);

extern "C" void CancelPendingSaveOperation(SaveManager *);
extern "C" int StartCreationLoadFrom(SaveManager *manager, unsigned char *buffer, int kind, int source, int slot, SaveRecord *record);
extern "C" unsigned char gSaveWorkBuffer[];

/* The parts of Shelf (wwdiy/menu_ui.h) used here, as the class CShelf. */
struct CShelf {
  typedef void (CShelf::*Step)();

  unsigned char before[0x58];
  SceneReceiver *receiver;       /* list.receiver */
  unsigned char pad5C[0x8938 - 0x5C];
  Step step;                     /* buttonList.step: runs the loading */
  unsigned char pad8940[0x9984 - 0x8940];
  int kind;
  int source;
  int page;
  int selected;
  unsigned char pad9994[0x99C0 - 0x9994];
  ShelfCallback onLoadStart;
  unsigned char pad99C8[0x99E0 - 0x99C8];
  SaveRecord *record;

  Step GetStep() const { return step; }
  bool IsIdle() const { return !GetStep(); }

  void UpdateShelfStrip(), ShowNextShelfPage(), PressShelfPageTab(), SwingShelfSprite9534(), WaitShelfLoad(),
      StartShelfLoad(), FollowShelfSprite9534(), ShowPreviousShelfPage(), WaitShelfLoadQuietly(), RequestLoad();

  /* CodeWarrior keeps the member-pointer literals of a source file in one
   * table: those of a class's inline member functions in order, then those
   * of the function itself. Only what the load steps did with theirs is known; the
   * others are the table's other entries (0x020c1bf4). */
  static Step Literal0() { return &CShelf::UpdateShelfStrip; }
  static Step Literal1() { return &CShelf::ShowNextShelfPage; }
  static Step Literal2() { return &CShelf::PressShelfPageTab; }
  static Step Literal3() { return &CShelf::SwingShelfSprite9534; }
  static Step Literal4() { return &CShelf::PressShelfPageTab; }
  static Step Literal5() { return &CShelf::WaitShelfLoad; }
  static Step Literal6() { return &CShelf::PressShelfPageTab; }
  static Step LoadingStep() { return &CShelf::WaitShelfLoad; }
  static Step RetryStep() { return &CShelf::StartShelfLoad; }
  static Step Literal9() { return &CShelf::FollowShelfSprite9534; }
  static Step Literal10() { return &CShelf::ShowPreviousShelfPage; }
  static Step Literal11() { return &CShelf::WaitShelfLoadQuietly; }
  static Step Literal12() { return &CShelf::FollowShelfSprite9534; }
  static Step Literal13() { return &CShelf::PressShelfPageTab; }
  static Step Literal14() { return &CShelf::RequestLoad; }
  static Step Literal15() { return &CShelf::WaitShelfLoad; }
  static Step Literal16() { return &CShelf::PressShelfPageTab; }
  bool CanStartLoad() const { return GetStep() == &CShelf::RequestLoad || IsIdle(); }
  static Step Literal18() { return &CShelf::ShowPreviousShelfPage; }
};
extern "C" const CShelf::Step gNoCallback;

/* Starts loading the creation in the shelf's selected slot
 * (StartCreationLoadFrom) and then waits for it with the LOAD_WAIT step,
 * after telling the scene (onLoadStart). While another load is running it
 * cancels that one first and the step tries again later. Nothing without a
 * selection. */
extern "C" void RequestShelfLoad(CShelf *shelf) {
  if (shelf->selected == -1)
    return;
  if (shelf->GetStep() == &CShelf::WaitShelfLoad) {
    CancelPendingSaveOperation(&gSaveManager);
    shelf->step = CShelf::RetryStep();
  } else if (shelf->CanStartLoad()) {
    shelf->step = gNoCallback;
    if (StartCreationLoadFrom(&gSaveManager, gSaveWorkBuffer, shelf->kind, shelf->source, shelf->selected, shelf->record)) {
      shelf->step = CShelf::LoadingStep();
      if (shelf->onLoadStart && shelf->receiver)
        (shelf->receiver->*(shelf->onLoadStart))(shelf);
    }
  }
}
