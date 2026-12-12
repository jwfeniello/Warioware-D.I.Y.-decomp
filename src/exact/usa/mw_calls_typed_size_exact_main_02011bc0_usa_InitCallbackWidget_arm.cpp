/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCallbackWidget main_02011bc0_usa_InitCallbackWidget
#define ConstructMenuControlBase target_0200fe84
/* NAMES END */
typedef unsigned char u8;
class Receiver;
typedef void (Receiver::*Callback)(void *);
extern "C" {
extern Callback target_020c050c[], target_020bfc00;
extern int target_020c0808[];
void ConstructMenuControlBase(u8 *);
}

#pragma always_inline on
static inline void SetCallback(u8 *self, Callback cb) {
  *(Callback *)(self + 0xe0) = *&cb;
}

extern "C" u8 *InitCallbackWidget(u8 *self) {
  ConstructMenuControlBase(self);
  *(int **)self = target_020c0808;
  *(short *)(self + 0xd6) = 0;
  *(short *)(self + 0xd8) = 0;
  self[0xda] = 0;
  self[0xdb] = 0;
  struct CB2 { int words[2]; };
  CB2 t;
  t.words[0] = ((CB2 *)&target_020bfc00)->words[0];
  t.words[1] = ((CB2 *)&target_020bfc00)->words[1];
  *(int *)(self + 0xdc) = 0;
  *(CB2 *)(self + 0xe0) = t;
  *(u8 **)(self + 0x58) = self;
  *(Callback *)(self + 0x6c) = target_020c050c[4];
  *(Callback *)(self + 0x7c) = target_020c050c[3];
  *(Callback *)(self + 0x74) = target_020c050c[6];
  self[0x20] |= 64;
  return self;
}
