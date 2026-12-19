/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideToPage ov005_021fbd50_usa_selection_callback
#define HighlightControl target_02201a5c
#define StartMotionDelay target_0200f274
#define SlideBoardOut target_021fba44
/* NAMES END */
#include "wwdiy/center_exchange.h"
/* Member pointers of the scene converted to its control, the receiver. */
struct Header {
    char prefix[0x38];
};
struct Base {
    int field;
};
struct Scene : Header, Base {};
typedef void (Scene::*SceneAction)();
typedef void (Base::*BaseAction)();
typedef void (CenterScene::*Page)(int show, unsigned char first, int prepare);
extern "C" SceneAction gCenterSteps2[];
extern "C" void HighlightControl(CenterScene *, int control, int, int), StartMotionDelay(void *, int),
    SlideBoardOut(CenterScene *);

/* Changes to a page by sliding the old one out and the new one in: animates
 * the button that was pressed (0 none), locks the controls, calls the page
 * with prepare set, and lets ChangePageBehindBoard run 8 frames later. */
extern "C" void SlideToPage(CenterScene *scene, int button, Page page, unsigned char first) {
    if (button)
        HighlightControl(scene, button, 1, 1);
    scene->root.receiver = static_cast<Base *>((Scene *)scene);
    StartMotionDelay(&scene->root, 8);
    *(BaseAction *)&scene->root.done =
        static_cast<BaseAction>(CENTER_STEPS2(599) /* ChangePageBehindBoard */);
    SlideBoardOut(scene);
    scene->root.flags |= SCENE_CONTROL_LOCKED;
    *(Page *)&scene->nextPage = page;
    scene->nextPageFirst = first;
    if (*(Page *)&scene->nextPage)
        (scene->*(*(Page *)&scene->nextPage))(1, scene->nextPageFirst, 1);
}
