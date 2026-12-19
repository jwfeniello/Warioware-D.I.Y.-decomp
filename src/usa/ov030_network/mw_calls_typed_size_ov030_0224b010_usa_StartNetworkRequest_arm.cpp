/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartDeleteRecord_0224b010 ov030_0224b010_usa_StartNetworkRequest
#define str_sakeSearchForRecords_failed_d target_02252490
#define sakeGetStartRequestResult target_020765b8
#define Gdb_Printf target_0224b108
/* NAMES END */
extern "C" {
extern void *target_022568b0;
extern int target_022568c0[];
extern char str_sakeSearchForRecords_failed_d[];
void target_0224b248();
int target_0224b160(int *), target_0207668c(void *, int *, void (*)(), int),
    sakeGetStartRequestResult(void *), target_0224b920(int, int);
void Gdb_Printf(int, char *, int), target_0224bc04(int);
}

extern "C" int StartDeleteRecord_0224b010(int x, int y, int z,
                                                      const int *w, int last,
                                                      int option) {
  int result;
  if (target_0224b160(&result))
    return result;
  int *const args = target_022568c0;
  args[0] = x;
  args[1] = y;
  args[2] = z;
  args[3] = w[0];
  args[4] = w[1];
  args[5] = w[2];
  args[6] = w[3];
  args[7] = w[4];
  args[8] = w[5];
  args[9] = w[6];
  args[10] = w[7];
  args[11] = w[8];
  args[12] = last;
  if (!target_0207668c(target_022568b0, args, target_0224b248, option)) {
    int err = sakeGetStartRequestResult(target_022568b0);
    Gdb_Printf(801, str_sakeSearchForRecords_failed_d, err);
    return target_0224b920(11, err);
  }
  target_0224bc04(11);
  return 0;
}
