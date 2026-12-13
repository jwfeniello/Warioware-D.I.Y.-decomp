/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseMessageBoardResources ov009_021df5ac_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define DestroySceneWidgetResources target_02035ad4
#define gMessageBank target_021a2760
#define FreeResourceSlot target_0200c390
/* NAMES END */
#include "wwdiy/message_board.h"

/* The scene's control (base.control) seen as a C++ object: only its
 * virtual slot 9 is called here (releases the attached controls,
 * menu_ui.h). */
struct DispatchSlot9 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int method_9(...);
};
extern "C" unsigned char gMessageBank[];
/* Declared without parameters, as in the matched source, and called with
 * none: in the retail code r0 still holds the scene for
 * DestroySceneWidgetResources and the file just tested for FreeHeapLocked,
 * so these are probably their arguments. */
extern "C" void FreeHeapLocked(...);
extern "C" void FreeResourceSlot(...);
extern "C" void DestroySceneWidgetResources(...);

/* Releases the screen's resources (slot 12 of the scene's vtable, and the
 * destructors): the scene base's sprite resources, the controls attached
 * to the scene's control, the files of both sprite sets, and the board's
 * message bank. */
extern "C" void ReleaseMessageBoardResources(MessageBoard *board)

{
  DestroySceneWidgetResources();
  ((DispatchSlot9 *)&board->base.control)->method_9();
  if (board->sprites.files[0] != 0) {
    FreeHeapLocked();
    board->sprites.files[0] = 0;
  }
  if (board->sprites.files[1] != 0) {
    FreeHeapLocked();
    board->sprites.files[1] = 0;
  }
  if (board->detailSpriteFiles.files[0] != 0) {
    FreeHeapLocked();
    board->detailSpriteFiles.files[0] = 0;
  }
  if (board->detailSpriteFiles.files[1] != 0) {
    FreeHeapLocked();
    board->detailSpriteFiles.files[1] = 0;
  }
  FreeResourceSlot(gMessageBank, BOARD_MESSAGE_BANK);
  return;
}
