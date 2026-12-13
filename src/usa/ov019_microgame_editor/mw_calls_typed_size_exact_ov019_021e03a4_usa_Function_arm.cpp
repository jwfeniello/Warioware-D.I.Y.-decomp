/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicrogameEditorFrame ov019_021e03a4_usa_Function
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define AdvanceSequenceCounter target_02001c50
#define ReleaseImageBuffer target_01ff8364
#define SetControlVisibility target_0200ea20
#define DecrementCounter_02039d1c target_02039d1c
#define IncrementCounter target_02039d4c
#define gMessageBank target_021a2760
#define gSaveManagerHigh target_021cad24
#define UpdateMicrogameInputAndSimulation target_01ffae8c
#define SetEntryAnimationIfChanged target_02011994
#define IsMicrogameEndDelayElapsed target_01ffd368
#define IsMicrogameTimeUp target_01ffd2b8
#define CloseEditorPreview target_021e40ac
#define IsNewRuleLocked target_022063dc
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define UpdatePreviewTimeDisplay target_021e9c3c
#define DrawNextMessageGlyph target_02039198
#define NNS_SndPlayerSetVolume target_0208c368
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame_editor.h"

extern "C" {
extern u8 target_0219f010[];
extern u8 gMessageBank[];
extern u8 gSaveManagerHigh[];
void AdvanceSequenceCounter(EditorStateMachine *p, u32 v);
void ReleaseImageBuffer(void *p);
void UpdateMicrogameInputAndSimulation(MicrogameRuntime *p);
void SetControlVisibility(EditorControl *p, int v);
void SetEntryAnimationIfChanged(EditorControl *p, int a, int b);
int IsMicrogameEndDelayElapsed(MicrogameRuntime *p);
int IsMicrogameTimeUp(MicrogameRuntime *p);
void CloseEditorPreview(MicrogameEditor *o, EditorControl *p);
int IsNewRuleLocked(MicrogameEditor *o);
u32 GetMessageString(u8 *p, u32 id);
void SetPromptTextImmediate(MicrogameEditor *o, u32 v);
void UpdatePreviewTimeDisplay(MicrogameEditor *o);
void DrawNextMessageGlyph(MicrogameEditor *o);
void NNS_SndPlayerSetVolume(void *p, s32 v);
int GetSpriteTileNumber(void *p);
void QueueCanvasToVramDmaCopy(void *p, int a, int b, int c, int d);
int DecrementCounter_02039d1c(MicrogameEditor *o);
void IncrementCounter(MicrogameEditor *o, int v);
}

/* The scene control's vtable; slot 3 is its per-frame update. */
struct VIface {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(u32 arg);
};

/* Probably the frame time (AdvanceSequenceCounter adds it): a member of the
 * scene's virtual base, found through the
 * base offset at vtable[-3]. */
#define VBASE_FIELD(o) (*(u32 *)((u8 *)(o) + (*(s32 **)(o))[-3] + 0x1c))

/* Volume of sound29E8, probably the editor music (musicVolume): 0-127 in
 * steps of 4. */
#define MUSIC_VOLUME_STEP 4
#define MUSIC_VOLUME_MAX 0x7f
#define MUSIC_VOLUME_LOW 0x3f
/* Game words at 0xEA6C; [2] counts the frames spent editing, up to
 * 648000 (3 hours at 60 frames a second). */
#define GAME_EDIT_TIME 0xea6c
#define MAX_EDIT_FRAMES 0x9e340

/* Runs one frame of the editor: steps the state machine, releases images
 * 2848[1] and [0], and, unless the preview is paused, runs a frame of the
 * preview, shows the result marker (controls6488[6]: won or lost) and,
 * once the end delay is over, stores `won` in pad2B764, closes the preview
 * and (when the lesson lock allows) shows message 0x150017. Then updates
 * the scene control and the prompt text, fades the music (sound29E8): to
 * 0 while byte 0xD3 of data_0219f010 is set, to 63 in states 60 and 61,
 * up to 127
 * when the preview is paused or its time is up, else to 0. While paused,
 * animates the art button 16 sprite from image 2848[3] (16 frames of 0x400
 * bytes, on both screens). Finally, when DecrementCounter_02039d1c returns
 * nonzero, counts an editing frame in the game (GAME_EDIT_TIME), and calls
 * IncrementCounter(editor, 0). */
