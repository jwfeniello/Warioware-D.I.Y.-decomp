/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeSongGenerator ov018_021f7b48_usa_InitializeSongGenerator
#define ConstructMenuControlBaseB target_0200feb4
#define gNoCallback target_020bfc00
#define ConstructMenuControlBase target_0200fe84
#define ConstructSceneControlBase target_02008c18
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructArrayElements target_020b5f70
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 target_0220c528[]; /* the panel's vtable */
void ConstructMenuControlBase(void *), ConstructSceneControlBase(void *),
    ConstructMenuControlBaseB(void *), ConstructWidgetList_02011758(u8 *),
    DestructWidget_02012898(u8 *);
void ConstructArrayElements(void *, int, int, void (*)(u8 *), void (*)(u8 *));
}

#define CONSTRUCT_WIDGETS(array, count)                                         \
  ConstructArrayElements(array, count, sizeof(MusicWidget), ConstructWidgetList_02011758, \
                         DestructWidget_02012898)

/* Constructor of the song generator panel: builds the base control, the
 * tilemap holder, the prompt and the six widget lists with their widgets,
 * clears the parameters, sets the three callbacks after onStep to the
 * empty callback and starts the generator state: 4 chords, phraseLevel 2,
 * style 0, chords with no notes, lowest / highest note 24 / 0, no
 * tables. Returns the panel. */
extern "C" SongGeneratorPanel *InitializeSongGenerator(SongGeneratorPanel *panel) {
  int j;
  int k;
  ConstructMenuControlBase(panel);
  panel->vtable = target_0220c528;
  ConstructSceneControlBase(panel->tilemap);
  ConstructMenuControlBaseB(panel->prompt);
  ConstructMenuControlBaseB(&panel->randomPrompt);
  CONSTRUCT_WIDGETS(panel->randomOptions, 5);
  ConstructMenuControlBaseB(&panel->levelPrompt);
  CONSTRUCT_WIDGETS(panel->levelOptions, 6);
  ConstructMenuControlBaseB(&panel->stylePrompt);
  CONSTRUCT_WIDGETS(panel->styleOptions, 9);
  ConstructMenuControlBaseB(&panel->list2124);
  CONSTRUCT_WIDGETS(panel->widgets21FC, 3);
  ConstructMenuControlBaseB(&panel->list264C);
  CONSTRUCT_WIDGETS(panel->widgets2724, 3);
  ConstructMenuControlBaseB(&panel->summaryList);
  CONSTRUCT_WIDGETS(panel->summary, 6);
  panel->paramD8 = 0;
  panel->animationFile = 0;
  panel->paramE0 = 0;
  panel->promptE2 = 0;
  panel->promptE8 = 0;
  panel->messageBase = 0;
  *(MemberCallbackRecord *)&panel->callback34F4 = gNoCallback;
  *(MemberCallbackRecord *)&panel->callback34FC = gNoCallback;
  *(MemberCallbackRecord *)&panel->callback3504 = gNoCallback;
  panel->chordCount = 4;
  panel->altScale = 0;
  panel->style = 0;
  panel->phraseLevel = 2;
  for (int i = 0; i < GENERATOR_MAX_CHORDS; ++i) {
    panel->chords[i].bit = 0;
    panel->chords[i].kind = 0;
    for (j = 0; j < 5; ++j)
      panel->chords[i].notes[j] = -1;
    panel->melodyRhythms[i] = 0;
  }
  panel->accompaniment = 0;
  panel->phraseNoteCount = 0;
  panel->phraseNote3555 = 0;
  for (k = 0; k < 8; ++k)
    panel->phraseNotes[k] = 0;
  panel->lowestNote = 24;
  panel->highestNote = 0;
  panel->chordTable = 0;
  panel->melodyRhythmTable = 0;
  panel->bassRhythmTable = 0;
  panel->drumTable = 0;
  panel->phraseTable = 0;
  panel->melodyPresets = 0;
  panel->bassPresets = 0;
  panel->rhythmPresets = 0;
  return panel;
}
