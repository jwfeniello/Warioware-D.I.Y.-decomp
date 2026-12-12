/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorModeConfirmPrompt ov019_021e4be0_usa_Function
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define InitTextStringBuffer target_0200c034
#define ExpandTextMarkers target_0200c084
#define ProcessMicrogameSubobject target_02030d4c
#define IsObjectInWinConditions target_02030d60
#define StopSoundHandle_02005be0 target_02005be0
#define FreeTextStringBuffer target_0200c05c
#define SetMessageArg target_0200c250
#define GetObjectName target_02030f94
#define SetEditorPanelInputDisabled target_021e31d0
#define PlaySoundEffect target_02005ba4
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define HideEditorPanelWithMotion target_02039864
/* NAMES END */
typedef unsigned char u8;
typedef int s32;
#include "wwdiy/microgame_editor.h"

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

/* The callback table holds scene member functions (Action); prompts take
 * members of the scene control at 0x38 (Callback). See CloseEditorPreview. */
struct Receiver { u8 base[56]; };
struct Parent { int entry; };
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();

extern "C" void InitTextStringBuffer(void *);
extern "C" void FreeTextStringBuffer(void *);
extern "C" void ExpandTextMarkers(void *, int);
extern "C" void SetMessageArg(void *, int, int);
extern "C" int GetMessageString(void *, int);
extern "C" int GetObjectName(int, int);
extern "C" int ProcessMicrogameSubobject(int, int);
extern "C" int IsObjectInWinConditions(int, int);
extern "C" void SetEditorPanelInputDisabled(void *, int);
extern "C" void StopSoundHandle_02005be0(void *, int);
extern "C" void PlaySoundEffect(void *, int);
extern "C" void SizePromptToText(void *, void *, int, int, int, int, int, int);
extern "C" void ConfigurePromptWindow_02038514(void *, Callback, Callback);
extern "C" void ActivateButtonAndPlaySound(void *, int, int, int, int);
extern "C" void ConfigurePromptActions_02038290(void *, int, Callback, Callback, Callback, Callback, Callback);
extern "C" void HideEditorPanelWithMotion(void *);
extern "C" int target_021cb850;   /* CurrentGame */
extern "C" u8 gMessageBank[];
extern "C" u8 target_0220b5e0[];   /* the editor's member callbacks */
extern "C" Callback gNoCallback;   /* the empty callback */
/* Callback `index` of the table, converted to a member of the control. */
#define CB(index) static_cast<Callback>(((Action *)target_0220b5e0)[index])

/* The text of a message buffer (InitTextStringBuffer): the word at +4. */
#define MESSAGE_TEXT(buffer) I32(buffer, 4)

/* Sizes the prompt window on tilemap 10 to `text`. */
#define PLACE(editor, text)   SizePromptToText(editor, editor->tilemaps[10], text, 0x280, 1, 0xb, 0xc, 0x14)

/* Asks for confirmation before the action of the current view (probably
 * removing the selected thing); argument 2 of the messages is the name of
 * the selected object. Blocks the panels and stops sound29E0, then:
 * - EDITOR_TOP: when ProcessMicrogameSubobject or IsObjectInWinConditions
 *   reports something for the chosen object, shows notice 0x14000A-C
 *   with one callback (129) and plays sound 3; otherwise asks 0x140009
 *   (callbacks 128, 127).
 * - EDITOR_OBJECT_RULE: asks 0x140003 + rule (126, 266).
 * - EDITOR_RULE_ITEM: asks 0x140002 for a condition, 0x140001 for an
 *   action (265, 262).
 * - EDITOR_WIN_GROUP: asks 0x14000E + group (261, 258).
 * - EDITOR_WIN_CONDITION: asks 0x14000D (120, 119).
 * The button is animated in every case but the notice. Then hides the
 * panel, stops sound29E0 again and frees the message buffer. */
extern "C" void ShowEditorModeConfirmPrompt(MicrogameEditor *editor, int button) {
  u8 str[0x4c];
  InitTextStringBuffer(str);
  int *cb = &target_021cb850;
  SetMessageArg(str, 2, GetObjectName(*cb, editor->object));
  SetEditorPanelInputDisabled(editor, 1);
  StopSoundHandle_02005be0(editor->sound29E0, 0);
  switch (editor->state.current) {
  case EDITOR_TOP: {
    int a = ProcessMicrogameSubobject(*cb, editor->chosenObject);
    int b = IsObjectInWinConditions(*cb, editor->chosenObject);
    if (a != 0 || b != 0) {
      int id = 0x14000a;
      if (a == 0)
        id += 1;
      else if (b != 0)
        id += 2;
      ExpandTextMarkers(str, GetMessageString(gMessageBank, id));
      PLACE(editor, MESSAGE_TEXT(str));
      ConfigurePromptWindow_02038514(editor, CB(129), gNoCallback);
      PlaySoundEffect(editor->soundEffects, 3);
    } else {
      ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
      ExpandTextMarkers(str, GetMessageString(gMessageBank, 0x140009));
      PLACE(editor, MESSAGE_TEXT(str));
      ConfigurePromptActions_02038290(editor, 0, CB(128), CB(127), gNoCallback, gNoCallback, gNoCallback);
    }
    break;
  }
  case EDITOR_OBJECT_RULE: {
    ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
    PLACE(editor, GetMessageString(gMessageBank, editor->rule + 0x140003));
    ConfigurePromptActions_02038290(editor, 0, CB(126), CB(266), gNoCallback, gNoCallback, gNoCallback);
    break;
  }
  case EDITOR_RULE_ITEM: {
    ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
    if (editor->item < EDITOR_FIRST_ACTION_ITEM)
      PLACE(editor, GetMessageString(gMessageBank, 0x140002));
    else
      PLACE(editor, GetMessageString(gMessageBank, 0x140001));
    ConfigurePromptActions_02038290(editor, 0, CB(265), CB(262), gNoCallback, gNoCallback, gNoCallback);
    break;
  }
  case EDITOR_WIN_GROUP: {
    ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
    PLACE(editor, GetMessageString(gMessageBank, editor->rule + 0x14000e));
    ConfigurePromptActions_02038290(editor, 0, CB(261), CB(258), gNoCallback, gNoCallback, gNoCallback);
    break;
  }
  case EDITOR_WIN_CONDITION: {
    ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
    PLACE(editor, GetMessageString(gMessageBank, 0x14000d));
    ConfigurePromptActions_02038290(editor, 0, CB(120), CB(119), gNoCallback, gNoCallback, gNoCallback);
    break;
  }
  }
  HideEditorPanelWithMotion(editor);
  StopSoundHandle_02005be0(editor->sound29E0, 0);
  FreeTextStringBuffer(str);
}
