/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartNetworkRequest_0224ab8c ov030_0224ab8c_usa_StartNetworkRequest
/* NAMES END */
extern "C" {
extern void *target_022568b0;
extern int target_022568c0[4];
extern char target_02252364[];
void target_0224b248();
int target_0224b160(int *), target_0207663c(void *, int *, void (*)(), int),
    target_020765b8(void *), target_0224b920(int, int);
void target_0224b108(int, char *, int), target_0224bc04(int);
}

extern "C" int StartNetworkRequest_0224ab8c(int x, int y, int z,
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
    int err = target_020765b8(target_022568b0);
    target_0224b108(454, target_02252364, err);
    return target_0224b920(4, err);
  }
  target_0224bc04(4);
  return 0;
}
