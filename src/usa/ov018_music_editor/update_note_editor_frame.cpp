#include "wwdiy/menu_ui.h"
#include "wwdiy/music.h"
#include "wwdiy/music_editor.h"
#include "wwdiy/scene.h"
#include "wwdiy/canvas.h"
#include "wwdiy/key_input.h"
#include "wwdiy/mic_input.h"
#include "wwdiy/scene_manager.h"
#include "wwdiy/save.h"
#include "generated/member_callback.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The scene as the receiver of its callbacks, as in init_note_editor_scene.cpp:
 * its control base, at 0x38. */
struct SceneHead {
  u8 pad[0x38];
};
struct SceneControlBase {
  u8 entry;
};
struct NoteScene : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (NoteScene::*NoteStep)();
#define NOTE_STEP(index) static_cast<ControlStep>(((NoteStep *)gNoteEditorCallbacks)[index])
#define SET_STEP(field, index) (*(ControlStep *)&(field) = NOTE_STEP(index))

/* The scene's control seen through its virtual functions. */
struct ControlVirtuals {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void Update(int frameTime);
};

struct TouchPoint {
  u16 x, y, touching;
};

/* Statistics of the creation being edited (0xEA6C in a game file). */
struct EditStats {
  int unknown0;
  u32 musicFrames; /* frames spent in the note editor, stops at an hour */
};

extern "C" {
void StartAnimatedSoundNotes(NoteEditor *);
void SetControlVisibility(void *control, u8 visible);
void FillCanvas(void *canvas, int color);
void DrawDashedCanvasRectangle(void *canvas, int left, int top, int right, int bottom, int colorA, int colorB, int *phase);
void QueueTileLayerUpload(void *layer);
void ConfigureScoreWindow(NoteEditor *);
void PlaySoundEffect(MusicSound *, int sound);
void ScrollScorePageRight(NoteEditor *);
void ScrollScorePageLeft(NoteEditor *);
void ClampInt_021de4e0(int *value, int low, int high);
void SelectMusicEditorTrack(NoteEditor *, int track);
void SetSpriteAnimationIndex(void *image, short animation);
void SeekTempoTiming(MusicTiming *, int elapsed);
void UpdatePlayheadSprites(NoteEditor *);
void InitTempoTiming(MusicTiming *, int step);
void SetEntryAnimation(MusicWidget *, int frame, int animation);
void ClearMotion(void *motion);
void PushShownMotionKeyframe(void *motion, u16 time, short animation, short x, short y, u8 curve);
void PushAnimationChangeKeyframe(void *motion, u16 time, short animation);
void SelectSoundPanelEntry_021e50c4(NoteEditor *, MusicWidget *);
void ShowMessageBarText(NoteEditor *, const char *text);
const char *GetMessageString(void *bank, int message);
void ShowTimedBarText(NoteEditor *, const char *text, int hold);
void CopyTilemapRectangle(BgLayer *, unsigned x, unsigned y, unsigned width, unsigned height, MusicImage *,
                          unsigned sourceX, unsigned sourceY);
void NNS_SndPlayerSetVolume(MusicSound *, int volume);
u8 GetSungNote(void *mic, unsigned frames);
int RandomRangeInclusive_01ff80b4(void *random, int low, int high);
void RefreshScoreNoteSprites(NoteEditor *);
void RefreshPatternOverview(NoteEditor *);
void PlayMelodicTrackNote(NoteEditor *, int player, int track, int note, u8 animate, u8 solo);
void PlayDrumTrackNote(NoteEditor *, int player, int note, u8 animate, u8 solo);
TouchPoint *GetTouchHistoryEntry(TouchInput *, int age);
void StopSoundPlayer(MusicSound *, int fadeFrames);
void UpdateMicPitchLevel(void *mic);
void DrawNextMessageGlyph(NoteEditor *);
void UpdatePromptPaletteCycle(NoteEditor *, int target, int frameTime);
void ResetEditorIdleTimer(NoteEditor *);
int CountDownIdleTimer(NoteEditor *);
void IncrementCounter(NoteEditor *, int kind);
extern u8 gLid[];
extern u8 gNoteEditorCallbacks[];
extern u8 target_0219f010[]; /* byte 0xD0: sound is on */
extern u8 gMessageBank[], gRandom[];
extern int gEditLock;
extern int gMusicEditTrack; /* 0-3 melodic, 4 rhythm */
extern int gMusicEditOption, gMusicEditPatternIndex;
extern int gMusicEditTempo; /* -1 for the song of a game */
extern MusicSong *gMusicEditSong;
extern EditStats *target_021a2c4c; /* null for none */
extern u8 gMusicEditorMode;        /* not 0: only the edited track plays */
extern KeyInput gKeyInput;
extern MemberCallbackRecord gNoCallback;
}

