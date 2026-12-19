/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopRecordDjVoices ov027_021e0fd8_usa_call
#define ExitRecordDj ov027_021e100c_usa_call
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define ReturnToPreviousScene target_020022b0
#define StopSoundAndFreeBuffer target_020061c8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ReturnToPreviousScene();
extern int StopSoundAndFreeBuffer();
extern int NNS_SndPlayerStopSeqByPlayerNo();
extern int target_021e0fd8();

int StopRecordDjVoices()
{
  int i;

  for ( i = 0; i < 4; ++i )
    NNS_SndPlayerStopSeqByPlayerNo(i + 11, 0);
  return NNS_SndPlayerStopSeqByPlayerNo(15, 0);
}

int  ExitRecordDj(int a1)
{
  target_021e0fd8();
  StopSoundAndFreeBuffer(0x20ca010u);
  return ReturnToPreviousScene(*(u32 *)(a1 + 16));
}
