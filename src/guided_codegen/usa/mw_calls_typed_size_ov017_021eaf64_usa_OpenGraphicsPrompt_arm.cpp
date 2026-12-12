/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenAnimationSpeedPrompt ov017_021eaf64_usa_OpenGraphicsPrompt
#define GetObjectArtRate target_020310a4
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define GetMessageString target_0200c3cc
#define SetWidgetTextFromTable target_02037c78
#define PlaySoundEffect target_02005ba4
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define SetControlPositionAndRefresh target_0200ef44
#define SetAnimationSpeedIcon target_021f4334
#define StopSoundHandle_02005be0 target_02005be0
#define PlaySoundOnce target_02005bbc
#define ClosePromptAndRestoreState target_021eca38
#define IsGraphicsEditLocked target_021f5f7c
#define AnimatePromptTextFromTable target_02037cf8
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern MemberCallbackRecord gNoCallback; /* the empty callback */
extern u8 gMessageBank[];
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsEditObject, gGraphicsEditAnimation; /* object and animation being edited */
int GetObjectArtRate(u8 *, int, int), GetMessageString(u8 *, int);
void SetWidgetTextFromTable(GraphicsEditor *, GraphicsWidget *, int), PlaySoundEffect(GraphicsSound *, int),
    SetSelectionPromptLayout(GraphicsEditor *, int, int, int, int, int, int, int, int, GraphicsImageC *, int,
                    int, int, int, int, int, int),
    ConfigurePromptWindow_0203812c(GraphicsEditor *, GraphicsWidgetList *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    SetControlPositionAndRefresh(GraphicsWidget *, short, short), SetAnimationSpeedIcon(GraphicsEditor *),
    StopSoundHandle_02005be0(GraphicsSound *, int), PlaySoundOnce(GraphicsSound *, short),
    ClosePromptAndRestoreState(GraphicsEditor *);
}

/* Press handler of the animation speed button: refuses while
 * IsGraphicsEditLocked does, and (prompt 0, sound 3) while the
 * animation is not playing. Otherwise animates the button (sound
 * speed * 3 + 1), keeps the animation's speed (GetObjectArtRate) in
 * subPanelToggle and opens the speed prompt (message 0xE0013, speedList)
 * with the callbacks ShowGraphicsToolPrompt (entry 43),
 * CommitGraphicsFrameAndShowPrompt (42) and StopSoundHandle_021f51c8 (41).
 * The cursor goes onto the current speed's button, the speed icon is
 * updated and that button's sound is started on toolSound. */
extern "C" void OpenAnimationSpeedPrompt(GraphicsEditor *editor, GraphicsWidget *control) {
  if (IsGraphicsEditLocked((u8 *)editor))
    return;
  if (!editor->animationPlaying) {
    AnimatePromptTextFromTable((u8 *)editor, (u8 *)control, 0, 0);
    PlaySoundEffect(&editor->soundEffects, 3);
    return;
  }
  int speed = GetObjectArtRate(gSaveManagerHigh.game,
                                  gGraphicsEditObject, gGraphicsEditAnimation);
  ActivateButtonAndPlaySound((u8 *)editor, (u8 *)control, 0, speed * 3 + 1, 0);
  SetWidgetTextFromTable(editor, &editor->speedWidgets[speed], 0);
  editor->subPanelToggle = speed;
  SetSelectionPromptLayout(editor, 6, 4, 20, 16, 7, 6, 18, 2, &editor->tilemaps[9],
                  GetMessageString(gMessageBank, 0xe0013), 512, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord showPrompt, commit, stopSound;
  stopSound = target_02202600[41];
  stopSound.encodedThisAdjustment -= 112;
  commit = target_02202600[42];
  commit.encodedThisAdjustment -= 112;
  showPrompt = target_02202600[43];
  showPrompt.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_0203812c(editor, &editor->speedList, showPrompt, commit, gNoCallback, stopSound);
  ClosePromptAndRestoreState(editor);
  SetControlPositionAndRefresh(&editor->speedWidgets[SPEED_CURSOR],
                  editor->speedWidgets[speed].x,
                  editor->speedWidgets[speed].y);
  SetAnimationSpeedIcon(editor);
  const GraphicsWidgetInfo *info = editor->speedWidgets[speed].info;
  StopSoundHandle_02005be0(&editor->toolSound, 0);
  PlaySoundOnce(&editor->toolSound, info->pressSound);
}
