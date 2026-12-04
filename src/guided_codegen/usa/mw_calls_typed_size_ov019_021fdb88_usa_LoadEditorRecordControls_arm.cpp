typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
int target_0202d690(u8 *, int, int), target_021e389c(int, int, int),
    target_0202d6f8(u8 *, int, int), target_0200eed4(u8 *),
    target_02030a34(u8 *, int, int), target_02039dbc();
void target_022043bc(u8 *), target_0200ea20(u8 *, int),
    target_0200ef78(u8 *, u8 *), target_02203498(u8 *, u8 *, int, int),
    target_02203568(u8 *), target_0200ee2c(u8 *, int), target_0200e360(u8 *),
    target_021f168c(u8 *, int), target_02005b84(u8 *, int),
    target_021f6a54(u8 *), target_021f72fc(u8 *), target_021f7370(u8 *),
    target_021f7d38(u8 *), target_021fab54(u8 *), target_021f8e24(u8 *);
}

template <class Out, class A0, class A1, class A2>
inline void storeClampedValue(Out &output, A0 arg0, A1 arg1, A2 arg2) {
  output = target_021e389c(arg0, arg1, arg2);
}

extern "C" void ov019_021fdb88_usa_LoadEditorRecordControls(u8 *s,
                                                            int refresh) {
  u8 *rec;
  u8 **const model = &target_021cb850;
  u8 *fieldBase = s + 0x2b768;
  rec = *model + 0xbb89 + *(int *)(fieldBase) * 720;
  *(int *)(s + 178164) =
      target_021e389c(target_0202d690(rec + 48, 12, 8), 0, 3);
  *(int *)(s + 178168) =
      target_021e389c(target_0202d690(rec + 48, 20, 8), 0, 2);
  storeClampedValue(*(int *)(s + 178172), target_0202d690(rec + 48, 28, 8), 0,
                    4);
  *(short *)(s + 178176) = target_0202d6f8(rec + 60, 17, 10);
  *(short *)(s + 178178) = target_0202d6f8(rec + 60, 27, 10);
  *(int *)(s + 0x2b808) = 0;
  *(int *)(s + 0x2b850) = 0;
  *(int *)(s + 0x2b814) = *(int *)(fieldBase);
  s[0x58] |= 128;
  target_022043bc(s);
  target_0200ea20(s + 0x15158, 1);
  target_0200ef78(s + 0x15158, s + 0x148b8 + *(int *)(s + 0x2b76c) * 368);
  target_02203498(s, s + 0x147e0, refresh, 1);
  if (target_0200eed4(s + 0xd8d0) == 256)
    target_02203568(s);
  target_0200ee2c(s + 0x2da8, 1);
  target_0200ee2c(s + 0x2f18, target_02030a34(*model, *(int *)(s + 0x2b768),
                                              *(int *)(s + 0x2b76c)));
  target_0200ee2c(s + 14264, 0);
  target_0200ee2c(s + 15000, 0);
  target_0200ee2c(s + 16472, 0);
  target_0200ee2c(s + 16840, 0);
  target_0200ee2c(s + 17208, 0);
  target_0200ee2c(s + 17576, 0);
  target_0200ee2c(s + 21256, 0);
  target_0200ee2c(s + 21624, 0);
  target_0200e360(s + 0x4058);
  target_021f168c(s, 0);
  target_021f6a54(s);
  target_021f72fc(s);
  target_021f7370(s);
  target_021f7d38(s);
  target_021fab54(s);
  if (refresh)
    target_021f8e24(s);
  if (target_02039dbc())
    target_02005b84(s + 0x29e8, 362);
}