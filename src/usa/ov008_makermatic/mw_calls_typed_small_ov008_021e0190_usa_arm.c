/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectRecordEntryAndShowMessage ov008_021e0190_usa_call
#define CheckRecordSlotActivation ov008_021e0710_usa_call
#define IsTouchDown target_020059d8
#define PlaySoundEffect target_02005ba4
#define GetMessageString target_0200c3cc
#define MoveDisplayObjectToObject target_0200f144
#define RestartHelpText target_02017330
#define StartMakerSlotScreen target_021e0744
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int IsTouchDown();
extern int PlaySoundEffect();
extern int GetMessageString();
extern int MoveDisplayObjectToObject();
extern int RestartHelpText();
extern int StartMakerSlotScreen();

int  SelectRecordEntryAndShowMessage(int result, int a2)
{
  int v2;
  int v3;

  v2 = *(unsigned char *)(a2 + 188);
  v3 = result;
  if ( *(u32 *)0x21a2c34u != v2 )
  {
    *(u32 *)0x21a2c34u = v2;
    MoveDisplayObjectToObject(result + 142228, result + 141124 + 368 * v2, 8, 4);
    *(u8 *)(v3 + 142272) &= ~1u;
    PlaySoundEffect(v3 + 140884, 14);
    *(u32 *)(v3 + 8996) = GetMessageString(0x21a2760u, *(u32 *)0x21a2c34u + 262150);
    RestartHelpText(v3 + 8932);
    *(u8 *)(v3 + 9012) = 1;
    return v3 + 0x2000;
  }
  return result;
}

int  CheckRecordSlotActivation(int a1)
{
  int result;

  result = *(u32 *)(a1 + 68);
  if ( result > 0x10000 )
  {
    result = IsTouchDown(0x20c97d8u);
    if ( result != 0 )
      return StartMakerSlotScreen(a1);
  }
  return result;
}
