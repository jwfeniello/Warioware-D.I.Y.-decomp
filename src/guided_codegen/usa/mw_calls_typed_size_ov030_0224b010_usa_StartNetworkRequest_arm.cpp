/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartNetworkRequest_0224b010 ov030_0224b010_usa_StartNetworkRequest
/* NAMES END */
extern "C" {
extern void *target_022568b0;
extern int target_022568c0[];
extern char target_02252490[];
void target_0224b248();
int target_0224b160(int *), target_0207668c(void *, int *, void (*)(), int),
    target_020765b8(void *), target_0224b920(int, int);
void target_0224b108(int, char *, int), target_0224bc04(int);
}

extern "C" int StartNetworkRequest_0224b010(int x, int y, int z,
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
    int err = target_020765b8(target_022568b0);
    target_0224b108(801, target_02252490, err);
    return target_0224b920(11, err);
  }
  target_0224bc04(11);
  return 0;
}