#define NO_CALLBACK(field) (*(MemberCallbackRecord *)&(field) = gNoCallback)
/* A member of the scene's virtual base, found through the vtable. */
#define FRAME_FIELD(offset) (*(int *)((u8 *)editor + *(int *)(*(u8 **)editor - 0xC) + (offset)))
#define FRAME_TIME FRAME_FIELD(0x1C)  /* 20.12 */
#define SCENE_CLOCK FRAME_FIELD(0x18) /* 20.12, probably the time since the start */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))
#define MIC ((MicInput *)editor->micInput)
#define LOCKED(control) (MENU_CONTROL_BITS(control)->locked)

/* D-pad and buttons: each direction works on both sides of the stylus. */
#define KEY_A 0x001
#define KEY_B 0x002
#define KEY_RIGHT 0x010
#define KEY_LEFT 0x020
#define KEY_UP 0x040
#define KEY_DOWN 0x080
#define KEY_X 0x400
#define KEY_Y 0x800
#define KEYS_TRACK (KEY_UP | KEY_DOWN | KEY_X | KEY_B)

#define TOOL (editor->toolGroup.selected) /* enum NoteTool */
/* The step being played; negative during the microphone's count-in, which
 * starts at -20, and MUSIC_STEPS at the end of the pattern. */
#define STEP (editor->timing.step)
#define STEPS_PER_BEAT 4
#define PATTERN gMusicEditSong->patterns[gMusicEditPatternIndex]
#define BLEND_MAX 12
#define BLINK_TIME 0x1E000    /* 30 frames */
#define BLINK_SHOWN 0xA000    /* 10 frames */
#define LAST_PAGE (MUSIC_STEPS - NOTE_EDITOR_VISIBLE_STEPS)

/* editor->overview: the playhead, a copy of it that slides off the end, and
 * the marks of the notes played on each track. */
#define PLAYHEAD 2
#define PLAYHEAD_GHOST 3
#define TRACK_MARKS 44
#define TRACK_MARK_X(step) ((step) * 6 + 35)
/* The playhead looks different per kind of song and with the microphone. */
#define BY_KIND(microphone, record, game) \
  (TOOL == NOTE_TOOL_MICROPHONE ? (microphone) : gMusicEditOption == 1 ? (record) : (game))
#define PLAYHEAD_FRAME BY_KIND(6, 3, 0) /* +1 playing, +2 a note plays */
#define PLAYHEAD_ANIMATION BY_KIND(150, 147, 144)

#define TRACK_CURSOR_ANIMATION 0x110  /* +1 while a key for another track is held */
#define NOTE_PLAYED_ANIMATION 50      /* + 2 * track */
#define DRUM_PLAYED_ANIMATION 152     /* + drum */

#define SOUND_COUNT_4 69              /* the four sounds of the count-in */
#define SOUND_COUNT_3 70
#define SOUND_COUNT_2 71
#define SOUND_COUNT_1 72
#define SOUND_BEAT 73
#define SOUND_PAGE 80
#define MESSAGE_HUMMING_RECORDED 0x130062 /* "Humming recorded!" */

#define MIC_FIRST_NOTE 43             /* the note number of slot 0, a G */
#define MIC_FRAMES 8                  /* frames a sung note has to last */
#define MIC_LIGHTS 2                  /* widgets1AC04[2]-[9] light up in turn */

#define SCREEN_HEIGHT 192
#define FX(value) ((value) << 12)     /* 20.12 */
#define MAX_EDIT_FRAMES 216000        /* an hour */
#define STILL_FRAMES 12

