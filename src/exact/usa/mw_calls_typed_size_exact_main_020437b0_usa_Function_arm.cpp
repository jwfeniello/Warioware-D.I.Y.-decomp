/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuTextScroll main_020437b0_usa_Function
#define HandleResourceChunk1A target_0200b8a0
#define gTouchInput target_020c97d8
#define gKeyInput target_020c975c
#define gFont target_021a0a38
#define GetInputStateByte810 target_020059d8
#define PlaySoundEffect target_02005ba4
#define ClampByteMax target_02043a90
#define ReadMessageGlyph target_02042ebc
#define ResetChildAndCounters target_02043d28
#define ResetTextCursorRow target_02043d08
#define DrawOrientedTaggedText target_0200bf04
#define MeasureTextLine target_0200b678
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
struct Flags { u8 busy : 1; u8 active : 1; u8 done : 1; u8 paused : 1; u8 skip : 1; u8 rest : 3; };
#define FLAGS(p) U8(p, 0xcc)
#define FL(p) (*(Flags *)((u8 *)(p) + 0xcc))

struct ParseState {
  u16 code;
  u8 pad[0x22];
  u8 more;
  u8 pad2[3];
};

extern "C" {
extern u8 gTouchInput[];
extern u8 gKeyInput[];
extern u8 gFont[];
int GetInputStateByte810(void *);
void PlaySoundEffect(void *, int);
void target_02043b68(void *, int);
void ClampByteMax(void *, int);
int ReadMessageGlyph(void *, s8 *, void *, ParseState *, void *);
void HandleResourceChunk1A();
void ResetChildAndCounters(void *);
void ResetTextCursorRow(void *);
void DrawOrientedTaggedText(void *, int, int, int, s8 *, void *, int);
int MeasureTextLine(void *, int, s8 *, int);
void QueueCanvasToVram(void *, int, int);

void UpdateMenuTextScroll(u8 *obj) {
  int lim = 0x17;
  if (U8(obj, 0xcd) != 0)
    lim = 0x1e;
  if (FL(obj).busy)
    return;
  if (GetInputStateByte810(gTouchInput) != 0 || (*(u32 *)(gKeyInput + 4) & 1)) {
    if (!FL(obj).paused) {
      FL(obj).skip = 1;
    } else {
      PlaySoundEffect(obj + 0xd0, 0x19);
      FL(obj).paused = 0;
    }
  }
  u32 fl = FLAGS(obj);
  if ((u32)(fl << 28) >> 31) {
    FL(obj).skip = 0;
    return;
  }
  if (S32(obj, 0xbc) >= 0) {
    if (--S32(obj, 0xbc) >= 0)
      return;
    if (!FL(obj).active)
      return;
    if (U8(obj, 0xc5) >= lim)
      return;
    target_02043b68(obj, U8(obj, 0xc5));
    return;
  }
  if ((u32)(fl << 30) >> 31) {
    int c5 = U8(obj, 0xc5);
    if (c5 < lim - 2) {
      U8(obj, 0xc5) = c5 + 4;
      ClampByteMax(obj + 0xc5, (u8)(lim - 2));
      target_02043b68(obj, U8(obj, 0xc5));
      return;
    }
    if ((u32)(fl << 29) >> 31)
      return;
    u8 *text = *(u8 **)(obj + 0x68);
    if (text == 0)
      return;
    s8 *cur = (s8 *)(text + S32(obj, 0xb8));
    if (cur == 0 || *cur == 0) {
      FL(obj).done = 1;
      return;
    }
    s8 buf[0x20];
    ParseState st;
    do {
      st.code = 0xffff;
      st.more = 0;
      S32(obj, 0xb8) += ReadMessageGlyph(cur, buf, obj + 0xc6, &st, (void *)HandleResourceChunk1A);
      switch (st.code) {
      case 0:
        ResetChildAndCounters(obj);
        break;
      case 1:
        FL(obj).paused = 1;
        break;
      case 4:
        break;
      case 0x12:
        break;
      }
    } while (st.more != 0);
    if (st.code != 0xffff)
      return;
    if (buf[0] == 0) {
      FL(obj).done = 1;
      return;
    }
    if (buf[0] == 10)
      ResetTextCursorRow(obj);
    if (S16(obj, 0xca) >= 0x14)
      return;
    DrawOrientedTaggedText(obj + 0x54, S16(obj, 0xc8) + 2, S16(obj, 0xca), U8(obj, 0xc6), buf,
                    (void *)HandleResourceChunk1A, 0);
    S16(obj, 0xc8) += MeasureTextLine(gFont, 2, buf, 0);
    QueueCanvasToVram(obj, 0x26, 0x200);
    S32(obj, 0xc0) = U8(obj, 0xc4);
  } else {
    int c5 = U8(obj, 0xc5);
    if (c5 == 0)
      return;
    int n = c5 - 4;
    target_02043b68(obj, n <= 0 ? -1 : n);
    if (n < 0)
      n = 0;
    if (n > lim - 2)
      n = lim - 2;
    U8(obj, 0xc5) = n;
  }
}
}
