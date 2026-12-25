typedef long long Wide;
struct MotionWidget {
  char prefix[0x14];
  short screenX, screenY;
  char gap[0xb0];
  char graphics[20];
  unsigned short rotation;
  char padding[0x92];
  int x, y, speed, acceleration, angle, angularSpeed, angularAcceleration;
};
extern "C" {
extern const short FX_SinCosTable_[];
void UpdateSpriteImageMatrix(void *), TickDisplayObject(MotionWidget *, int);
}

/* One step of a sprite that flies by itself: its spin and speed change by their
 * accelerations, it moves the way it points, and its picture turns along. */
extern "C" void AdvanceWidgetMotion(MotionWidget *w, int dt) {
  w->angularSpeed = w->angularSpeed + (Wide)dt * w->angularAcceleration / 4096;
  w->angle = w->angle + (Wide)dt * w->angularSpeed / 4096;
  w->speed = w->speed + (Wide)dt * w->acceleration / 4096;
  unsigned short heading = (unsigned short)(w->angle >> 12);
  w->x = w->x + (Wide)w->speed * FX_SinCosTable_[2 * (heading >> 4)] * dt /
                    4096 / 4096;
  w->y = w->y - (Wide)w->speed * FX_SinCosTable_[2 * (heading >> 4) + 1] * dt /
                    4096 / 4096;
  w->screenX = w->x >> 12;
  w->screenY = w->y >> 12;
  w->rotation = heading;
  UpdateSpriteImageMatrix(w->graphics);
  TickDisplayObject(w, dt);
}