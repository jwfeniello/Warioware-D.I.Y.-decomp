/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetGameCommand main_020315e4_usa_body
#define GetArtBlocksPerFrame main_02031868_usa_body
#define GetSongLengthSeconds main_02031e90_usa_call
#define InitRecordArchive main_02031f18_usa_call
#define MarkRecordPatternUsed main_02031f8c_usa_body
#define ResetWorkComic main_020321e4_usa_call
#define GetComicPanel main_02032274_usa_body
#define DoNothing_020322a8 main_020322a8_usa_call
#define DoNothing_020322ac main_020322ac_usa_call
#define ClampUnsigned_020322b0 main_020322b0_usa_call
#define DestructWidgetParts_0203237c main_0203237c_usa_call
#define DestroyWidget_0203239c main_0203239c_usa_call
#define SetDisplaySpriteStartArt main_02032fd8_usa_call
#define UpdateObjectAnimationRecord main_02033140_usa_call
#define ResumeMicrogameDisplay main_02033898_usa_call
#define DrawMicrogameDisplayBackground main_02033b08_usa_call
#define SetMicrogameDisplayLayer main_02033bc8_usa_body
#define IsTouchInPlayArea main_02033bd8_usa_call
#define GetMicrogameTouchX main_02033c4c_usa_call
#define GetMicrogameTouchY main_02033c68_usa_call
#define StopMicrogameDisplaySounds main_02033ed4_usa_call
#define RebuildObjectAnimationTiles main_020343ac_usa_call
#define QueueObjectTiles main_02034408_usa_call
#define FreeAndReturnSelf_02034640 main_02034640_usa_call
#define GetTouchPosition target_020059b4
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define OperatorDelete_02002878 target_02002878
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define MemCopyAsm target_020956d8
#define IsTouchDown target_020059d8
#define CopyToVram target_020086d8
#define UploadSpriteTilesToVram target_020087c8
#define SetControlVisibility target_0200ea20
#define UploadTileLayer target_02016860
#define MapTileLayerToBg target_020169b0
#define ReadRuleBits target_0202d690
#define IsCreationHeaderValid target_0202da58
#define IsObjectSlotUsed target_02030964
#define GetObjectSize target_02030fec
#define GetObjectFrameTile target_020310dc
#define GetArtBlockPixels target_020314e8
#define GetObjectRule target_02031590
#define InitBlankRecord target_02031ebc
#define LoadMicrogameDisplayBackground target_0203416c
#define BuildObjectAnimationTiles target_02034190
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int OperatorDelete_02002878();
extern int GetTouchPosition();
extern int IsTouchDown();
extern int DestroySoundHandle();
extern int CopyToVram();
extern int UploadSpriteTilesToVram();
extern int DestroyMemberAt20();
extern int SetControlVisibility();
extern int UploadTileLayer();
extern int MapTileLayerToBg();
extern int ReadRuleBits();
extern int IsCreationHeaderValid();
extern int IsObjectSlotUsed();
extern int GetObjectSize();
extern int GetObjectFrameTile();
extern int GetArtBlockPixels();
extern int GetObjectRule();
extern int InitBlankRecord();
extern int target_02033140();
extern int LoadMicrogameDisplayBackground();
extern int BuildObjectAnimationTiles();
extern int NNS_SndPlayerStopSeqByPlayerNo();
extern int MemCopyAsm();
extern int _s32_div_f();

int  GetGameCommand(int a1)
{
  *(u8 *)(a1 + 58869) = 0;
  return a1 + 58845;
}

u32 GetArtBlocksPerFrame(u32 arg0)
{
    return ((((arg0 + 1u) * (arg0 + 1u)) << 16) >> 16);
}

int  GetSongLengthSeconds(int a1)
{
  return (unsigned char)_s32_div_f(
                            480 * *(unsigned char *)(a1 + 2),
                            10 * *(unsigned char *)(a1 + 1) + 60);
}

int  InitRecordArchive(int a1, int a2, short a3, int a4)
{
  if ( IsCreationHeaderValid((unsigned short *)a1) )
    return 0;
  InitBlankRecord((u8 *)a1);
  MemCopyAsm(0x20b7d00u, a1 + 8, 8);
  *(u16 *)a1 = 17;
  *(u16 *)(a1 + 2) = 17;
  *(u8 *)(a1 + 164) = 1;
  MemCopyAsm(a2, a1 + 218, 6);
  *(u16 *)(a1 + 224) = a3;
  *(u32 *)(a1 + 228) = a4;
  return 1;
}

int  MarkRecordPatternUsed(int a1, int a2)
{
  *(u8 *)(a1 + 276 * a2 + 535) = 0;
  return 1;
}

void ResetWorkComic(void)
{
}

int  GetComicPanel(int a1, int a2)
{
  return a1 + 256 + 3072 * a2;
}

