typedef unsigned char u8;
struct Pair {
  int v[2];
};
extern "C" {
extern int gShopEntryMode;
extern u8 gSaveManager[];
extern Pair gShopSteps[];
void SetUpShelfView(u8 *, int, int), SetEntryAnimation(u8 *, int, int),
    StopPreviewMusic(u8 *, int), StartMotionDelay(u8 *, int),
    HideCase(u8 *), SetControlVisibility(u8 *, int);
int IsShelfEntryInSlot(u8 *, int), IsCreationHeaderValid(u8 *);
}
extern "C" {
extern Pair gNoCallback;
extern u8 gSaveManagerHigh[];
extern int gSaveFlags;
int IsStageItemRowObtained(u8 *, int);
void LayOutFinalStageTiles(u8 *);
}

/* Announcement step for stage 18: unlocks the last stages (18-20, games of
 * all sections) in the save, sets save flag 0x20000, which makes them
 * exist, and shows their tiles; a played stage is greyed while a game of
 * its sections is missing. */
extern "C" void UnlockFinalMenuEntries(u8 *scene,
                                                          u8 *widget) {
  gSaveManagerHigh[0xb08] = 1;
  *(Pair *)(widget + 180) = gNoCallback;
  gSaveFlags |= 0x20000;
  for (int i = 18; i <= 20; i++) {
    u8 *saved = gSaveManager + i + 0x2a82;
    if (!*saved)
      *(gSaveManager + i + 0x2a82) = 1;
    scene[i + 0x2dc54] = (*(gSaveManager + i + 0x2a82)) >= 1;
    int blocked = ((*saved) == 2) && !IsStageItemRowObtained(scene, i);
    SetEntryAnimation(scene + 0xb044 + i * 368, blocked ? 1 : (*saved), 0);
    SetControlVisibility(scene + 0xd5a4 + i * 368, (*saved) == 1);
  }
  scene[0x2dc53] |= 8;
  LayOutFinalStageTiles(scene);
}