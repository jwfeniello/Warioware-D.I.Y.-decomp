
typedef unsigned char u8;
extern "C" {
extern int target_021a2bcc, target_021a2c8c;
extern struct GraphicsContext {
  u8 *data;
} target_021cb850;
int target_02031458(u8 *, int, int);
int target_0203127c(u8 *, int), target_0203135c(u8 *);
void target_02011960(u8 *, int, int);
}
extern "C" void ov017_021f37f0_usa_UpdateGraphicsToolControls(u8 *editor) {
  int mode;
  int current;
  int limit;
  u8 *ctx = (u8 *)&target_021cb850;
  mode = target_02031458(*(u8 **)ctx, target_021a2bcc, target_021a2c8c);
  current = target_0203127c(*(u8 **)ctx, target_021a2bcc);
  limit = target_0203135c(*(u8 **)ctx);
  target_02011960(editor + 0xc530, mode == 4 || current > limit, 0);
  target_02011960(editor + 0xc6a0, mode == 1, 0);
}
