/* Routines of src/usa/main/game_systems that other sources call.
 *
 * Declared here once for the sources that call them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_MAIN_GAME_SYSTEMS_H
#define WWDIY_DECLS_MAIN_GAME_SYSTEMS_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
void ConstructSceneObjectBase(void *object, void *vtt); /* 0x02028464 */
s32 IsCreationFromThisSave(void *save, void *header, s32 ownOnly); /* 0x0202878c */
int CanOpenMakerMatic(u8 *save, int kind); /* 0x0202a29c */
int CanOpenDojo(u8 *save); /* 0x0202a328 */
void SetMakerSlotEntry(u8 *save, int kind, int slot, int entry); /* 0x0202a3dc */
int GetItemStatus(u8 *save, int kind, int item); /* 0x0202a48c */
int GetLessonProgress(u8 *save, int kind, int series); /* 0x0202a4b4 */
int GetJobStatus(u8 *save, int kind, int job); /* 0x0202a4d8 */
void SetTechniqueStatus(u8 *save, int kind, int technique, int status); /* 0x0202a4ec */
int GetTechniqueStatus(u8 *save, int kind, int technique); /* 0x0202a4fc */
void UpdateSavedCreationCopy(void *manager, void *buffer, int unknown); /* 0x0202b2ec */
void LoadWholeCreation(u8 *manager, u8 *creation, int kind, int source, int index); /* 0x0202be60 */
int StartCreationLoad(u8 *manager, u8 *creation, int kind, int source, int index); /* 0x0202bff0 */
int UpdateSaveLoad(void *manager, void *buffer); /* 0x0202c054 */
void WriteSaveAndWait(unsigned char *manager); /* 0x0202c25c */
// Pixel (x, y) of 4-bit tiles laid out `widthTiles` tiles to a row.
int GetTiledPixel4bpp(u8 *tiles, int x, int y, int widthTiles); /* 0x0202ccb8 */
int GetBuiltinGameBPath(int kind, int index); /* 0x0202d284 */
unsigned short GetCurrentDayNumber(void); /* 0x0202d37c */
int GetCreationSize(int kind); /* 0x0202d410 */
void WriteRuleBits(u8 *record, int bit, int width, unsigned value); /* 0x0202d610 */
int ReadRuleBits(const u8 *data, int bit, int width); /* 0x0202d690 */
int ReadSignedRuleBits(const void *bits, int start, int width); /* 0x0202d6f8 */
void ClearCreationHeader(void *buffer); /* 0x0202d760 */
void ValidateLoadedCreation(u8 *creation, int kind, int scratch); /* 0x0202d79c */
void SetCreationHeaderChecksum(void *product); /* 0x0202d8dc */
void SetCreationBodyChecksum(void *product); /* 0x0202d914 */
int IsCreationHeaderValid(u8 *creation); /* 0x0202da58 */
unsigned ClampRuleField(unsigned value, unsigned min, unsigned max); /* 0x0202dcec */
void ClearGame(u8 *game); /* 0x0202e7c0 */
void CreateObjectAnimation(u8 *, int, int); /* 0x0202ed94 */
void ImportObjectAnimations(u8 *game, u8 *source, int sourceObject, int object, u8 *animations); /* 0x0202f1a8 */
void CopyRuleEntries(u8 *to, const u8 *from); /* 0x0202f5a8 */
void CopyObjectAnimation(u8 *, int, int, int, int, int, int, int); /* 0x0202f5e8 */
void ClearGameBackground(u8 *game); /* 0x020302c0 */
void DeleteObjectAnimation(u8 *game, int object, int art); /* 0x0203039c */
void InitGameSongPatterns(u8 *game); /* 0x020304f0 */
void ClearObjectRule(u8 *game, int object, int rule); /* 0x02030520 */
void ClearAllObjectRules(u8 *game, int object); /* 0x0203064c */
void ResetWorkGame(u8 *game); /* 0x020308a0 */
int AreGamesEqual(u8 *game, u8 *other); /* 0x020308d8 */
int IsObjectSlotUsed(u8 *game, int object); /* 0x02030964 */
int HasObjectAnimationFrames(u8 *game, int object, int art); /* 0x0203099c */
int IsGameSongPatternUsed(u8 *game, int pattern); /* 0x020309f4 */
int IsObjectRuleSlotUsed(u8 *game, int object, int rule); /* 0x02030a34 */
int FindFirstObjectArt(u8 *game, int object); /* 0x02030f50 */
/* The object's size n: its art is (n + 1) * 16 pixels square. */
int GetObjectSize(u8 *game, int object); /* 0x02030fec */ /* object size 0-3 */
/* Returns the name of animation (object, animation). */
u8 *GetObjectArtName(u8 *game, int object, int art); /* 0x02031018 */ /* the name of an animation */
/* Byte 0x15 of the art's entry: its speed. */
int GetObjectArtRate(u8 *game, int object, int art); /* 0x020310a4 */ /* the art's own rate */
int GetObjectFrameTile(u8 *game, int object, int art, int frame); /* 0x020310dc */
int CountObjectArtBlocks(u8 *game, int object); /* 0x02031188 */
int CountArtBlocks(u8 *game, int object, int animation); /* 0x02031200 */
s32 GetObjectFrameTileCount(u8 *game, s32 object); /* 0x0203127c */ // (n + 1)^2 blocks
int GetFreeObjectTileCount(u8 *game); /* 0x0203135c */
int CountActiveMicrogameObjects(u8 *game); /* 0x020313b4 */
int CountObjectArts(u8 *game, int object); /* 0x02031408 */
/* Returns the frame count of animation (object, animation). */
int GetObjectArtFrameCount(u8 *game, int object, int art); /* 0x02031458 */ /* frame count of an animation */
u8 *GetObjectFrameTiles_02031498(u8 *game, int object, int art, int frame); /* 0x02031498 */
int GetGameSongVolume(u8 *game, int track); /* 0x02031560 */
u8 GetGameSongPan(u8 *game, int track); /* 0x02031570 */
int GetGameSongInstrument(u8 *game, int track); /* 0x02031580 */
/* The object at place `place` of the object order (0 = front). */
int GetObjectInOrder(u8 *game, int i); /* 0x02031618 */
void CompactObjectArtBlocks(u8 *game); /* 0x02031728 */
/* (n + 1) squared: the 16x16 cells of one frame of an object of size n. */
int GetArtBlocksPerFrame(int size); /* 0x02031868 */ /* 16x16 cells of one frame for a size index */
int IsMicrogameObjectNameTaken(u8 *game, u8 *name, int except); /* 0x0203187c */
void ResetWorkRecord(u8 *record); /* 0x02032028 */
void ClearComicB(void *); /* 0x02032160 */
unsigned char * DestructMicrogameDisplay(void *); /* 0x02033344 */
/* The BPM raised by `pitch` semitones: bpm + bpm * pitch / 12 up,
 * bpm + bpm * pitch / 24 down. */
