/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionArrangementTimelineMarkers ov013_021e1d4c_usa_PositionArrangementTimelineMarkers
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManagerHigh[];
}

extern "C" void PositionArrangementTimelineMarkers(u8 *s) {
  short x = 0;
  short y = 0;
  int t = *(int *)(s + 0x18640);
  if ((*(u8 **)(gSaveManagerHigh + 0xb2c))[258] >= 13 && t >= 0xb40000)
    y += 72;
  x += (long long)(t % 0xb40000) * 236 / 0xb40000ull;
  x += 10;
  *(short *)(s + 0x6e94) = x;
  *(short *)(s + 0x6e96) = y + 75;
  *(short *)(s + 0x6d24) = x;
  *(short *)(s + 0x6d26) = y + 43;
}
