/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyWordPair_0203d358 main_0203d358_usa
#define ClampU8 main_0203d480_usa_body
#define ClampU32 main_0203d49c_usa_body
#define FindShelfSlotAt main_0204037c_usa_call
#define GetCaseTextColor main_020406a0_usa_body
#define SetBackgroundTileRegion672 main_020429c0_usa_call
#define SetBackgroundTileRegion960 main_020429ec_usa_call
#define FillBackgroundLayerTiles main_02042a18_usa_call
#define Return0x5400 main_02042ad0_usa
#define SetWindowRect main_02042ad8_usa_body
#define SetTextControl220 main_02042af0_usa_call
#define SetTextControl224 main_02042b08_usa_call
#define SetTextOffsetAndApply main_02042b20_usa_call
#define SetTextControl22C main_02042b3c_usa_call
#define SetTextControl230 main_02042b54_usa_call
#define SetTextControlLayout main_02042bc4_usa_call
#define SetField2AC main_02042c20_usa
#define DestructTextLabel main_0204364c_usa_call
#define DestroyTextControl main_02043798_usa_call
#define ClampByteMax main_02043a90_usa_body
#define OpenMessageWindow main_02043aa0_usa_call
#define CloseMessageWindow main_02043ad0_usa_body
#define SetMessageWindowText main_02043ae4_usa_call
#define ClearMessageWindow main_02043d28_usa_call
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTileBuffer target_02008dec
#define SetMessageArg target_0200c250
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define SetBackgroundTileRegion target_02042a60
#define DestructImageBuffer target_01ff81fc
#define DestroySoundHandle target_02005b70
#define DestructTilemap target_02008c44
#define FillTilemapSequence target_02009770
#define GetBackgroundLayerIndex target_02009c9c
#define FreeTextStringBuffer target_0200c05c
#define ExpandTextMarkers target_0200c084
#define FindShelfSlotUnderPen target_020403e4
#define ShowCaseLengthDigits target_02042388
#define PlaceCaseTitle target_02042420
#define PlaceCaseAuthorLabel target_0204246c
#define PlaceCaseLengthDigit target_020424a0
#define PlaceCaseBrandLabel target_020424b8
#define PlaceCaseOriginLabel target_020424ec
#define SetKeyboardButtonPositions target_020425c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DestructImageBuffer();
extern int ReleaseImageBuffer();
extern int DestroySoundHandle();
extern int DestructTilemap();
extern int ReleaseTileBuffer();
extern int FillTilemapSequence();
extern int GetBackgroundLayerIndex();
extern int FreeTextStringBuffer();
extern int ExpandTextMarkers();
extern int SetMessageArg();
extern int GetAbsoluteX();
extern int GetAbsoluteY();
extern int FindShelfSlotUnderPen();
extern int ShowCaseLengthDigits();
extern int PlaceCaseTitle();
extern int PlaceCaseAuthorLabel();
extern int PlaceCaseLengthDigit();
extern int PlaceCaseBrandLabel();
extern int PlaceCaseOriginLabel();
extern int SetKeyboardButtonPositions();
extern int SetBackgroundTileRegion();

void CopyWordPair_0203d358(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg1;
    *(volatile u32 *)arg0 = v0;
    u32 v2 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)(arg0 + 4u) = v2;
}

u8 * ClampU8(u8 *result, unsigned int a2, unsigned int a3)
{
  if ( (unsigned char)*result < a2 )
    *result = a2;
  if ( (unsigned char)*result > a3 )
    *result = a3;
  return result;
}

unsigned int * ClampU32(unsigned int *result, unsigned int a2, unsigned int a3)
{
  if ( *result < a2 )
    *result = a2;
  if ( *result > a3 )
    *result = a3;
  return result;
}

int  FindShelfSlotAt(int a1, int a2)
{
  int v4;
  int v5;
  int v6;

  v4 = GetAbsoluteX(a2);
  v5 = GetAbsoluteY(a2);
  v6 = *(u32 *)(a2 + 8);
  if ( v6 != 0 )
  {
    v4 = (short)(v4 + GetAbsoluteX(v6));
    v5 = (short)(v5 + GetAbsoluteY(*(u32 *)(a2 + 8)));
  }
  return FindShelfSlotUnderPen(a1, v4, v5);
}

int  GetCaseTextColor(int a1)
{
  int result;

  switch ( a1 )
  {
    case 2:
    case 4:
    case 5:
    case 7:
      result = 14;
      break;
    default:
      result = 1;
      break;
  }
  return result;
}

