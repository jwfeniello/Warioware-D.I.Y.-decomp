/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartDeleteRecord_0224ab8c ov030_0224ab8c_usa_StartNetworkRequest
#define str_sakeUpdateRecord_failed_d target_02252364
#define sakeGetStartRequestResult target_020765b8
#define Gdb_Printf target_0224b108
/* NAMES END */
extern "C" {
extern void *target_022568b0;
extern int target_022568c0[4];
extern char str_sakeUpdateRecord_failed_d[];
void target_0224b248();
int target_0224b160(int *), target_0207663c(void *, int *, void (*)(), int),
    sakeGetStartRequestResult(void *), target_0224b920(int, int);
void Gdb_Printf(int, char *, int), target_0224bc04(int);
}

extern "C" int StartDeleteRecord_0224ab8c(int x, int y, int z,
                                                      int w) {
  int result;
  if (target_0224b160(&result))
    return result;
  int *const args = target_022568c0;
  args[0] = x;
  args[1] = y;
  args[2] = z;
  args[3] = w;
  if (!target_0207663c(target_022568b0, args, target_0224b248, 0)) {
    int err = sakeGetStartRequestResult(target_022568b0);
    Gdb_Printf(454, str_sakeUpdateRecord_failed_d, err);
    return target_0224b920(4, err);
  }
  target_0224bc04(4);
  return 0;
}
