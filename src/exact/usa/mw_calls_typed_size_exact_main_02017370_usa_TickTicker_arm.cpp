/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TickTicker main_02017370_usa_TickTicker
#define DrawOrientedText target_020175e4
#define MeasureMessageGlyph target_0200b7d4
#define GetUtf8SequenceLength target_020011ec
#define MemCopyBytes target_020a8c44
#define GetTextMaxLineWidth target_0200b738
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


typedef void (*DrawFn)(u8 *obj, int a, int b, int c, int w, int h);

struct TextState {
    u8 pad0[0x10];
    const u8 *ptr; /* +0x10 */
    u8 pad14[8];
    s32 color;     /* +0x1c */
    u8 pad20[4];
};
struct Frame {
    TextState st;  /* retail sp+0x08 */
    char buf[0x20]; /* retail sp+0x2c */
};

extern "C" void MeasureMessageGlyph(int c, TextState *st);
extern "C" int GetUtf8SequenceLength(const u8 *s);
extern "C" void MemCopyBytes(void *dst, const void *src, int n);
extern "C" void DrawOrientedText(u8 *obj, int x, int a, int color, int flags, char *s);
extern "C" int GetTextMaxLineWidth(u32 font, int a, char *s);

#define F32(o) (*(s32 *)(self + (o)))
#define DRAW(x, w) ((*(DrawFn *)(*(u8 **)(self + 0x1c) + 8))(self + 8, 1, (x), 0, (w), F32(0x4c) << 3))
#define WIDTH() (F32(0x34) + 0x20 > 0x200 ? 0x200 - F32(0x34) : 0x20)

extern "C" void TickTicker(u8 *self) {
    Frame f;
    u8 *text = *(u8 **)(self + 0x40);
    if (text == 0)
        return;
    s32 at = F32(0x48);
    if (at < 0) {
        F32(0x48) = at + 1;
        if (at + 1 == 0)
            self[0x51] = 1;
        { s32 x = F32(0x34); s32 h = F32(0x4c) << 3; int w = x + 0x20 <= 0x200 ? 0x20 : 0x200 - x; (*(DrawFn *)(*(u8 **)(self + 0x1c) + 8))(self + 8, 1, x, 0, w, h); }
        F32(0x34) += 0x20;
        if (F32(0x34) > 0x200) {
            F32(0x34) -= 0x200;
            DRAW(0, 0x20);
        }
        return;
    }
    const u8 *p = text + at;
    if (*(s8 *)p == 0) {
        F32(0x38) = 2;
        F32(0x48) = -12;
        return;
    }
    f.st.ptr = p;
    f.st.color = F32(0x38);
    while (*f.st.ptr != 0) {
        int c = *f.st.ptr;
        if (c == 0x1a) {
            f.st.ptr++;
            F32(0x48) += *f.st.ptr;
            MeasureMessageGlyph(c, &f.st);
        } else {
            int n = GetUtf8SequenceLength(f.st.ptr);
            MemCopyBytes(f.buf, *(u8 **)(self + 0x40) + F32(0x48), n);
            F32(0x48) += n;
            f.buf[n] = 0;
            break;
        }
    }
    F32(0x38) = f.st.color;
    { s32 x = F32(0x34); s32 h = F32(0x4c) << 3; int w = x + 0x20 <= 0x200 ? 0x20 : 0x200 - x; (*(DrawFn *)(*(u8 **)(self + 0x1c) + 8))(self + 8, 1, x, 0, w, h); }
    DrawOrientedText(self + 0x20, F32(0x34), 3, F32(0x38), 0x209, f.buf);
    s32 x = F32(0x34);
    int adv = GetTextMaxLineWidth(*(u32 *)(self + 4), 0, f.buf);
    F32(0x34) = F32(0x34) + adv;
    if (F32(0x34) > 0x200) {
        F32(0x34) -= 0x200;
        DRAW(0, 0x20);
        DrawOrientedText(self + 0x20, x - 0x200, 3, F32(0x38), 0x209, f.buf);
    }
}
