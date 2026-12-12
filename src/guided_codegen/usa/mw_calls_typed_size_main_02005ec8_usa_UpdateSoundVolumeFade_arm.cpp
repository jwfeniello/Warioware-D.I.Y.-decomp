/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundVolumeFade main_02005ec8_usa_UpdateSoundVolumeFade
#define ProcessSoundUpdateLocked target_0208bf3c
#define NNS_SndPlayerSetVolume target_0208c368
#define AlignSoundBuffer target_02005ca0
#define ClearWord target_0208c33c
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

extern "C" void UpdateSoundVolumeFade(u8 *self) {
  ProcessSoundUpdateLocked();
  if (self[0xd50d3])
    (*(int *)(self + 0xd50d4)) -= 4;
  else
    (*(int *)(self + 0xd50d4)) += 4;
  if ((*(int *)(self + 0xd50d4)) < (*(int *)(self + 0xd50d8)))
    (*(int *)(self + 0xd50d4)) = (*(int *)(self + 0xd50d8));
  if ((*(int *)(self + 0xd50d4)) > 127)
    (*(int *)(self + 0xd50d4)) = 127;
  NNS_SndPlayerSetVolume(self + 0xd50e0, (*(int *)(self + 0xd50d4)));
}
