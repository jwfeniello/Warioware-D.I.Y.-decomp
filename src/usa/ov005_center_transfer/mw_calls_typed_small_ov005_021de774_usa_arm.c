/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwapWords_021de774 ov005_021de774_usa_call
#define CompareDates ov005_021de788_usa_body
#define ClearQuad_021deefc ov005_021deefc_usa
#define ConstructCenterList ov005_021def14_usa_call
#define DestructWidgetBase_021def34 ov005_021def34_usa_call
#define ConstructCenterSender ov005_021defa8_usa_call
#define ConstructCenterReceiver ov005_021defd8_usa_call
#define DestructCenterLink ov005_021dfb78_usa_call
#define DoNothing_021e0bb8 ov005_021e0bb8_usa_call
#define SetSpritePosition_021e3ba4 ov005_021e3ba4_usa_call
#define ReplaceCenterKeyboard ov005_021e3c24_usa_call
#define CancelWiiSearch ov005_021e5038_usa_call
#define DoNothing_021e51ec ov005_021e51ec_usa_call
#define DoNothing_021e552c ov005_021e552c_usa_call
#define ChannelBaseDestructor_02018698 target_02018698
#define StopSoundEffect target_02005bb0
#define ConstructDisplayContainer target_0200fe84
#define DestructDisplayContainerBase target_02011b80
#define ConstructMpSendHandle target_0201880c
#define ConstructMpRecvHandle target_02018b58
#define ResumeConnectMenu target_021e506c
#define CloseLink target_021ff514
#define ClearLinkError target_021ff934
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int StopSoundEffect();
extern int ConstructDisplayContainer();
extern int DestructDisplayContainerBase();
extern int ChannelBaseDestructor_02018698();
extern int ConstructMpSendHandle();
extern int ConstructMpRecvHandle();
extern int ResumeConnectMenu();
extern int CloseLink();
extern int ClearLinkError();

int * SwapWords_021de774(int *result, int *a2)
{
  int v2;

  v2 = *result;
  *result = *a2;
  *a2 = v2;
  return result;
}

int  CompareDates(int a1, int a2, int a3, int a4, int a5, int a6)
{
  if ( a1 == a4 )
  {
    if ( a2 == a5 )
    {
      if ( a3 == a6 )
        return 0;
      if ( a3 < a6 )
        return 1;
    }
    else if ( a2 < a5 )
    {
      return 1;
    }
  }
  else if ( a1 < a4 )
  {
    return 1;
  }
  return -1;
}

void ClearQuad_021deefc(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
}

u32 * ConstructCenterList(u32 *a1)
{
  ConstructDisplayContainer();
  *a1 = 0x22068dcu;
  return a1;
}

int  DestructWidgetBase_021def34(int a1)
{
  DestructDisplayContainerBase();
  return a1;
}

u32 * ConstructCenterSender(u32 *a1)
{
  ConstructMpSendHandle();
  *a1 = 0x20c0accu;
  a1[17] = 0;
  a1[18] = 0;
  a1[2] = 0;
  return a1;
}

u32 * ConstructCenterReceiver(u32 *a1)
{
  ConstructMpRecvHandle();
  *a1 = 0x20c0a94u;
  a1[14] = 0;
  a1[15] = 0;
  a1[2] = 0;
  return a1;
}

int  DestructCenterLink(int a1)
{
  ChannelBaseDestructor_02018698(a1 + 228);
  ChannelBaseDestructor_02018698(a1 + 152);
  ChannelBaseDestructor_02018698(a1 + 88);
  ChannelBaseDestructor_02018698(a1 + 12);
  return a1;
}

void DoNothing_021e0bb8(void)
{
}

void SetSpritePosition_021e3ba4(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}

int  ReplaceCenterKeyboard(int *a1, int a2)
{
  int result;

  result = *a1;
  if ( result != a2 )
  {
    if ( result != 0 )
      result = (*(int ( **)(int))(*(u32 *)result + 4))(result);
    *a1 = a2;
  }
  return result;
}

int  CancelWiiSearch(int a1)
{
  CloseLink(a1, 0);
  ClearLinkError(a1);
  StopSoundEffect(a1 + 310144, 15);
  return ResumeConnectMenu(a1);
}

void DoNothing_021e51ec(void)
{
}

void DoNothing_021e552c(void)
{
}
