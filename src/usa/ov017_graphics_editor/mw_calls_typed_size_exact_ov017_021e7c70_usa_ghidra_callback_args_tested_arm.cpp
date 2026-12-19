/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowGraphicsEditorConfirmPrompt ov017_021e7c70_usa_ghidra_callback_args
#define gPaintScreenCallbacks target_02202600
#define ClosePromptAndRestoreState target_021eca38
#define GetMessageString target_0200c3cc
#define ShowSizedPromptChoice2 target_02038a28
#define gMessageBank target_021a2760
#define InitTextStringBuffer target_0200c034
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define EnableGraphicsEditorLayerFlags target_021ecac0
#define gEditLock target_021a2c24
#define ShowButtonStateAndPlaySound target_02037bd4
#define ApplyGraphicsSelection target_021f1dd4
#define FreeTextStringBuffer target_0200c05c
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define GetObjectArtName target_02031018
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditFrame target_021a2c88
#define gGraphicsEditAnimation target_021a2c8c
#define gGraphicsEditTarget target_021a2c94
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* A member function pointer from the table at 02202600, passed by value. */
struct Key {
    u32 v[2];
};

#pragma always_inline on
/* The table entry with its this adjustment lowered by 0x70. */
static inline Key KeyAdj(const Key &k)
{
    Key r;
    r.v[0] = k.v[0];
    r.v[1] = k.v[1] - 0x70;
    return r;
}

/* The member function pointer table at 02202600 (entries used here). */
struct Table {
    u8 pad0[0x238];
    Key k238;
    u8 pad240[0x250 - 0x240];
    Key k250;
    Key k258;
    Key k260;
    Key k268;
    u8 pad270[0x4a0 - 0x270];
    Key k4a0;
    u8 pad4a8[0x4b8 - 0x4a8];
    Key k4b8;
    u8 pad4c0[0x4c8 - 0x4c0];
    Key k4c8;
};

/* A text buffer (InitTextStringBuffer); str is the expanded text. */
struct Text {
    u32 a;
    u8 *str;
    u8 rest[0x44];
};

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();

extern "C" {
s32 FinishGraphicsToolStep_021f4ea4(GraphicsEditor *);
void ShowButtonStateAndPlaySound(GraphicsEditor *, u32 *, int, int, int);
void ApplyGraphicsSelection(GraphicsEditor *);
void EnableGraphicsEditorLayerFlags(GraphicsEditor *);
void ClosePromptAndRestoreState(GraphicsEditor *);
u8 *GetMessageString(void *, int);
void ShowSizedPromptChoice2(GraphicsEditor *, u8 *, u8 *, int, Key, Key, Callback);
void InitTextStringBuffer(Text *);
void FreeTextStringBuffer(Text *);
void SetMessageArg(Text *, int, u32);
void ExpandTextMarkers(Text *, u8 *);
u32 GetObjectArtName(s32, s32, s32);
extern u8 gMessageBank[];
extern s32 gGraphicsEditObject;
extern s32 gEditLock; /* edit lock: 1 locks everything */
extern s32 gGraphicsEditFrame;
extern s32 gGraphicsEditAnimation;
extern u32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
extern GraphicsAppState gSaveManagerHigh;
extern Table gPaintScreenCallbacks;
}

/* Press handler that asks to confirm, probably before leaving the editor.
 * Ignored while a tool step is pending; finishes the step, and with
 * everything locked (gEditLock == 1) only calls
 * EnableGraphicsEditorLayerFlags. Otherwise opens a prompt in
 * tilemaps[9] whose message depends on the edit target: 0xE0014 for a
 * background, 0xE0015 for parts, 0xE001A with the animation name for an
 * object, 0xE0016 + slot for a record slot; each with its pair of
 * callbacks from the table at 02202600. */
extern "C" void ShowGraphicsEditorConfirmPrompt(GraphicsEditor *editor, u32 *button)
{
    Text text;

    if (FinishGraphicsToolStep_021f4ea4(editor) != 0)
        return;
    ShowButtonStateAndPlaySound(editor, button, editor->flag1CDCF, 1, 0);
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
    if (gEditLock == 1) {
        EnableGraphicsEditorLayerFlags(editor);
        return;
    }
    switch (gGraphicsEditTarget) {
    case GRAPHICS_EDIT_BACKGROUND:
        ShowSizedPromptChoice2(editor, (u8 *)&editor->tilemaps[9], GetMessageString(gMessageBank, 0xe0014), 0x200,
                        KeyAdj(gPaintScreenCallbacks.k268), KeyAdj(gPaintScreenCallbacks.k260), 0);
        ClosePromptAndRestoreState(editor);
        break;
    case GRAPHICS_EDIT_BACKGROUND_PART:
    case GRAPHICS_EDIT_OBJECT_PART:
    case GRAPHICS_EDIT_COMIC_PANEL_PART:
        ShowSizedPromptChoice2(editor, (u8 *)&editor->tilemaps[9], GetMessageString(gMessageBank, 0xe0015), 0x200,
                        KeyAdj(gPaintScreenCallbacks.k258), KeyAdj(gPaintScreenCallbacks.k250), 0);
        ClosePromptAndRestoreState(editor);
        break;
    case GRAPHICS_EDIT_OBJECT:
        InitTextStringBuffer(&text);
        SetMessageArg(&text, 3, GetObjectArtName((s32) gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation));
        ExpandTextMarkers(&text, GetMessageString(gMessageBank, 0xe001a));
        ShowSizedPromptChoice2(editor, (u8 *)&editor->tilemaps[9], text.str, 0x200,
                        KeyAdj(gPaintScreenCallbacks.k4c8), KeyAdj(gPaintScreenCallbacks.k4b8), 0);
        ClosePromptAndRestoreState(editor);
        FreeTextStringBuffer(&text);
        break;
    case GRAPHICS_EDIT_COMIC_PANEL:
        ShowSizedPromptChoice2(editor, (u8 *)&editor->tilemaps[9], GetMessageString(gMessageBank, gGraphicsEditFrame + 0xe0016), 0x200,
                        KeyAdj(gPaintScreenCallbacks.k238), KeyAdj(gPaintScreenCallbacks.k4a0), 0);
        ClosePromptAndRestoreState(editor);
        break;
    }
}
