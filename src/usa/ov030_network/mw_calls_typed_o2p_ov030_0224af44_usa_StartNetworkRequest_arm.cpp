/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartDeleteRecord_0224af44 ov030_0224af44_usa_StartNetworkRequest
#define str_sakeGetSpecificRecords_failed_d target_0225246c
#define sakeGetStartRequestResult target_020765b8
#define Gdb_Printf target_0224b108
/* NAMES END */
extern "C" {
extern void *target_022568b0;
extern int target_022568c0[];
extern char str_sakeGetSpecificRecords_failed_d[];
void target_0224b248();
int target_0224b160(int *), target_020766dc(void *, int *, void (*)(), int),
    sakeGetStartRequestResult(void *), target_0224b920(int, int);
void Gdb_Printf(int, char *, int), target_0224bc04(int);
}

extern "C" int StartDeleteRecord_0224af44(int x, int y, int z,
                                                      int w, int u, int v,
                                                      int option) {
  int result;
  if (target_0224b160(&result))
    return result;
  int *const args = target_022568c0;
  args[0] = x;
  args[1] = y;
  args[2] = z;
  args[3] = w;
  args[4] = u;
  args[5] = v;
  if (!target_020766dc(target_022568b0, args, target_0224b248, option)) {
    int err = sakeGetStartRequestResult(target_022568b0);
    Gdb_Printf(703, str_sakeGetSpecificRecords_failed_d, err);
    return target_0224b920(9, err);
  }
  target_0224bc04(9);
  return 0;
}
