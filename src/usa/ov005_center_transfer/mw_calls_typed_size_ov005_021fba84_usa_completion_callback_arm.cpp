/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangePageBehindBoard ov005_021fba84_usa_completion_callback
#define gNoCallback target_020bfc00
#define ChangePage target_021fbe44
#define IsBoardOnPaper target_021fbc44
/* NAMES END */
#include "wwdiy/center_exchange.h"
struct Receiver {};
typedef void (Receiver::*Callback)(void *);
extern "C" Callback gNoCallback;
struct Flags {
  unsigned char forward : 1;
};
#define MOTION_FLAGS(list) ((Flags *)&(list).motion[8])
extern "C" void ChangePage(CenterScene *);
extern "C" int IsBoardOnPaper(CenterScene *);

/* The page has slid out (SlideToPage waited 8 frames): runs onBoardOut,
 * changes the page and slides the board, the paper and the crate back in. */
extern "C" void ChangePageBehindBoard(CenterScene *scene) {
  *(Callback *)&scene->onPageShown = gNoCallback;
  if (*(Callback *)&scene->onBoardOut)
    (((Receiver *)&scene->base.control)->*(*(Callback *)&scene->onBoardOut))(*(void **)&scene->onBoardOutArgument);
  scene->unknown2558 = 0;
  ChangePage(scene);
  MOTION_FLAGS(scene->paperList)->forward = 1;
  MOTION_FLAGS(scene->crateList)->forward = 1;
  if (!IsBoardOnPaper(scene))
    MOTION_FLAGS(scene->boardList)->forward = 1;
}
