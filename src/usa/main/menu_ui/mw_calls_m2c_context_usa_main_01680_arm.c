/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWidgetHop main_02039948_usa_context
#define SetDefaultMessageBarText main_02039534_usa_context
#define PushShownMotionKeyframe target_0200d75c
#define PlaceDisplayObject target_0200ef44
#define ShowMessageBarText target_02039324
/* NAMES END */
#include "wwdiy/menu_ui.h"

void PushShownMotionKeyframe();
void PlaceDisplayObject();
void ShowMessageBarText();

/* Puts a widget at (30, 192) and gives it a three-keyframe motion: 88 pixels
 * lower from frame 0 to 12, then up to its place at frame 24. */
void StartWidgetHop(MenuWidget *widget) {
    PlaceDisplayObject(widget, 30, 192);
    PushShownMotionKeyframe(widget->motion, 0U, -1, 0, 88, 0);
    PushShownMotionKeyframe(widget->motion, 12U, -1, 0, 88, 7);
    PushShownMotionKeyframe(widget->motion, 24U, -1, 0, 0, 0);
}

/* Shows `text` in the message bar and makes it the bar's default text. */
void SetDefaultMessageBarText(SceneBase *scene, const char *text) {
    scene->barDefaultMessage = text;
    ShowMessageBarText(scene, text);
}
