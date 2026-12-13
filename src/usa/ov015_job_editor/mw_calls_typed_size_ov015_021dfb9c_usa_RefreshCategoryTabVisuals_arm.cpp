/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowJobEditorTab ov015_021dfb9c_usa_RefreshCategoryTabVisuals
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define UpdateJobDeleteButton target_021e1954
#define GetMessageString target_0200c3cc
#define LoadTileResourceAt target_02008fac
#define PlayMotionWithCallback target_0200ee5c
#define RestartHelpText target_02017330
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/job_editor.h"
typedef unsigned char u8;
/* The scene as C++ classes, for the pointer-to-member conversion: the
 * scene's control at 0x38 is a second base class (Parent). */
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern Action gJobEditorCallbacks[];
extern int gJobEditorTab;
extern u8 gMessageBank[];
void LoadTileResourceAt(BgLayer *, int, u8 *), SetControlVisibility(void *, int),
    UpdateJobDeleteButton(JobEditor *), PlayMotionWithCallback(SceneSprite *, int, Binding),
    RestartHelpText(u8 *);
u8 *GetMessageString(u8 *, int);
}

/* Shows the tab the tab group has selected (JOB_CB_SWITCH_TAB): lowers
 * the priority of the other tab's button, loads the tab's background into
 * main BG0, shows the parts or the title widgets, sets the sub screen help
 * text and lets the tab title sprite change once its animation ends
 * (JOB_CB_SHOW_TAB_TITLE). */
extern "C" void ShowJobEditorTab(JobEditor *editor) {
  gJobEditorTab = editor->tabGroup.selected;
  for (int i = 0; i < JOB_TABS; ++i) {
    int notShown;
    if (i != gJobEditorTab)
      notShown = 1;
    else
      notShown = 0;
    /* tabs[i].sprite.attributes, addressed as a byte offset: the member
     * access compiles to other address arithmetic. */
    ((JobSpriteAttributes *)((u8 *)&editor->tabs[i] + 0x164))->priority =
        (u8)notShown;
  }
  LoadTileResourceAt(gBgLayers, 0, editor->tabBackgrounds[0] + gJobEditorTab * 20);
  /* SceneBase.helpText + 0x40 (0x2324) is the help text on the sub
   * screen and + 0x50 (0x2334) is set when it changes; scene.h does not
   * name them. */
  switch (gJobEditorTab) {
  case JOB_TAB_PARTS:
    SetControlVisibility(&editor->partList, 1);
    SetControlVisibility(&editor->titleTabList, 0);
    *(u8 **)(editor->base.helpText + 0x40) = GetMessageString(gMessageBank, JOB_MSG_HELP);
    UpdateJobDeleteButton(editor);
    break;
  case JOB_TAB_TITLE:
    SetControlVisibility(&editor->partList, 0);
    SetControlVisibility(&editor->titleTabList, 1);
    *(u8 **)(editor->base.helpText + 0x40) = GetMessageString(gMessageBank, JOB_MSG_HELP + 1);
    UpdateJobDeleteButton(editor);
    break;
  }
  PlayMotionWithCallback(&editor->widgets130F4[JOB_WIDGET_TAB_TITLE], 0,
                       static_cast<Binding>(gJobEditorCallbacks[JOB_CB_SHOW_TAB_TITLE]));
  RestartHelpText(editor->base.helpText);
  editor->base.helpText[0x50] = 1;
}