int  SetBackgroundTileRegion672(int a1, int a2, int a3, int a4, int a5, unsigned char a6)
{
  return SetBackgroundTileRegion(a1, a2, a3, a4, a5, a6, 672);
}

int  SetBackgroundTileRegion960(int a1, int a2, int a3, int a4, int a5, unsigned char a6)
{
  return SetBackgroundTileRegion(a1, a2, a3, a4, a5, a6, 960);
}

int  FillBackgroundLayerTiles(int a1)
{
  int v1;

  v1 = GetBackgroundLayerIndex(*(u32 *)(a1 + 216));
  return FillTilemapSequence((int)0x21a0ad0u + 20 * v1, 3, 4, 21248, 0x12u, 0xAu);
}

u32 Return0x5400(void)
{
    return 0x5400u;
}

u32 * SetWindowRect(u32 *result, int a2, int a3, int a4, int a5)
{
  result[109] = a2;
  result[110] = a3;
  result[111] = a4;
  result[112] = a5;
  return result;
}

int  SetTextControl220(int result, int a2)
{
  *(u32 *)(result + 544) = a2;
  if ( a2 != 0 )
    return PlaceCaseTitle(result, a2);
  return result;
}

int  SetTextControl224(int result, int a2)
{
  *(u32 *)(result + 548) = a2;
  if ( a2 != 0 )
    return PlaceCaseAuthorLabel(result, a2);
  return result;
}

int  SetTextOffsetAndApply(int result, int a2)
{
  *(u32 *)(result + 552) = a2;
  if ( a2 != 0 )
    return PlaceCaseLengthDigit(result, a2, 0);
  return result;
}

int  SetTextControl22C(int result, int a2)
{
  *(u32 *)(result + 556) = a2;
  if ( a2 != 0 )
    return PlaceCaseBrandLabel(result, a2);
  return result;
}

int  SetTextControl230(int result, int a2)
{
  *(u32 *)(result + 560) = a2;
  if ( a2 != 0 )
    return PlaceCaseOriginLabel(result, a2);
  return result;
}

int  SetTextControlLayout(int *a1, int a2, int a3, int a4)
{
  a1[162] = a2;
  a1[163] = a3;
  a1[164] = a4;
  SetKeyboardButtonPositions((int)a1, a1[162], a1[163], a4);
  return ShowCaseLengthDigits((int)a1, a1[114]);
}

void SetField2AC(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x2acu) = arg1;
}

u32 * DestructTextLabel(u32 *a1)
{
  ReleaseImageBuffer(a1);
  ReleaseTileBuffer((int)(a1 + 10));
  DestroySoundHandle((int)(a1 + 52));
  FreeTextStringBuffer((int)(a1 + 25));
  DestructTilemap(a1 + 10);
  DestructImageBuffer(a1);
  return a1;
}

int  DestroyTextControl(u32 *a1)
{
  ReleaseImageBuffer(a1);
  return ReleaseTileBuffer((int)(a1 + 10));
}

u8 * ClampByteMax(u8 *result, unsigned int a2)
{
  if ( (unsigned char)*result > a2 )
    *result = a2;
  return result;
}

int  OpenMessageWindow(int a1, int a2)
{
  *(u32 *)(a1 + 188) = a2;
  *(u8 *)(a1 + 204) |= 2u;
  return (*(int ( **)(int, int))(*(u32 *)(a1 + 80) + 4))(a1 + 60, 2);
}

int  CloseMessageWindow(int result, int a2)
{
  *(u32 *)(result + 188) = a2;
  *(u8 *)(result + 204) &= ~2u;
  return result;
}

int  SetMessageWindowText(int a1, int a2)
{
  int v4;

  v4 = 0x21a2d5fu;
  *(u8 *)(a1 + 204) &= ~4u;
  SetMessageArg(a1 + 100, 12, v4);
  SetMessageArg(a1 + 100, 16, (int)0x21a2d4cu);
  ExpandTextMarkers((u32 *)(a1 + 100), a2);
  *(u32 *)(a1 + 184) = 0;
  *(u32 *)(a1 + 192) = 0;
  *(u8 *)(a1 + 196) = 0;
  *(u16 *)(a1 + 200) = 0;
  *(u16 *)(a1 + 202) = 0;
  *(u8 *)(a1 + 198) = 1;
  return (*(int ( **)(int, int))(*(u32 *)(a1 + 80) + 4))(a1 + 60, 2);
}

int  ClearMessageWindow(int a1)
{
  (*(void ( **)(int, int))(*(u32 *)(a1 + 80) + 4))(a1 + 60, 2);
  *(u16 *)(a1 + 200) = 0;
  *(u16 *)(a1 + 202) = 0;
  return 0;
}
