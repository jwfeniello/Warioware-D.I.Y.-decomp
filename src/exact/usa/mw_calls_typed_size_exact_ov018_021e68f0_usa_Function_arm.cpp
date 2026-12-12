/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleSoundSubPanel ov018_021e68f0_usa_Function
#define StartWidgetMotionDefault target_0200d75c
#define PlaySoundEffect target_02005ba4
#define UpdateAnimationTimer target_0200d814
#define gMusicEditTrack target_021a2c48
#define SetSpriteAnimationIndex target_0200aa2c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define AnimatePromptText target_0203956c
#define ActivateButtonAndPlaySound target_02037bd4
#define UpdateTrackSelectorSprite target_021eadfc
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef short s16;
#include "wwdiy/music_editor.h"

extern "C" {
extern u8 gMessageBank[];
extern s32 gMusicEditTrack;
extern MusicCallback target_02207820[]; /* member-function table */
s32 GetMessageString(void *p, int id);
void AnimatePromptText(void *self, int v, int z);
void PlaySoundEffect(void *p, int v);
void ActivateButtonAndPlaySound(void *self, int a, int b, int c, int d);
void UpdateAnimationTimer(void *p);
void StartWidgetMotionDefault(void *p, int a, int b, int c, int d, int e);
void UpdateTrackSelectorSprite(void *self);
void SetEntryAnimation(void *p, int a, int b);
void SetSpriteAnimationIndex(void *p, s16 v);
void SetControlVisibility(void *p, int on);
}

/* motionFlags as bits: bit 0 is read as a bitfield, as in the matched
 * translation. */
struct Bits { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 3; };
#define SETBIT0(widget, m) ((widget)->motionFlags = ((widget)->motionFlags & ~1) | (m))
#define SAY(id) AnimatePromptText(editor, GetMessageString(gMessageBank, (id)), 0)

#define SOUND_REFUSED 3
#define SOUND_PANEL_OPEN 8

/* Opens or closes the sound sub panel: toggles bit 0 of motionFlags of
 * panelWidgets[0], [2] and [1] and, unless the selection or microphone
 * tool is chosen, of widgets314C[3]-[5] (the track settings sprites).
 * Does nothing while panelWidgets[3].busy is set. Refused with a prompt
 * (message 0x130055 / 0x130056) and sound 3 when closing with the
 * microphone tool, or when pressed by a button while trackListShift is 1
 * and the rhythm track is edited. When closing, the three panel widgets
 * slide to y = 70 - 13 * trackListShift. Also sets the panel's track
 * icons, shows panelWidgets[1] and gives panelWidgets[0] table entry 31 as
 * its callback5C. `button` is 0 when not called from a button press. */
extern "C" void ToggleSoundSubPanel(NoteEditor *editor, int button)
{
    MusicWidget *a = &editor->panelWidgets[0];
    MusicWidget *b = &editor->panelWidgets[2];
    MusicWidget *c = &editor->panelWidgets[1];
    MusicWidget *p, *q, *r;
    int newBit;
    u32 m;
    s16 h;
    s16 tool;

    newBit = !((Bits *)&a->motionFlags)->b0;
    if (editor->panelWidgets[3].busy)
        return;
    if (!newBit && editor->toolGroup.selected == NOTE_TOOL_MICROPHONE) {
        SAY(0x130055);
        PlaySoundEffect(&editor->soundEffects, SOUND_REFUSED);
        return;
    }
    if (button != 0 && editor->trackListShift == 1 && gMusicEditTrack == MUSIC_RHYTHM_TRACK) {
        SAY(0x130056);
        PlaySoundEffect(&editor->soundEffects, SOUND_REFUSED);
        return;
    }
    if (button != 0)
        ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
    if (newBit) {
        if (button != 0) {
            SAY(0x130000);
            PlaySoundEffect(&editor->soundEffects, SOUND_PANEL_OPEN);
        }
    } else {
        h = (s16)(70 - editor->trackListShift * 13);
        UpdateAnimationTimer(a->motion);
        UpdateAnimationTimer(b->motion);
        UpdateAnimationTimer(c->motion);
        StartWidgetMotionDefault(a->motion, 0, -1, 0, 0, 4);
        StartWidgetMotionDefault(a->motion, 8, -1, 0, h, 0);
        StartWidgetMotionDefault(b->motion, 0, -1, 0, 0, 4);
        StartWidgetMotionDefault(b->motion, 8, -1, 0, h, 0);
        StartWidgetMotionDefault(c->motion, 0, -1, 0, 0, 4);
        StartWidgetMotionDefault(c->motion, 8, -1, 0, h, 0);
        UpdateTrackSelectorSprite(editor);
        if (button != 0)
            SAY(0x130059);
        SetEntryAnimation(&editor->panelWidgets[1], 0, 0);
    }
    SetSpriteAnimationIndex(editor->panelWidgets[3].image, 0x10a);
    SetSpriteAnimationIndex(editor->panelWidgets[4].image, (s16)(gMusicEditTrack * 3 + 0x115));
    SetControlVisibility(&editor->panelWidgets[1], 1);

    m = newBit & 1;
    a->flags |= 0x80;
    SETBIT0(a, m);
    SETBIT0(b, m);
    SETBIT0(c, m);
    {
        MusicCallback callback = target_02207820[31];
        callback.word[1] -= 0x70;
        a->callback5C.word[0] = callback.word[0];
        a->callback5C.word[1] = callback.word[1];
    }
    p = &editor->widgets314C[3];
    q = &editor->widgets314C[4];
    r = &editor->widgets314C[5];
    p->flags |= 0x80;
    q->flags |= 0x80;
    r->flags |= 0x80;
    tool = editor->toolGroup.selected;
    if (tool != NOTE_TOOL_SELECT && tool != NOTE_TOOL_MICROPHONE) {
        SETBIT0(p, m);
        SETBIT0(q, m);
        SETBIT0(r, m);
    }
}
