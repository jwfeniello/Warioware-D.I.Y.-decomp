
typedef unsigned char u8;
extern "C" {
extern int target_021a2bcc, target_021a2c8c;
extern struct GraphicsContext {
  u8 *data;
} target_021cb850;
int target_02031458(u8 *, int, int);
extern short target_021ff914[][5];
int target_021f5f7c(u8 *), target_020310a4(u8 *, int, int);
void target_0200aa2c(u8 *, short);
}
extern "C" void ov017_021f388c_usa_UpdateGraphicsToolFrame(u8 *editor,
                                                           int pressed) {
  GraphicsContext *ctx = &target_021cb850;
  if (target_02031458(ctx->data, target_021a2bcc, target_021a2c8c) <= 1)
    editor[0x1cda8] = 0;
  int enabled = editor[0x1cda8];
  if (target_021f5f7c(editor))
    enabled = 0;
  int tool = target_020310a4(ctx->data, target_021a2bcc, target_021a2c8c);
  int state = enabled ? !pressed : 2;
  target_0200aa2c(editor + 0xcbb8, target_021ff914[state][tool]);
}
