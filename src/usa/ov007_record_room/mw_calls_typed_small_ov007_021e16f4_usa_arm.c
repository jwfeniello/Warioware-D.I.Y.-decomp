/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyWordPair_021e16f4 ov007_021e16f4_usa_call
#define RepeatRecordListScrollUp ov007_021e17e4_usa_call
#define RepeatRecordListScrollDown ov007_021e1984_usa_call
#define ShutdownSceneAndExit_021e264c ov007_021e264c_usa_call
#define StopRecordVoices ov007_021e2bb4_usa_call
#define PlaySoundEffect target_02005ba4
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
extern int PlaySoundEffect();
extern int StopSoundAndFreeBuffer();
extern int NNS_SndPlayerStopSeqByPlayerNo();
extern int target_021e2bb4();

void CopyWordPair_021e16f4(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg1;
    *(volatile u32 *)arg0 = v0;
    u32 v2 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)(arg0 + 4u) = v2;
}

u32 * RepeatRecordListScrollUp(u32 *result)
{
  int v1;
  int v2;

  v1 = result[18399] - 1;
  result[18399] = v1;
  if ( v1 < 0 )
  {
    v2 = result[17996];
    result[17996] = v2 - 16;
    if ( v2 - 16 < 0 )
      result[17996] = 0;
    result[17999] = 8;
    result[17997] = result[17995];
    result[18399] = 8;
    if ( v2 != result[17996] )
      return (u32 *)PlaySoundEffect(result + 15572, 5);
  }
  return result;
}

u32 * RepeatRecordListScrollDown(u32 *result)
{
  int v1;
  int v2;
  int v3;

  v1 = result[18399] - 1;
  result[18399] = v1;
  if ( v1 < 0 )
  {
    v2 = result[17996];
    result[17996] = v2 + 16;
    v3 = result[17998];
    if ( v2 + 16 > v3 )
      result[17996] = v3;
    result[17999] = 8;
    result[17997] = result[17995];
    result[18399] = 8;
    if ( v2 != result[17996] )
      return (u32 *)PlaySoundEffect(result + 15572, 5);
  }
  return result;
}

int  ShutdownSceneAndExit_021e264c(int a1)
{
  target_021e2bb4(a1);
  StopSoundAndFreeBuffer(0x20ca010u);
  return ReturnToPreviousScene(*(u32 *)(a1 + 16));
}

int StopRecordVoices()
{
  int i;

  for ( i = 0; i < 4; ++i )
    NNS_SndPlayerStopSeqByPlayerNo(i + 11, 0);
  return NNS_SndPlayerStopSeqByPlayerNo(15, 0);
}
