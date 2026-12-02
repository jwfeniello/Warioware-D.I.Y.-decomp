typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" {
extern int target_022556cc[];
int target_0208fd44(int);
int target_020945dc();
int target_02094ec0();
int target_020947d0();
int target_0208fd10(int);
int target_0208fbc0();
int target_02098a70(int);
int target_0209a95c();
int target_0209c4ac();
int target_02244710();
int target_02243804(int);
int target_022440e8();
int target_02244974();
int target_02241c8c();
int target_02243958();
int target_02242960();
int target_022438b4(int, int);
int target_02214f28(int);
int target_022438d8(int *);
}
extern "C" void ov030_0222da90_usa_InitGame() {
  volatile unsigned short *ime = (volatile unsigned short *)0x4000208;
  unsigned short old = *ime;
  *ime = 0;
  target_0208fd44(0);
  *(volatile unsigned *)0x4001000 &= ~0x10000;
  if (!target_020945dc())
    target_02094ec0();
  if (!target_020947d0())
    target_02094ec0();
  target_0208fd10(0);
  target_0208fbc0();
  target_02098a70(-1);
  target_0209a95c();
  target_0208fd44(target_0209c4ac());
  *(volatile unsigned *)0x4001000 &= ~0x10000;
  target_02244710();
  target_02243804(target_022556cc[1]);
  target_022440e8();
  target_02244974();
  target_02241c8c();
  target_02243958();
  target_02242960();
  int work = target_022438b4(0x700, 32);
  target_02214f28(work);
  target_022438d8(&work);
}