#pragma always_inline on
/* The pattern being edited. Written as a function: used directly, the
 * address of a note is added up in another order. */
static inline MusicPattern &EditedPattern(MusicSong *song) { return song->patterns[gMusicEditPatternIndex]; }
static inline int TouchX(TouchInput *input, int age) { return GetTouchHistoryEntry(input, age)->x; }
static inline int TouchY(TouchInput *input, int age) { return GetTouchHistoryEntry(input, age)->y; }

/* Frame update of the note editor.
 *
 * Opening the console's lid makes the keyboard's notes fly about
 * (StartAnimatedSoundNotes) if nothing else is going on. Then come the glow
 * of the selection, the blinking drawn note, the selection's dashed outline
 * and the buttons: left and right turn the score's page, up and down change
 * the track.
 *
 * While the song plays, every new step shows and plays the notes of all
 * tracks at that step. With the microphone tool it starts with five beats
 * of count-in, and from step 0 the note sung at each step goes straight into
 * the pattern: a new note is written where the pitch changes or the singer
 * started again, else the step is left empty, so that a long note is stored
 * once. At the end of the pattern the song starts over. */
extern "C" void UpdateNoteEditorFrame(NoteEditor *editor) {
  if (((LidState *)gLid)->opened && gEditLock != 3 && !LOCKED(&((SceneBase *)editor)->control) && gMusicEditTrack != 4 &&
      TOOL != NOTE_TOOL_MICROPHONE && !LOCKED(&editor->listControl21CD4) && !editor->listControl21C0C.held &&
      !editor->listControl21CD4.held && !editor->panelWidgets[0].held && !MENU_CONTROL_BITS(&editor->noteLabel)->visible)
    StartAnimatedSoundNotes(editor);

  int keys = gKeyInput.enabled ? gKeyInput.held : 0;
  int pressed = gKeyInput.enabled ? gKeyInput.repeated : 0;

  int blendStep = editor->blendStep;
  if (blendStep) {
    int old = editor->blendLevel;
    editor->blendLevel += blendStep;
    if (editor->blendLevel < 0)
      editor->blendLevel = 0;
    if (editor->blendLevel > BLEND_MAX)
      editor->blendLevel = BLEND_MAX;
    if (editor->blendLevel == old)
      editor->blendStep = 0;
    /* The blend registers of the main screen, the last one 4 bytes into the
     * next record (ScreenSettings.blend): brightness for the select tool's
     * window, else the two layers' weights. */
    if (TOOL == NOTE_TOOL_SELECT) {
      SCREEN_WORD(SCREEN_MAIN, 0x12C) = editor->blendLevel;
    } else {
      gScreens[SCREEN_MAIN].blend[3] = editor->blendLevel;
      SCREEN_WORD(SCREEN_MAIN, 0x128) = 16 - editor->blendLevel;
    }
    SCREEN_WORD(SCREEN_SUB, 0x12C) = editor->blendLevel;
  }

  gScreens[SCREEN_MAIN].bgScroll[2][0] = editor->firstVisibleStep * NOTE_EDITOR_STEP_WIDTH;
  editor->blinkTime += FRAME_TIME;
  if (editor->blinkTime >= BLINK_TIME)
    editor->blinkTime -= BLINK_TIME;
  if (editor->drawSprite)
    SetControlVisibility(editor->drawSprite, editor->blinkTime <= BLINK_SHOWN);

  switch (editor->selectState) {
  case NOTE_SELECT_STRETCHING:
  case NOTE_SELECT_SELECTED:
  case NOTE_SELECT_MOVING:
    int phase; /* moves the dashes along */
    phase = SCENE_CLOCK >> 12;
    FillCanvas(editor->imageBuffer, 0);
    int left = editor->selectLeft;
    int top = editor->selectTop;
    int right = editor->selectRight - 1;
    int bottom = editor->selectBottom - 1;
    left += editor->moveX;
    top += editor->moveY;
    right += editor->moveX;
    bottom += editor->moveY;
    DrawDashedCanvasRectangle(editor->imageBuffer, left + 1, top, right, bottom, 1, 12, &phase);
    QueueTileLayerUpload(editor->object2BE6C);
    ConfigureScoreWindow(editor);
    break;
  }

  if (!LOCKED(&((SceneBase *)editor)->control) && !LOCKED(&editor->list3074) && editor->drawStep == -1 &&
      TOOL != NOTE_TOOL_MICROPHONE && !editor->panelWidgets[0].held) {
    int dx = 0;
    int dy = 0;
    if ((pressed & KEY_RIGHT) || (pressed & KEY_A))
      dx++;
    if ((pressed & KEY_LEFT) || (pressed & KEY_Y))
      dx--;
    if ((pressed & KEY_UP) || (pressed & KEY_X))
      dy--;
    if ((pressed & KEY_DOWN) || (pressed & KEY_B))
      dy++;

    if (dx == 1) {
      NO_CALLBACK(editor->callback94);
      if (editor->firstVisibleStep < LAST_PAGE) {
        PlaySoundEffect(&editor->soundEffects, SOUND_PAGE);
        ScrollScorePageRight(editor);
      }
    }
    if (dx == -1) {
      NO_CALLBACK(editor->callback94);
      if (editor->firstVisibleStep > 0) {
        PlaySoundEffect(&editor->soundEffects, SOUND_PAGE);
        ScrollScorePageLeft(editor);
      }
    }
    /* With the track list shifted the rhythm track can't be left. */
    if (editor->trackListShift == 0 || gMusicEditTrack != 4) {
      if (dy == -1) {
        int track = gMusicEditTrack - 1;
        ClampInt_021de4e0(&track, 0, 4 - editor->trackListShift);
        SelectMusicEditorTrack(editor, track);
        SetSpriteAnimationIndex(editor->panelWidgets[2].image, TRACK_CURSOR_ANIMATION);
      }
      if (dy == 1) {
        int track = gMusicEditTrack + 1;
        ClampInt_021de4e0(&track, 0, 4 - editor->trackListShift);
        SelectMusicEditorTrack(editor, track);
        SetSpriteAnimationIndex(editor->panelWidgets[2].image, TRACK_CURSOR_ANIMATION);
      }
    }
    if (keys & KEYS_TRACK)
      SetSpriteAnimationIndex(editor->panelWidgets[2].image, TRACK_CURSOR_ANIMATION + 1);
    else
      SetSpriteAnimationIndex(editor->panelWidgets[2].image, TRACK_CURSOR_ANIMATION);
  }

  if (editor->playState == 1) {
    SeekTempoTiming(&editor->timing, FRAME_TIME);
    UpdatePlayheadSprites(editor);
    if (editor->timing.stepReached) {
      if (STEP == MUSIC_STEPS) {
        /* The end: back to the start. A copy of the playhead slides off to
         * the right; a recording ends here. */
        InitTempoTiming(&editor->timing, 0);
        SetEntryAnimation(&editor->overview[PLAYHEAD], 0, PLAYHEAD_FRAME + 1);
        SetEntryAnimation(&editor->overview[PLAYHEAD_GHOST], 0, PLAYHEAD_FRAME);
        SetControlVisibility(&editor->overview[PLAYHEAD_GHOST], 1);
        editor->overview[PLAYHEAD_GHOST].x = editor->overview[PLAYHEAD].x;
        editor->overview[PLAYHEAD_GHOST].y = editor->overview[PLAYHEAD].y;
        ClearMotion(editor->overview[PLAYHEAD_GHOST].motion);
        PushShownMotionKeyframe(editor->overview[PLAYHEAD_GHOST].motion, 0, -1, 0, 0, 1);
        PushShownMotionKeyframe(editor->overview[PLAYHEAD_GHOST].motion, 90, -1, 72, 0, 0);
        if (TOOL == NOTE_TOOL_MICROPHONE) {
          SelectSoundPanelEntry_021e50c4(editor, &editor->widgets314C[2]);
          ShowMessageBarText(editor, 0);
          ShowTimedBarText(editor, GetMessageString(gMessageBank, MESSAGE_HUMMING_RECORDED), 0);
        }
      } else {
        if (TOOL == NOTE_TOOL_MICROPHONE) {
          if (STEP == -STEPS_PER_BEAT)
            SetControlVisibility(&editor->widgets1A84C[0], 0);
          if (STEP == 0) {
            /* The recording starts: its panel replaces the count-in, and
             * three particles fly off, turning away from each other. */
            CopyTilemapRectangle(gBgLayers, 3, 1, 24, 19, &editor->images[12], 3, 1);
            SetControlVisibility(&editor->list1A774, 0);
            SetControlVisibility(&editor->list1AB2C, 1);
            for (int row = 0; row < 2; row++) {
              for (int i = 0; i < 3; i++) {
                short engine = row == 0 ? GRAPHICS_MAIN_ENGINE : GRAPHICS_SUB_ENGINE;
                editor->particles[row][i].x = FX((i - 1) * 28 + 124);
                editor->particles[row][i].y = row == 0 ? FX(92) : FX(92 + SCREEN_HEIGHT);
                editor->particles[row][i].angle = FX(i * 0x800 - 0x800);
                editor->particles[row][i].angularSpeed = FX((1 - i) * -3);
                editor->particles[row][i].angularAcceleration = FX(i * 4 - 4);
                editor->particles[row][i].speed = FX(8);
                editor->particles[row][i].acceleration = FX(1) / 8;
                SetControlVisibility(&editor->particles[row][i], 1);
                editor->particles[row][i].widget.target = engine | GRAPHICS_OBJ;
                SET_STEP(editor->callback94, NOTE_CB_PARTICLES);
              }
            }
          }
        }

        if (STEP % STEPS_PER_BEAT == 0) {
          if (TOOL == NOTE_TOOL_MICROPHONE) {
            if (STEP != -5 * STEPS_PER_BEAT) {
              PlaySoundEffect(&editor->soundEffects, SOUND_BEAT);
              NNS_SndPlayerSetVolume(&editor->soundEffects, 16);
            }
            if (STEP == -1 * STEPS_PER_BEAT)
              PlaySoundEffect(&editor->soundEffects, SOUND_COUNT_1);
            if (STEP == -2 * STEPS_PER_BEAT)
              PlaySoundEffect(&editor->soundEffects, SOUND_COUNT_2);
            if (STEP == -3 * STEPS_PER_BEAT)
              PlaySoundEffect(&editor->soundEffects, SOUND_COUNT_3);
            if (STEP == -4 * STEPS_PER_BEAT)
              PlaySoundEffect(&editor->soundEffects, SOUND_COUNT_4);
          } else {
            int beat = STEP / STEPS_PER_BEAT;
            if (beat >= 0 && beat < MUSIC_BEATS)
              SetEntryAnimation(&editor->beatWidgets[beat], 0, 1);
          }
        }

        if (STEP >= 0) {
          for (int i = 0; i < MUSIC_TRACKS; i++)
            SetControlVisibility(&editor->overview[i + TRACK_MARKS], 0);
          if (TOOL == NOTE_TOOL_MICROPHONE && gMusicEditTrack != 4) {
            int note = GetSungNote(editor->micInput, MIC_FRAMES);
            if (note) {
              note -= MIC_FIRST_NOTE;
              ClampInt_021de4e0(&note, 0, MUSIC_NOTE_SLOTS - 1);
              int step = STEP;
              if (step == 0 || note != editor->lastSungNote || (MIC->tracker.noteStarted && MIC->tracker.note)) {
                PATTERN.notes[gMusicEditTrack][step] = note;
                editor->lastSungNote = note;
                SetEntryAnimation(&editor->widgets1AC04[1], 0, 1);
                int light = STEP;
                int color = RandomRangeInclusive_01ff80b4(gRandom, 0, 1);
                SetEntryAnimation(&editor->widgets1AC04[light % 8 + MIC_LIGHTS], 1, color);
              } else {
                PATTERN.notes[gMusicEditTrack][step] = MUSIC_NO_NOTE;
              }
            } else {
              editor->lastSungNote = -1;
              PATTERN.notes[gMusicEditTrack][STEP] = MUSIC_NO_NOTE;
            }
            RefreshScoreNoteSprites(editor);
            RefreshPatternOverview(editor);
          }
        }

        if (STEP >= 0) {
          int played = 0;
          for (int track = 0; track < MUSIC_MELODIC_TRACKS; track++) {
            if (TOOL == NOTE_TOOL_MICROPHONE && gMusicEditTrack == track)
              continue;
            if (gMusicEditorMode != 0 && editor->settingsOpen == 0 && gMusicEditTrack != track)
              continue;
            SetControlVisibility(&editor->overview[track + TRACK_MARKS], 0);
            int note = EditedPattern(gMusicEditSong).notes[track][STEP];
            if (note == MUSIC_NO_NOTE)
              continue;
            played = 1;
            if (editor->value22C00 == 0 && target_0219f010[0xD0])
              PlayMelodicTrackNote(editor, track + 11, track, note, 1, 0);
            editor->overview[track + TRACK_MARKS].x = TRACK_MARK_X(STEP);
            SetControlVisibility(&editor->overview[track + TRACK_MARKS], 1);
            SetEntryAnimation(&editor->overview[track + TRACK_MARKS], 0, 1);
            /* The image's address is added after indexing here and below;
             * noteSprites[...].image compiles differently. */
            if (gMusicEditTrack == track)
              SetSpriteAnimationIndex((u8 *)&editor->noteSprites[STEP] + 0xC8 /* image */,
                                      gMusicEditTrack * 2 + NOTE_PLAYED_ANIMATION);
          }
          if (gMusicEditorMode == 0 || editor->settingsOpen != 0 || gMusicEditTrack == 4) {
            for (int row = 0; row < MUSIC_DRUM_ROWS; row++) {
              int drum = EditedPattern(gMusicEditSong).drums[row][STEP];
              if (drum == MUSIC_NO_NOTE)
                continue;
              played = 1;
              if (editor->value22C00 == 0 && target_0219f010[0xD0])
                PlayDrumTrackNote(editor, 15, drum, 1, 0);
              editor->overview[4 + TRACK_MARKS].x = TRACK_MARK_X(STEP);
              SetControlVisibility(&editor->overview[4 + TRACK_MARKS], 1);
              SetEntryAnimation(&editor->overview[4 + TRACK_MARKS], 0, 1);
              if (gMusicEditTrack == 4)
                SetSpriteAnimationIndex((u8 *)&editor->noteSprites[STEP + row * MUSIC_STEPS] + 0xC8 /* image */,
                                        drum + DRUM_PLAYED_ANIMATION);
            }
          }
          /* The playhead reacts for 9 frames to a step with a note. */
          if (played) {
            short animation = PLAYHEAD_ANIMATION;
            SetEntryAnimation(&editor->overview[PLAYHEAD], 0, PLAYHEAD_FRAME + 2);
            ClearMotion(editor->overview[PLAYHEAD].motion);
            PushAnimationChangeKeyframe(editor->overview[PLAYHEAD].motion, 0, -1);
            PushAnimationChangeKeyframe(editor->overview[PLAYHEAD].motion, 9, animation);
          }
        }
      }
    }
  }

  /* The eraser is quiet while the stylus stays in place. */
  if (TOOL == NOTE_TOOL_ERASE) {
    TouchInput *touch = &gTouchInput;
    if (TouchX(touch, 0) == TouchX(touch, STILL_FRAMES) && TouchY(touch, 0) == TouchY(touch, STILL_FRAMES))
      StopSoundPlayer(&editor->sound23484, 0);
  }

  ((ControlVirtuals *)&editor->vtable38)->Update(FRAME_TIME);
  UpdateMicPitchLevel(editor->micInput);
  DrawNextMessageGlyph(editor);
  UpdatePromptPaletteCycle(editor, GRAPHICS_SUB_ENGINE, FRAME_TIME);
  if (TOOL == NOTE_TOOL_MICROPHONE)
    ResetEditorIdleTimer(editor);
  if (target_021a2c4c && CountDownIdleTimer(editor)) {
    if (target_021a2c4c->musicFrames < MAX_EDIT_FRAMES)
      target_021a2c4c->musicFrames++;
  }
  IncrementCounter(editor, gMusicEditTempo == -1 ? SAVE_KIND_GAME : SAVE_KIND_RECORD);
}
