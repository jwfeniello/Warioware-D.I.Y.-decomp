/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdEditorPanel main_0204b8f8_usa_stores
#define __dynamic_cast target_020b6384
#define SetSoundEditorFlagAndControlVisibility target_021ebfec
#define SetSoundPanelButtonState target_021ebfc8
#define InitScriptSubobject32BC target_021ec014
#define ReadScriptU8 target_0204c6d4_a4
/* NAMES END */
#include "wwdiy/event_script.h"

typedef unsigned char u8;

extern int gTypeInfoCDisplayObject;
extern int gTypeInfoIMenuBase;
extern int gTypeInfoCGTSEditor;
extern unsigned int gScriptOperands; /* the command's operands */
int __dynamic_cast(void *, void *, void *, int);
u8 ReadScriptU8(EventProc *, u8 *, unsigned int *, int);
void SetSoundPanelButtonState(int *editor, u8 state);
void SetSoundEditorFlagAndControlVisibility(int *editor, signed char hidden);
void InitScriptSubobject32BC(int *editor);

/* Virtual method `offset` / 4 of a scene. */
#define SCENE_METHOD(scene, offset) (*(void (**)())(*(int *)(scene) + (offset)))
#define SCENE_PANEL_FLAG(scene) (((SceneBase *)(scene))->unknown24C4)
/* Ticks of list.timer after which the command is done. */
#define PANEL_SLIDE_TIME 0x10000       /* 16 frames */

/* Script command 0x40 (SCRIPT_OP_EDITOR_PANEL): opens, closes or locks the
 * panel of the editor the script runs on (operand 0, enum
 * ScriptPanelCommand). 2-4, 5, 6, 9 and 10 are done at once, the others
 * take PANEL_SLIDE_TIME. Returns 0. */
unsigned int ScriptCmdEditorPanel(EventProc *proc) {
    u8 command;
    int *scene;
    int *editor;
    int *editor6;
    int *editor7;
    int *editor8;
    int *editor9;
    int *editor10;

    if (proc->waiting == 0) {
        proc->waiting = 1;
        command = 0;
        ReadScriptU8(proc, &command, &gScriptOperands, 0);
        scene = proc->list.parent;
        if (scene != 0) {
            scene = (int *)__dynamic_cast(scene, &gTypeInfoCDisplayObject, &gTypeInfoIMenuBase, DYNAMIC_CAST_NO_HINT);
        }
        if (scene != 0) {
            switch (command) {
            default:
                break;
            case SCRIPT_PANEL_SLOT_18:
                SCENE_METHOD(scene, 0x48)(scene);
                proc->list.timer = 0;
                break;
            case SCRIPT_PANEL_SLOT_19:
                SCENE_METHOD(scene, 0x4C)(scene);
                proc->list.timer = 0;
                break;
            case SCRIPT_PANEL_SLOT_21:
                SCENE_METHOD(scene, 0x54)(scene);
                proc->list.timer = PANEL_SLIDE_TIME;
                break;
            case SCRIPT_PANEL_OPEN_FLAG:
                SCENE_PANEL_FLAG(scene) = 1;
                proc->list.timer = PANEL_SLIDE_TIME;
                break;
            case SCRIPT_PANEL_CLOSED_FLAG:
                SCENE_PANEL_FLAG(scene) = 0;
                proc->list.timer = PANEL_SLIDE_TIME;
                break;
            case SCRIPT_PANEL_BUTTON_ON:
                editor = proc->list.parent;
                if (editor != 0) {
                    editor = (int *)__dynamic_cast(editor, &gTypeInfoCDisplayObject, &gTypeInfoCGTSEditor, DYNAMIC_CAST_NO_HINT);
                }
                if (editor != 0) {
                    SetSoundPanelButtonState(editor, 1);
                }
                proc->list.timer = PANEL_SLIDE_TIME;
                break;
            case SCRIPT_PANEL_BUTTON_OFF:
                editor6 = proc->list.parent;
                if (editor6 != 0) {
                    editor6 = (int *)__dynamic_cast(editor6, &gTypeInfoCDisplayObject, &gTypeInfoCGTSEditor, DYNAMIC_CAST_NO_HINT);
                }
                if (editor6 != 0) {
                    SetSoundPanelButtonState(editor6, 0);
                }
                proc->list.timer = PANEL_SLIDE_TIME;
                break;
            case SCRIPT_PANEL_BUTTON_FREE:
                editor7 = proc->list.parent;
                if (editor7 != 0) {
                    editor7 = (int *)__dynamic_cast(editor7, &gTypeInfoCDisplayObject, &gTypeInfoCGTSEditor, DYNAMIC_CAST_NO_HINT);
                }
                if (editor7 != 0) {
                    SetSoundEditorFlagAndControlVisibility(editor7, 0);
                }
                proc->list.timer = 0;
                break;
            case SCRIPT_PANEL_BUTTON_HIDDEN:
                editor8 = proc->list.parent;
                if (editor8 != 0) {
                    editor8 = (int *)__dynamic_cast(editor8, &gTypeInfoCDisplayObject, &gTypeInfoCGTSEditor, DYNAMIC_CAST_NO_HINT);
                }
                if (editor8 != 0) {
                    SetSoundEditorFlagAndControlVisibility(editor8, 1);
                }
                proc->list.timer = 0;
                break;
            case SCRIPT_PANEL_BUTTON_FREE_NOW:
                editor9 = proc->list.parent;
                if (editor9 != 0) {
                    editor9 = (int *)__dynamic_cast(editor9, &gTypeInfoCDisplayObject, &gTypeInfoCGTSEditor, DYNAMIC_CAST_NO_HINT);
                }
                if (editor9 != 0) {
                    SetSoundEditorFlagAndControlVisibility(editor9, 0);
                    InitScriptSubobject32BC(editor9);
                }
                proc->list.timer = PANEL_SLIDE_TIME;
                break;
            case SCRIPT_PANEL_BUTTON_HIDDEN_NOW:
                editor10 = proc->list.parent;
                if (editor10 != 0) {
                    editor10 = (int *)__dynamic_cast(editor10, &gTypeInfoCDisplayObject, &gTypeInfoCGTSEditor, DYNAMIC_CAST_NO_HINT);
                }
                if (editor10 != 0) {
                    SetSoundEditorFlagAndControlVisibility(editor10, 1);
                    InitScriptSubobject32BC(editor10);
                }
                proc->list.timer = PANEL_SLIDE_TIME;
                break;
            }
        }
    }
    if (proc->list.timer >= PANEL_SLIDE_TIME) return (proc->waiting = 0);
    return 0;
}
