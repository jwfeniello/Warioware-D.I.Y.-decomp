extern "C" void target_021e2670(void *);
extern "C" void target_021e3020(void *);
extern "C" void target_021e2c84(void *);
extern "C" void target_021e3468(void *);
extern "C" void target_021e3640(void *);
extern "C" void target_021e3360(void *);
struct Component { virtual int entry0(); virtual int entry1(); virtual int entry2(); virtual int update(int); };

extern "C" int ov007_021def20_usa_virtual_update(unsigned char *self) {
 self[0x11fb5] = 0;
 target_021e2670(self);
 target_021e3020(self);
 target_021e2c84(self);
 target_021e3468(self);
 target_021e3640(self);
 int count = *(int *)(self + 0x11c38);
 if (count) {
  count--; *(int *)(self + 0x11c38) = count;
  if (count == 0) {
  for (int i=0;i<180;i++) ((int *)(self + 0x11968))[i]=0;
  target_021e3360(self);
  }
 }
 int offset = ((int **)self)[0][-3];
 return ((Component *)(self+0x38))->update(*(int *)(self+offset+28));
}
