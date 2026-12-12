/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSoundPatternPreview ov018_021ebe4c_usa_LoadSoundPatternPreview
#define AllocWithFlags target_02002730
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define LoadFile target_02001304
#define LoadAndValidateSaveRecord target_0202d79c
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned char u8;
struct PatternPair {
  u8 patterns[552];
};
extern "C" {
u8 *AllocWithFlags(int, int);
void ClearAndInitRecord_0202e7c0(u8 *), LoadFile(int, u8 *),
    LoadAndValidateSaveRecord(u8 *, int, int), FreeHeapLocked(u8 *),
    target_021eaa44(u8 *);
}

extern "C" void LoadSoundPatternPreview(u8 *scene,
                                                           int item) {
  u8 *buffer = AllocWithFlags(65536, 1);
  ClearAndInitRecord_0202e7c0(buffer);
  LoadFile(item, buffer);
  LoadAndValidateSaveRecord(buffer, 0, 0);
  u8 *song = buffer + 0xb95a;
  scene[0x2b77a] = song[0];
  scene[0x2b77b] = song[1];
  scene[0x2b77c] = song[2];
  scene[0x2b77d] = song[3];
  scene[0x2b77e] = song[4];
  scene[0x2b77f] = song[5];
  scene[0x2b780] = song[6];
  *(PatternPair *)(scene + 0x2b781) = *(PatternPair *)(song + 7);
  if (buffer)
    FreeHeapLocked(buffer);
  target_021eaa44(scene);
}
