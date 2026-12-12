/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTwoLineTextPreview main_020416b0_usa_Function
#define FormatTwoLineText target_0202d44c
#define strcpy target_020ab428
#define DrawOffsetText target_02041740
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

extern "C" {
extern const u8 target_020b802c[];
extern const s16 target_020b805c[];
extern const s16 target_020b8086[];
void FormatTwoLineText(void *, void *);
void strcpy(void *);
void DrawOffsetText(void *, void *, int, int, int, int, int, int, int);

void DrawTwoLineTextPreview(u8 *obj, void *src, int flag) {
  if (flag)
    FormatTwoLineText(src, obj + 0x1d4);
  else
    strcpy(obj + 0x1d4);
  s32 i = *(s32 *)(obj + 0x1c8);
  DrawOffsetText(obj, obj + 0x1d4, target_020b805c[i], target_020b8086[i], 0x10, 3,
                  target_020b802c[i], 0x3b, 0x24c - 0x3b);
}
}
