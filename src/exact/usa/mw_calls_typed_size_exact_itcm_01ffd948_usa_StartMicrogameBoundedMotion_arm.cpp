/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMicrogameBoundedMotion itcm_01ffd948_usa_StartMicrogameBoundedMotion
#define FX_Atan2 target_0208f860
/* NAMES END */
// Starts a stopped object moving inside its MoveInArea area: pattern 2 picks
// a random direction (or heads back into the area if outside it), pattern 3
// moves left or right at random.
//
// Retail indexes the objects from the start of the runtime rather than from
// `objects`, so this file keeps its own view of a MicrogameObject shifted by
// 0x50 (ShiftedObject); the field names match microgame.h.
#include "wwdiy/microgame.h"

#define GetObjectAnimationByte target_02030fec
#define Atan2 FX_Atan2
#define _s32_div_f target_020b3f68
#define NextMicrogameRandomValue target_01ff8024
#define SpeedTable target_020b7d28   // 20.12 pixels per tick, by speed setting
#define SinCosTable target_020ba9c0  // (sin, cos) pairs, 4096 = 1.0
extern "C" {
int GetObjectAnimationByte(u8 *game, int object), Atan2(int y, int x),
    _s32_div_f(int, int);
unsigned NextMicrogameRandomValue(u8 *random);
extern const int SpeedTable[];
extern const short SinCosTable[];
}

#define PI_FX 0x3243  // pi in 4.12

struct ShiftedObject {  // MicrogameObject at offset -0x50
  u8 pad0[0x58];
  int x, y;
  u8 pad60[0x6c - 0x60];
  int speed;
  u8 pad70[0x7c - 0x70];
  int movementMode;                       // movementArgs[MOVE_MODE]
  u8 pad80[0x84 - 0x80];
  int areaLeft, areaTop, areaRight, areaBottom;
  u16 angle;
  u8 pad96[2];
  int velocityX, velocityY;
  u8 padA0[4];
  int art;
  u8 padA8[0x100 - 0xa8];
  int contactRight[4], contactLeft[4], contactTop[4], contactBottom[4];
  u8 pad140[0x2a14 - 0x140];
};
WWDIY_CHECK(CheckShiftedArt, OFFSET_OF(ShiftedObject, art) ==
                                 OFFSET_OF(MicrogameRuntime, objects[0].art));
WWDIY_CHECK(CheckShiftedBounds,
            OFFSET_OF(ShiftedObject, contactRight) ==
                OFFSET_OF(MicrogameRuntime, objects[0].contactRight));
WWDIY_CHECK(CheckShiftedSize, sizeof(ShiftedObject) == sizeof(MicrogameObject));

struct ShiftedObjects {
  ShiftedObject object[15];
};

extern "C" void StartMicrogameBoundedMotion(MicrogameRuntime *runtime,
                                                              int id) {
  u8 *s = (u8 *)runtime;
  ShiftedObjects *st = (ShiftedObjects *)s;
  int size = (GetObjectAnimationByte(runtime->game, id) + 1) * 16;
  ShiftedObject *o = &st->object[id];
  int art = o->art;
  int half = size / 2;
  // The area, shrunk so the art's visible pixels stay inside.
  int left = o->areaLeft + half - o->contactLeft[art],
      right = o->areaRight - half + o->contactRight[art] + 1,
      top = o->areaTop + half - o->contactTop[art],
      bottom = o->areaBottom - half + o->contactBottom[art] + 1;
  int speed;
  int x = o->x, y = o->y;
  if (o->velocityX == 0 && o->velocityY == 0) {
    u16 angle = NextMicrogameRandomValue(s + OFFSET_OF(MicrogameRuntime, random));
    st->object[id].angle = angle;
    speed = SpeedTable[st->object[id].speed];
    switch (st->object[id].movementMode) {
    case 2:
      if (x < (left << 12) || x > (right << 12) || y < (top << 12) ||
          y > (bottom << 12)) {
        // Outside the area: head for its centre instead.
        int dx = (((left + right) << 12) / 2 - x) / 4096,
            dy = (((top + bottom) << 12) / 2 - y) / 4096;
        st->object[id].angle = _s32_div_f(Atan2(dy, dx) << 15, PI_FX);
      }
      st->object[id].velocityX =
          speed * SinCosTable[(st->object[id].angle >> 4) * 2 + 1] / 4096;
      st->object[id].velocityY =
          speed * SinCosTable[(st->object[id].angle >> 4) * 2] / 4096;
      break;
    case 3: {
      int v;
      if (NextMicrogameRandomValue(s + OFFSET_OF(MicrogameRuntime, random)) & 1)
        v = -speed / 2;
      else
        v = speed / 2;
      st->object[id].velocityX = v;
      st->object[id].velocityY = 0;
    }
      break;
    }
  }
}