int GetTempoForPitch(int bpm, int pitch); /* 0x0203465c */
int GetTempoRatioForPitch(int bpm, int pitch); /* 0x02034698 */
int GetTrackPitchForPitch(int bpm, int pitch); /* 0x020346b8 */
void InitTempoTiming(void *a, int b); /* 0x020346e8 */
int IsTutorialScriptDone(u8 *script); /* 0x02034e88 */
void ReturnFromTutorialFile(void *); /* 0x0203502c */
void *DestructSceneBase(void *scene, void *vtables); /* 0x0203553c */
void DrawWorkCreationTitle(u8 *label); /* 0x02037518 */
void DrawSpriteText_0203779c(void *sprite, void *text, void *font, int width, int height, int x); /* 0x0203779c */
void DrawNumber(u8 *, int, int, int, int, int); /* 0x02037970 */
void DrawNumberAlt(u8 *map, int x, int y, int value, int digits, int palette); /* 0x02037ad4 */
void ShowButtonStateAndPlaySound(void *scene, void *button, unsigned char state, int animation, int soundOffset); /* 0x02037bd4 */
void ShowTimedButtonHint(void *scene, void *button, s32 index, s32 hold); /* 0x02037cf8 */
// message into BG1 characters.
void DrawPromptWindowText(int top, int width, int height, int message, u8 *characters, u8 *font, int background); /* 0x02037ebc */

#ifdef __cplusplus
}
#endif

#endif
