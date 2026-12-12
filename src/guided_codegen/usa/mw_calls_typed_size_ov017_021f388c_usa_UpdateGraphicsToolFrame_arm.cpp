/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateGraphicsToolFrame ov017_021f388c_usa_UpdateGraphicsToolFrame
#define GetObjectAnimationByte16 target_02031458
#define CheckGraphicsToolRestriction target_021f5f7c
#define GetObjectAnimationByte15 target_020310a4
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */

typedef unsigned char u8;
extern "C" {
extern int target_021a2bcc, target_021a2c8c;
extern struct GraphicsContext {
  u8 *data;
} target_021cb850;
int GetObjectAnimationByte16(u8 *, int, int);
extern short target_021ff914[][5];
int CheckGraphicsToolRestriction(u8 *), GetObjectAnimationByte15(u8 *, int, int);
void SetSpriteAnimationIndex(u8 *, short);
}
extern "C" void UpdateGraphicsToolFrame(u8 *editor,
                                                           int pressed) {
  GraphicsContext *ctx = &target_021cb850;
  if (GetObjectAnimationByte16(ctx->data, target_021a2bcc, target_021a2c8c) <= 1)
    editor[0x1cda8] = 0;
  int enabled = editor[0x1cda8];
  if (CheckGraphicsToolRestriction(editor))
    enabled = 0;
  int tool = GetObjectAnimationByte15(ctx->data, target_021a2bcc, target_021a2c8c);
  int state = enabled ? !pressed : 2;
  SetSpriteAnimationIndex(editor + 0xcbb8, target_021ff914[state][tool]);
}
