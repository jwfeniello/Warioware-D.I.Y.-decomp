/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetDisplayTempoStub main_02034654_usa_call
#define DestructDisplayBase main_02034658_usa_call
#define GetTempoRatioForPitch main_02034698_usa_call
#define GetTrackPitchForPitch main_020346b8_usa
#define ConstructTempoTiming main_020346c0_usa_call
#define InitTempoTiming main_020346e8_usa_body
#define DestructTutorialScript main_020349dc_usa_call
#define DeleteTutorialScript main_02034a10_usa_call
#define LoadTutorialMessageBanks main_02034acc_usa_call
#define SetCanvasClipRect main_02035e20_usa_body
#define NNS_G2dTextCanvasInit main_0203734c_usa_body
#define SetDefaultBarTextFromButton main_02037c4c_usa_call
#define ShowButtonHint main_02037c78_usa_call
#define ShowDefaultButtonHint main_02037cb4_usa_call
#define ShowTimedButtonHint main_02037cf8_usa_call
#define ShowPassingButtonHint main_02037d3c_usa_call
#define GetMessageString target_0200c3cc
#define ShowTimedBarText target_0203956c
#define gTutorialScriptVtable target_020c1424
#define FreeHeapLocked target_0200274c
#define LoadMessageBank target_0200c2e0
#define GetTempoForPitch target_0203465c
#define ShowMessageBarText target_02039324
#define OperatorDelete_02002878 target_02002878
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/music.h"
#include "wwdiy/widget.h"

#define gMessageBank target_021a2760
extern MessageBank gMessageBank;
extern void *const gTutorialScriptVtable[];      /* CEventManager's vtable (RTTI name) */

void FreeHeapLocked(void *block);
void OperatorDelete_02002878(void *object);
void LoadMessageBank(MessageBank *messages, unsigned int bank);
const char *GetMessageString(MessageBank *messages, int message);
int GetTempoForPitch(int bpm, int pitch);
void target_020346e8(MicrogameTiming *timing, int step);   /* InitTempoTiming, below */
void ShowMessageBarText(SceneBase *scene, const char *text);
void ShowTimedBarText(SceneBase *scene, const char *text, int hold);
int _s32_div_f(int numerator, int denominator);

/* IPetitImp's vtable slots 7 (the tempo) and 0 (the destructor), gDisplayInterfaceVtable:
 * nothing to do for a display that does not override them. */
void SetDisplayTempoStub(void)
{
}

void DestructDisplayBase(void)
{
}

/* The tempo ratio a sequence is played at, 256 for 120 beats a minute: `bpm`
 * as GetTempoForPitch changes it for a song raised or lowered by `pitch`
 * semitones. */
int GetTempoRatioForPitch(int bpm, int pitch)
{
    return (u16)_s32_div_f(GetTempoForPitch(bpm, pitch) * DISPLAY_TEMPO_RATIO_ONE, MICROGAME_TEMPO_BASE);
}

/* The track pitch of `pitch` semitones, in the sound library's 64ths of a
 * semitone. The tempo does not count. */
int GetTrackPitchForPitch(int bpm, int pitch)
{
    return pitch * DISPLAY_SEMITONE;
}

/* The constructor of a song clock: no swing, 120 beats a minute, at the
 * start. */
MicrogameTiming *ConstructTempoTiming(MicrogameTiming *timing)
{
    timing->swingActive = 0;
    timing->swing = 0;
    timing->bpm = MICROGAME_DEFAULT_TEMPO;
    target_020346e8(timing, 0);
    return timing;
}

/* Puts the clock just before step `step`: at the end of the step before it, so
 * that the next SeekTempoTiming starts `step`. With swing the even steps are
 * long and the odd ones short. */
void InitTempoTiming(MicrogameTiming *timing, int step)
{
    int stepTime = MICROGAME_STEP_TIME;

    timing->position = step * MICROGAME_STEP_TIME;
    timing->step = step - 1;
    if (timing->swingActive != 0) {
        if ((timing->step & 1) != 0) {
            stepTime = TIMING_SWING_SHORT_STEP;
        } else {
            stepTime = TIMING_SWING_LONG_STEP;
        }
    }
    timing->stepTime = stepTime;
    timing->stepReached = 0;
}

/* The tutorial script as a C++ object: its first word is the vtable. */
#define SCRIPT_VTABLE(script) (*(void *const **)(script))

/* CEventManager's destructor and deleting destructor: they free the tutorial
 * file. */
TutorialScript *DestructTutorialScript(TutorialScript *script)
{
    SCRIPT_VTABLE(script) = gTutorialScriptVtable;
    if (script->commands != 0) {
        FreeHeapLocked(script->commands);
        script->commands = 0;
    }
    return script;
}

TutorialScript *DeleteTutorialScript(TutorialScript *script)
{
    SCRIPT_VTABLE(script) = gTutorialScriptVtable;
    if (script->commands != 0) {
        FreeHeapLocked(script->commands);
        script->commands = 0;
    }
    OperatorDelete_02002878(script);
    return script;
}

#define TUTORIAL_COMMON_BANK 0x19          /* the message bank every tutorial uses */

/* Loads what is said in the tutorial file that starts: the bank all tutorials
 * use, and the one of its lesson (MesgEvent*.bmg). */
