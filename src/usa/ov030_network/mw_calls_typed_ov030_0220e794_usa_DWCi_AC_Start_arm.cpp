/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WCM_GetPhase target_020856c0
#define WCM_StartupAsync target_02084c60
#define DWCi_AC_GetMemPtr target_0220c9b8
/* NAMES END */
typedef unsigned char u8;
extern "C" int WCM_GetPhase(), WCM_StartupAsync(void *, void *);
extern "C" u8 *DWCi_AC_GetMemPtr(int);
extern "C" void target_0220ca8c(int), target_0220dae0();
extern "C" u8 target_0220d1d0[];
extern "C" int ov030_0220e794_usa_DWCi_AC_Start() {
  int state = WCM_GetPhase();
  u8 *config = DWCi_AC_GetMemPtr(16);
  if (state == 1) {
    int args[4];
    args[0] = config[0xd0a];
    args[1] = 0;
    args[2] = 0;
    args[3] = 0;
    target_0220dae0();
    int status = WCM_StartupAsync(args, target_0220d1d0);
    if (status == 1 || status >= 4) {
      target_0220ca8c(1);
      return 17;
    }
  } else
    return 1;
  return 2;
}