extern "C" void UpdateMicrogameEditorFrame(MicrogameEditor *editor)
{
    AdvanceSequenceCounter(&editor->state, VBASE_FIELD(editor));
    ReleaseImageBuffer(editor->images2848[1]);
    ReleaseImageBuffer(editor->images2848[0]);

    if (editor->runtime.paused == 0) {
        UpdateMicrogameInputAndSimulation(&editor->runtime);
        /* cursorShown is read as unsigned; the signed field alone compiles
         * differently (ldrsb). */
        if ((u8)editor->cursorShown != 0) {
            if (editor->runtime.won != 0 || editor->runtime.lost != 0) {
                SetControlVisibility(&editor->controls6488[6], 1);
                SetEntryAnimationIfChanged(&editor->controls6488[6], 0, editor->runtime.lost);
            } else {
                SetControlVisibility(&editor->controls6488[6], 0);
            }
        }
        if (IsMicrogameEndDelayElapsed(&editor->runtime) != 0) {
            editor->pad2B764 = editor->runtime.won;
            CloseEditorPreview(editor, editor->controls56C0);
            if (IsNewRuleLocked(editor) == 0)
                SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 0x150017));
        }
        UpdatePreviewTimeDisplay(editor);
    }

    {
        ((VIface *)&editor->control)->f3(VBASE_FIELD(editor));
    }
    DrawNextMessageGlyph(editor);

    if (target_0219f010[0xd3] != 0) {
        editor->musicVolume -= MUSIC_VOLUME_STEP;
        if (editor->musicVolume < 0)
            editor->musicVolume = 0;
    } else if ((u32)(editor->state.current - 60) <= 1) {
        editor->musicVolume -= MUSIC_VOLUME_STEP;
        if (editor->musicVolume < MUSIC_VOLUME_LOW)
            editor->musicVolume = MUSIC_VOLUME_LOW;
    } else if (IsMicrogameTimeUp(&editor->runtime) != 0 || editor->runtime.paused != 0) {
        editor->musicVolume += MUSIC_VOLUME_STEP;
        if (editor->musicVolume > MUSIC_VOLUME_MAX)
            editor->musicVolume = MUSIC_VOLUME_MAX;
    } else {
        editor->musicVolume -= MUSIC_VOLUME_STEP;
        if (editor->musicVolume < 0)
            editor->musicVolume = 0;
    }
    NNS_SndPlayerSetVolume(editor->sound29E8, editor->musicVolume);

    if (editor->runtime.paused != 0) {
        int y = GetSpriteTileNumber(editor->artButtons[16].image) << 7;
        /* (time / 4) % 16, times 0x400 */
        int x = (int)((u32)((editor->control.time / 4096 / 4) << 28) >> 18);
        QueueCanvasToVramDmaCopy(editor->images2848[3], 0x18, x, y, 0x400);
        QueueCanvasToVramDmaCopy(editor->images2848[3], 0x18, x, y + 0x400, 0x400);
        QueueCanvasToVramDmaCopy(editor->images2848[3], 0x28, x, y, 0x400);
        QueueCanvasToVramDmaCopy(editor->images2848[3], 0x28, x, y + 0x400, 0x400);
    }

    if (DecrementCounter_02039d1c(editor) != 0) {
        u32 *counter = (u32 *)(*(u8 **)(gSaveManagerHigh + 0xb2c) + GAME_EDIT_TIME);
        if (counter[2] < MAX_EDIT_FRAMES)
            counter[2]++;
    }
    IncrementCounter(editor, 0);
}