void LoadTutorialMessageBanks(TutorialScript *script)
{
    script->messageBank = TUTORIAL_COMMON_BANK;
    switch (script->file) {
    case 0:                                /* TutG1_1.E */
        script->messageBank = 0x23;
        break;
    case 1:
        script->messageBank = 0x24;
        break;
    case 2:
        script->messageBank = 0x25;
        break;
    case 3:
        script->messageBank = 0x27;
        break;
    case 4:
    case 5:
        script->messageBank = 0x26;
        break;
    case TUTORIAL_FILE_SERIES_2 + 0:       /* TutG2_1.E */
        script->messageBank = 0x28;
        break;
    case TUTORIAL_FILE_SERIES_2 + 1:
    case TUTORIAL_FILE_SERIES_2 + 2:
        script->messageBank = 0x2A;
        break;
    case TUTORIAL_FILE_SERIES_2 + 3:
        script->messageBank = 0x2C;
        break;
    case TUTORIAL_FILE_SERIES_2 + 4:
    case TUTORIAL_FILE_SERIES_2 + 5:
    case TUTORIAL_FILE_SERIES_2 + 6:
    case TUTORIAL_FILE_SERIES_2 + 7:
        script->messageBank = 0x2B;
        break;
    case 14:                               /* TutG3_1.E */
        script->messageBank = 0x2D;
        break;
    case 15:
        script->messageBank = 0x2E;
        break;
    case 16:
        script->messageBank = 0x2F;
        break;
    case 17:
        script->messageBank = 0x31;
        break;
    case 18:
    case 19:
    case 20:
    case 21:
        script->messageBank = 0x30;
        break;
    case TUTORIAL_FILE_RECORD:
        script->messageBank = 0x32;
        break;
    case TUTORIAL_FILE_COMIC:
        script->messageBank = 0x33;
        break;
    case 24:                               /* TutSDemo1.E to 3: the shop's demos */
    case 25:
    case 26:
        script->messageBank = 0x3B;
        break;
    default:
        break;
    }
    LoadMessageBank(&gMessageBank, TUTORIAL_COMMON_BANK);
    LoadMessageBank(&gMessageBank, script->messageBank);
}

/* Limits drawing on a canvas to a rectangle, right and bottom exclusive. */
void SetCanvasClipRect(CanvasSurface *canvas, int left, int right, int top, int bottom)
{
    canvas->clipLeft = left;
    canvas->clipRight = right;
    canvas->clipTop = top;
    canvas->clipBottom = bottom;
}

/* NitroSystem: sets up a text canvas, a font on a character canvas. */
void NNS_G2dTextCanvasInit(SceneTextCanvas *text, SceneCharCanvas *canvas, const void *font,
                           int horizontalSpacing, int verticalSpacing)
{
    text->canvas = canvas;
    text->font = font;
    text->horizontalSpacing = horizontalSpacing;
    text->verticalSpacing = verticalSpacing;
}

/* The editors explain their tools and buttons on the message bar. The message
 * of a button is in its layout record (EditorButtonLayout.hint in
 * wwdiy/microgame_editor.h); `index` picks one of the messages that follow
 * it. */
typedef struct HintLayout {
    unsigned char pad0[0x10];
    int hint;                      /* 0x10 message, NO_HINT for none */
} HintLayout;
#define NO_HINT (-1)
#define BUTTON_HINT(button) (((const HintLayout *)(button)->layout)->hint)

/* Makes a button's message the one the bar shows when nothing else does,
 * without showing it yet. */
void SetDefaultBarTextFromButton(SceneBase *scene, const MenuSprite *button, int index)
{
    scene->barDefaultMessage = GetMessageString(&gMessageBank, BUTTON_HINT(button) + index);
}

/* Shows a button's message on the bar. */
void ShowButtonHint(SceneBase *scene, const MenuSprite *button, int index)
{
    int hint = BUTTON_HINT(button);

    if (hint != NO_HINT) {
        ShowMessageBarText(scene, GetMessageString(&gMessageBank, hint + index));
    }
}

/* Shows a button's message and makes it the one the bar returns to. */
void ShowDefaultButtonHint(SceneBase *scene, const MenuSprite *button, int index)
{
    int hint = BUTTON_HINT(button);

    if (hint != NO_HINT) {
        const char *text = GetMessageString(&gMessageBank, hint + index);

        scene->barDefaultMessage = text;
        ShowMessageBarText(scene, text);
    }
}

/* Shows a button's message for a while, then the usual one again: 6 frames a
 * character and `hold` more (ShowTimedBarText; a negative `hold` leaves it
 * up). */
void ShowTimedButtonHint(SceneBase *scene, const MenuSprite *button, int index, int hold)
{
    int hint = BUTTON_HINT(button);

    if (hint != NO_HINT) {
        ShowTimedBarText(scene, GetMessageString(&gMessageBank, hint + index), hold);
    }
}

/* The same without the extra frames; the bar's usual message is set to follow
 * it. */
void ShowPassingButtonHint(SceneBase *scene, const MenuSprite *button, int index)
{
    int hint = BUTTON_HINT(button);

    if (hint != NO_HINT) {
        ShowTimedBarText(scene, GetMessageString(&gMessageBank, hint + index), 0);
        scene->barPendingMessage = scene->barDefaultMessage;
    }
}
