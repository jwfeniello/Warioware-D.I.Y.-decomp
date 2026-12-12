/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGame ov030_0222da90_usa_InitGame
#define DisableDisplayCaptureMode target_0208fd44
#define HaltForever target_02094ec0
#define GetGlobalU16_021d49b4 target_020945dc
#define GetGlobalU16_021d49c4 target_020947d0
#define GX_VBlankIntr target_0208fd10
#define DoNothing_0208fbc0 target_0208fbc0
#define InitFileSystemOnce target_02098a70
#define TP_Init target_0209a95c
#define InitPxiSubsystemOnce target_0209c4ac
#define InitTaskPools target_02244974
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" {
extern int target_022556cc[];
int DisableDisplayCaptureMode(int);
int GetGlobalU16_021d49b4();
int HaltForever();
int GetGlobalU16_021d49c4();
int GX_VBlankIntr(int);
int DoNothing_0208fbc0();
int InitFileSystemOnce(int);
int TP_Init();
int InitPxiSubsystemOnce();
int target_02244710();
int target_02243804(int);
int target_022440e8();
int InitTaskPools();
int target_02241c8c();
int target_02243958();
int target_02242960();
int target_022438b4(int, int);
int target_02214f28(int);
int target_022438d8(int *);
}
extern "C" void InitGame() {
  volatile unsigned short *ime = (volatile unsigned short *)0x4000208;
  unsigned short old = *ime;
  *ime = 0;
  DisableDisplayCaptureMode(0);
  *(volatile unsigned *)0x4001000 &= ~0x10000;
  if (!GetGlobalU16_021d49b4())
    HaltForever();
  if (!GetGlobalU16_021d49c4())
    HaltForever();
  GX_VBlankIntr(0);
  DoNothing_0208fbc0();
  InitFileSystemOnce(-1);
  TP_Init();
  DisableDisplayCaptureMode(InitPxiSubsystemOnce());
  *(volatile unsigned *)0x4001000 &= ~0x10000;
  target_02244710();
  target_02243804(target_022556cc[1]);
  target_022440e8();
  InitTaskPools();
  target_02241c8c();
  target_02243958();
  target_02242960();
  int work = target_022438b4(0x700, 32);
  target_02214f28(work);
  target_022438d8(&work);
}
