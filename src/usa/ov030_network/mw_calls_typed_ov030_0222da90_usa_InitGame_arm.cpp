/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGame ov030_0222da90_usa_InitGame
#define GX_DispOff target_0208fd44
#define HaltForever target_02094ec0
#define OS_IsTickAvailable target_020945dc
#define GetGlobalU16_021d49c4 target_020947d0
#define GX_VBlankIntr target_0208fd10
#define DoNothing_0208fbc0 target_0208fbc0
#define FS_Init target_02098a70
#define TP_Init target_0209a95c
#define RTC_Init target_0209c4ac
#define InitTaskPools target_02244974
#define DWCi_IPTlInit target_02243958
#define DWC_BM_Init target_02214f28
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_022556cc[];
int GX_DispOff(int);
int OS_IsTickAvailable();
int HaltForever();
int GetGlobalU16_021d49c4();
int GX_VBlankIntr(int);
int DoNothing_0208fbc0();
int FS_Init(int);
int TP_Init();
int RTC_Init();
int target_02244710();
int target_02243804(int);
int target_022440e8();
int InitTaskPools();
int target_02241c8c();
int DWCi_IPTlInit();
int target_02242960();
int target_022438b4(int, int);
int DWC_BM_Init(int);
int target_022438d8(int *);
}
extern "C" void InitGame() {
  volatile unsigned short *ime = (volatile unsigned short *)0x4000208;
  unsigned short old = *ime;
  *ime = 0;
  GX_DispOff(0);
  *(volatile unsigned *)0x4001000 &= ~0x10000;
  if (!OS_IsTickAvailable())
    HaltForever();
  if (!GetGlobalU16_021d49c4())
    HaltForever();
  GX_VBlankIntr(0);
  DoNothing_0208fbc0();
  FS_Init(-1);
  TP_Init();
  GX_DispOff(RTC_Init());
  *(volatile unsigned *)0x4001000 &= ~0x10000;
  target_02244710();
  target_02243804(target_022556cc[1]);
  target_022440e8();
  InitTaskPools();
  target_02241c8c();
  DWCi_IPTlInit();
  target_02242960();
  int work = target_022438b4(0x700, 32);
  DWC_BM_Init(work);
  target_022438d8(&work);
}
