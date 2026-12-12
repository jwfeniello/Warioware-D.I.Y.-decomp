/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderRecordSlotPreviews ov008_021e2c6c_usa_RenderRecordSlotPreviews
#define gRandom target_01ffe200
#define IsValidArchiveHeader target_0202da58
#define NextMicrogameRandomValue target_01ff8024
#define Alloc target_02002840
#define ConstructMicrogameRuntime_01ff9bc0 target_01ff9bc0
#define ResetMicrogameRuntime target_01ff9ccc
#define DecodeMicrogameRulesAndInitializeObjects target_01ff9e48
#define InitCanvasSurface target_01ff82f0
#define DrawMicrogameThumbnail target_0202c934
#define DestructMicrogameRuntime target_01ff9ca0
#define OperatorDelete_02002878 target_02002878
#define InitPreviewDescriptor target_02016854
#define GetSpriteTileOffsetForEngine target_020168f8
/* NAMES END */
typedef unsigned char u8;
struct Canvas {
  u8 bytes[40];
};
extern "C" {
extern int target_021a2bec, target_021a2c34;
extern u8 gRandom[];
int IsValidArchiveHeader(u8 *), NextMicrogameRandomValue(u8 *);
u8 *Alloc(unsigned), *ConstructMicrogameRuntime_01ff9bc0(u8 *);
void ResetMicrogameRuntime(u8 *, int), DecodeMicrogameRulesAndInitializeObjects(u8 *),
    InitCanvasSurface(Canvas *, int, int),
    DrawMicrogameThumbnail(u8 *, Canvas *, int, int, int), DestructMicrogameRuntime(u8 *),
    OperatorDelete_02002878(u8 *), InitPreviewDescriptor(u8 *, Canvas *, int, int),
    GetSpriteTileOffsetForEngine(u8 *);
}

extern "C" void RenderRecordSlotPreviews(u8 *s) {
  u8 *work;
  u8 *record;
  int i;
  if (target_021a2c34)
    return;
  for (i = 0; i < 2; i++) {
    record = s + 0x24c8 + i * 65536;
    if (IsValidArchiveHeader(record)) {
      work = Alloc(0x321e4);
      if (work)
        work = ConstructMicrogameRuntime_01ff9bc0(work);
      ResetMicrogameRuntime(work, NextMicrogameRandomValue(gRandom));
      *(u8 **)work = record;
      DecodeMicrogameRulesAndInitializeObjects(work);
      Canvas *c = &((Canvas *)(s + 0x224d8))[i];
      InitCanvasSurface(c, 24, 16);
      DrawMicrogameThumbnail(work, c, 1, 0, 1);
      if (work) {
        DestructMicrogameRuntime(work);
        OperatorDelete_02002878(work);
      }
    }
  }
  InitPreviewDescriptor(s + 0x2fb44, &((Canvas *)(s + 0x224d8))[target_021a2bec], 39,
                  1);
  GetSpriteTileOffsetForEngine(s + 0x2fb44);
}
