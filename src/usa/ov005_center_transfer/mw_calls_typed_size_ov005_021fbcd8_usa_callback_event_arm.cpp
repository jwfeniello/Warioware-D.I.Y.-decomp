/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetPage ov005_021fbcd8_usa_callback_event
#define ChangePage target_021fbe44
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" void ChangePage(CenterScene *);
typedef void (CenterScene::*Page)(int show, unsigned char first, int prepare);

/* Changes to a page at once, without the board's slide: used behind a dark
 * screen and when the Center opens. */
extern "C" void SetPage(CenterScene *scene, Page page, unsigned char first) {
  *(Page *)&scene->nextPage = page;
  scene->nextPageFirst = first;
  CenterScene *receiver = scene;
  if (*(Page *)&scene->nextPage) {
    (receiver->*(*(Page *)&scene->nextPage))(1, first, 1);
  }
  ChangePage(scene);
}
