/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSoundManager main_02005bf8_usa_InitSoundManager
#define AlignSoundBuffer target_02005ca0
#define ClearWord target_0208c33c
#define ProcessSoundUpdateLocked target_0208bf3c
#define NNS_SndPlayerSetVolume target_0208c368
#define FreeSoundDataBuffers target_02005e68
#define AllocWithFlags target_02002730
#define CreateHeapInRegion target_0208db34
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void AlignSoundBuffer(u8 *), ClearWord(u8 *), ProcessSoundUpdateLocked(),
    NNS_SndPlayerSetVolume(u8 *, int), FreeSoundDataBuffers(u8 *);
void *AllocWithFlags(unsigned, int), *CreateHeapInRegion(void *, unsigned);
}

extern "C" u8 *InitSoundManager(u8 *self) {
  AlignSoundBuffer(self + 0xd4008);
  ClearWord(self + 0xd50e0);
  self[0xd50e4] = 0;
  for (int i = 0; i < 3; i++)
    ((int *)(self + 0xd5030))[i] = 0;
  for (int i = 0; i < 2; i++)
    ((int *)(self + 0xd4000))[i] = 0;
  (*(int *)(self + 0xd502c)) = 0;
  self[0xd50d0] = 1;
  self[0xd50d1] = 1;
  self[0xd50d3] = 0;
  self[0xd50d2] = 0;
  (*(int *)(self + 0xd50d4)) = 127;
  (*(int *)(self + 0xd50d8)) = 0;
  (*(int *)(self + 0xd50dc)) = 127;
  (*(int *)(self + 0xd50e8)) = 0;
  self[0xd50ec] = 0;
  (*(int *)(self + 0xd50f0)) = 0;
  (*(int *)(self + 0xd50f4)) = 0;
  return self;
}
