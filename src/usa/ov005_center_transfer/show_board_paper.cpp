#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_graphics.h"
struct Receiver {
  unsigned char base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern Action gCenterSteps[], gCenterSteps2[];
void HideBoardPaper(CenterScene *, MenuList *);
}

/* Chooses what lies on the board: the paper (0) or the Storage Crate (1). The
 * list shown scrolls the board's screens along while it slides, and ends the
 * change of page when it has arrived. */
extern "C" void ShowBoardPaper(CenterScene *scene, int paper) {
  scene->boardPaper = paper;
  MenuList *list = 0;
  HideBoardPaper(scene, &scene->paperList);
  HideBoardPaper(scene, &scene->crateList);
  switch (scene->boardPaper) {
  case 1:
    list = &scene->crateList;
    break;
  case 0:
    list = &scene->paperList;
    break;
  }
  *(Binding *)&list->step = static_cast<Binding>(gCenterSteps[266] /* ScrollBoardScreens */);
  *(Binding *)&list->callbackAC = static_cast<Binding>(CENTER_STEPS2(605) /* FinishPageSlide */);
  SetControlVisibility(list, 1);
}
