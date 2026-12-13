/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartNetworkRequest_0224ae98 ov030_0224ae98_usa_StartNetworkRequest
/* NAMES END */
extern "C" {
extern void *target_022568b0;
extern int target_022568c0[];
extern char target_0225244c[];
void target_0224b248();
int target_0224b160(int *), target_020766b4(void *, int *, void (*)(), int),
    target_020765b8(void *), target_0224b920(int, int);
void target_0224b108(int, char *, int), target_0224bc04(int);
}

extern "C" int StartNetworkRequest_0224ae98(int x, int y, int z,
                                                      int w, int option) {
  int result;
  if (target_0224b160(&result))
    return result;
  int *const args = target_022568c0;
  args[0] = x;
  args[1] = y;
  args[2] = z;
  args[3] = w;
  if (!target_020766b4(target_022568b0, args, target_0224b248, option)) {
    int err = target_020765b8(target_022568b0);
    target_0224b108(615, target_0225244c, err);
    return target_0224b920(7, err);
  }
  target_0224bc04(7);
  return 0;
}