void DoNothing_020322a8(void)
{
}

void DoNothing_020322ac(void)
{
}

unsigned int  ClampUnsigned_020322b0(unsigned int result, unsigned int a2, unsigned int a3)
{
  if ( result < a2 )
    result = a2;
  if ( result > a3 )
    return a3;
  return result;
}

int  DestructWidgetParts_0203237c(int a1)
{
  DestroySoundHandle(a1 + 192);
  DestroyMemberAt20(a1 + 36);
  return a1;
}

int  DestroyWidget_0203239c(int a1)
{
  DestroySoundHandle(a1 + 192);
  DestroyMemberAt20(a1 + 36);
  OperatorDelete_02002878(a1);
  return a1;
}

int  SetDisplaySpriteStartArt(int a1, int a2, unsigned int a3)
{
  int v5;
  unsigned int v6;

  *(u32 *)(a1 + 200) = a2;
  *(u32 *)(a1 + 224) = a3;
  *(u32 *)(a1 + 232) = 0;
  *(u32 *)(a1 + 248) = 0;
  if ( a2 != 0 && IsObjectSlotUsed(a2, a3) )
  {
    v5 = GetObjectRule(*(u32 *)(a1 + 200), a3, 0);
    v6 = ReadRuleBits(v5 + 48, 0xCu, 8);
    if ( v6 > 3 )
      v6 = 3;
    *(u32 *)(a1 + 228) = v6;
    *(u8 *)(a1 + 204) = 1;
  }
  else
  {
    *(u32 *)(a1 + 228) = -1;
    *(u8 *)(a1 + 204) = 0;
  }
  return target_02033140(a1);
}

int  UpdateObjectAnimationRecord(u32 *a1)
{
  int v2;
  int result;

  v2 = a1[50];
  if ( v2 != 0 )
  {
    a1[67] = GetObjectFrameTile(v2, a1[56], a1[57], a1[58]);
    a1[68] = GetArtBlockPixels(a1[50], a1[67]);
    result = GetObjectSize(a1[50], a1[56]);
  }
  else
  {
    result = 0;
    a1[67] = 0;
    a1[68] = 0;
  }
  a1[69] = result;
  return result;
}

int  ResumeMicrogameDisplay(int a1)
{
  int result;

  result = *(u32 *)(a1 + 4320);
  if ( result != 0 )
    return SetControlVisibility(result, 1);
  return result;
}

int  DrawMicrogameDisplayBackground(int a1)
{
  return MapTileLayerToBg(
           (int *)(a1 + 4460),
           4,
           4,
           *(u32 *)(a1 + 16),
           1,
           *(unsigned char *)(a1 + 8),
           *(unsigned char *)(a1 + 9));
}

int  SetMicrogameDisplayLayer(int a1, int a2, char a3)
{
  int result;

  result = a1 + 280 * a2;
  *(u8 *)(result + 48) = a3;
  return result;
}

int IsTouchInPlayArea()
{
  if ( *(unsigned short *)GetTouchPosition(0x20c97d8u) < 0x20u )
    return 0;
  if ( *(unsigned short *)GetTouchPosition(0x20c97d8u) >= 0xE0u )
    return 0;
  if ( *((unsigned short *)GetTouchPosition(0x20c97d8u) + 1) < 0x20u )
    return 0;
  if ( *((unsigned short *)GetTouchPosition(0x20c97d8u) + 1) < 0xA0u )
    return IsTouchDown((int)0x20c97d8u);
  return 0;
}

int GetMicrogameTouchX()
{
  return *(unsigned short *)GetTouchPosition(0x20c97d8u) - 32;
}

int GetMicrogameTouchY()
{
  return *((unsigned short *)GetTouchPosition(0x20c97d8u) + 1) - 32;
}

int StopMicrogameDisplaySounds()
{
  int i;

  for ( i = 0; i < 4; ++i )
    NNS_SndPlayerStopSeqByPlayerNo(i + 11, 30);
  NNS_SndPlayerStopSeqByPlayerNo(15, 30);
  return NNS_SndPlayerStopSeqByPlayerNo(7, 30);
}

int  RebuildObjectAnimationTiles(int result)
{
  int v1;

  v1 = result;
  if ( *(u32 *)(result + 4) != 0 )
  {
    LoadMicrogameDisplayBackground((u8 *)result);
    BuildObjectAnimationTiles(v1);
    UploadTileLayer((int *)(v1 + 4460));
    return CopyToVram(56, *(u32 *)(v1 + 4472), 98304, 0x8000);
  }
  return result;
}

int  QueueObjectTiles(int a1, int a2)
{
  return UploadSpriteTilesToVram(a2, *(u32 *)(a1 + 4472), 98304, 0x8000, 0);
}

int  FreeAndReturnSelf_02034640(int a1)
{
  OperatorDelete_02002878(a1);
  return a1;
}
