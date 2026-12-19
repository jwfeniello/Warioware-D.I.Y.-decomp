/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NotifyArrangementPattern ov018_021f5ba0_usa_call
#define DestructSongGenerator ov018_021f7da0_usa_call
#define DeletingDestructSongGenerator ov018_021f7eac_usa_call
#define HideSongGeneratorPages ov018_021f99f8_usa_call
#define DestructDisplayContainer target_02012908
#define DestructSprite target_02012898
#define __cxa_vec_cleanup target_020b6020
#define SetControlVisibility target_0200ea20
#define gSongGeneratorVtable target_0220c528
#define ReleaseSongGeneratorPanel target_021f8528
#define DestructDisplayContainerBase target_02011b80
#define DestructTilemap target_02008c44
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/music_editor.h"

extern "C" {
extern void *gSongGeneratorVtable[];  /* the song generator panel's vtable */
void ReleaseSongGeneratorPanel(SongGeneratorPanel *panel);
void DestructSprite(void *);
void __cxa_vec_cleanup(void *array, int count, int size, void (*destruct)(void *));
void DestructDisplayContainer(void *);
void DestructDisplayContainerBase(void *);
void DestructTilemap(void *);
void OperatorDelete_02002878(void *);
void SetControlVisibility(void *, int);
}

/* Empty. Called with a pattern whenever one is chosen or moved in the
 * arrangement scene; probably left from a removed feature. */
extern "C" void NotifyArrangementPattern(ArrangementScene *, int) {
}

/* Destructor of the song generator panel, a member of the note editor. */
extern "C" SongGeneratorPanel *DestructSongGenerator(SongGeneratorPanel *panel) {
  panel->vtable = gSongGeneratorVtable;
  ReleaseSongGeneratorPanel(panel);
  __cxa_vec_cleanup(panel->summary, 6, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&panel->summaryList);
  __cxa_vec_cleanup(panel->widgets2724, 3, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&panel->list264C);
  __cxa_vec_cleanup(panel->widgets21FC, 3, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&panel->list2124);
  __cxa_vec_cleanup(panel->styleOptions, 9, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&panel->stylePrompt);
  __cxa_vec_cleanup(panel->levelOptions, 6, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&panel->levelPrompt);
  __cxa_vec_cleanup(panel->randomOptions, 5, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&panel->randomPrompt);
  DestructDisplayContainer(panel->prompt);
  DestructTilemap(panel->tilemap);
  DestructDisplayContainerBase(panel);
  return panel;
}

/* Its deleting form: destroys the panel and frees it. */
extern "C" SongGeneratorPanel *DeletingDestructSongGenerator(SongGeneratorPanel *panel) {
  panel->vtable = gSongGeneratorVtable;
  ReleaseSongGeneratorPanel(panel);
  __cxa_vec_cleanup(panel->summary, 6, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&panel->summaryList);
  __cxa_vec_cleanup(panel->widgets2724, 3, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&panel->list264C);
  __cxa_vec_cleanup(panel->widgets21FC, 3, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&panel->list2124);
  __cxa_vec_cleanup(panel->styleOptions, 9, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&panel->stylePrompt);
  __cxa_vec_cleanup(panel->levelOptions, 6, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&panel->levelPrompt);
  __cxa_vec_cleanup(panel->randomOptions, 5, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&panel->randomPrompt);
  DestructDisplayContainer(panel->prompt);
  DestructTilemap(panel->tilemap);
  DestructDisplayContainerBase(panel);
  OperatorDelete_02002878(panel);
  return panel;
}

/* Hides the lists of all the generator's pages (the three questions, the
 * two work pages and the summary); each page then shows its own. */
extern "C" void HideSongGeneratorPages(SongGeneratorPanel *panel) {
  SetControlVisibility(&panel->randomPrompt, 0);
  SetControlVisibility(&panel->levelPrompt, 0);
  SetControlVisibility(&panel->stylePrompt, 0);
  SetControlVisibility(&panel->list2124, 0);
  SetControlVisibility(&panel->list264C, 0);
  SetControlVisibility(&panel->summaryList, 0);
}
