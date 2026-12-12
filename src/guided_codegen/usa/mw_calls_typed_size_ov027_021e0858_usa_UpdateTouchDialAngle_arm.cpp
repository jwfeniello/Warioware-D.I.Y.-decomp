/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTouchDialAngle ov027_021e0858_usa_UpdateTouchDialAngle
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define FX_Atan2Idx target_0208fa18
#define ConvertDialAngleToTempo target_021e1174
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 gTouchInput[];
u16 *GetTouchPosition(u8 *);
u16 FX_Atan2Idx(int, int);
int ConvertDialAngleToTempo(u8 *, int);
}

extern "C" void UpdateTouchDialAngle(u8 *s) {
  int angle;
  int x = GetTouchPosition(gTouchInput)[0];
  int y = GetTouchPosition(gTouchInput)[1];
  angle = FX_Atan2Idx(y - 92, x - 32);
  u16 base = *(u16 *)(s + 0x3004);
  unsigned current =
      base >= 0x4000 ? (u16)(base - 0x4000) : (u16)(base + 0xc000);
  int delta = angle - current;
  if (delta > 32768)
    delta -= 65536;
  if (delta < -32768)
    delta += 65536;
  if (delta < -base)
    delta = -base;
  *(int *)(s + 0xd1a0) = ConvertDialAngleToTempo(s, delta);
  *(u16 *)(s + 0xd19e) = angle;
}
