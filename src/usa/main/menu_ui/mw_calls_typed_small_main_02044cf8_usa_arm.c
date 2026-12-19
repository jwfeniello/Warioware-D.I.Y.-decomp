/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveBalloonPanel main_02044cf8_usa_call
#define HideControlAndRefresh main_02045e50_usa_call
#define DestructEventProc main_02046c20_usa_call
#define DeleteEventProc main_02046c60_usa_call
#define DestructImageBuffer target_01ff81fc
#define DestroySoundHandle target_02005b70
#define DestructDisplayContainerBase target_02011b80
#define DestructSavingWindow target_0203a420
#define ReleaseEventProc target_02046d30
#define OperatorDelete_02002878 target_02002878
#define SetControlVisibility target_0200ea20
#define MoveBalloonControl target_020458c4
#define ClearMaskRows target_0204645c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DestructImageBuffer();
extern int OperatorDelete_02002878();
extern int DestroySoundHandle();
extern int SetControlVisibility();
extern int DestructDisplayContainerBase();
extern int DestructSavingWindow();
extern int MoveBalloonControl();
extern int ClearMaskRows();
extern int ReleaseEventProc();

int  MoveBalloonPanel(int a1, int a2, int a3, int a4, unsigned char a5)
{
  return MoveBalloonControl(a1, a1 + 424, a2, a3, a4, a5);
}

int  HideControlAndRefresh(int a1)
{
  SetControlVisibility(a1, 0);
  return ClearMaskRows(a1);
}

u32 * DestructEventProc(u32 *a1)
{
  *a1 = 0x20c2860u;
  ReleaseEventProc();
  DestroySoundHandle((int)(a1 + 192));
  DestructSavingWindow((int)(a1 + 84));
  DestructImageBuffer(a1 + 58);
  DestructDisplayContainerBase(a1);
  return a1;
}

u32 * DeleteEventProc(u32 *a1)
{
  *a1 = 0x20c2860u;
  ReleaseEventProc();
  DestroySoundHandle((int)(a1 + 192));
  DestructSavingWindow((int)(a1 + 84));
  DestructImageBuffer(a1 + 58);
  DestructDisplayContainerBase(a1);
  OperatorDelete_02002878((int)a1);
  return a1;
}
