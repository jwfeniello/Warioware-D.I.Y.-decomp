/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepCanvasBrushOutline main_02013918_usa_StepCanvasBrushOutline
#define StampCanvasBrush target_02012e3c
/* NAMES END */
struct Outline {
  char pad[44];
  int x, y, endX, endY, step, width, height;
};
extern "C" void StampCanvasBrush(Outline *, int, int, int);

extern "C" int StepCanvasBrushOutline(Outline *c) {
  for (int i = 0; i < 2; ++i) {
    if (c->step <= c->width) {
      if (c->x <= c->endX)
        StampCanvasBrush(c, c->x + c->step, c->y, 0);
      else
        StampCanvasBrush(c, c->x - c->step, c->y, 0);
    } else {
      if (c->y <= c->endY)
        StampCanvasBrush(c, c->endX, c->y + (c->step - c->width), 0);
      else
        StampCanvasBrush(c, c->endX, c->y - (c->step - c->width), 0);
    }
    if (c->step <= c->height) {
      if (c->y <= c->endY)
        StampCanvasBrush(c, c->x, c->y + c->step, 0);
      else
        StampCanvasBrush(c, c->x, c->y - c->step, 0);
    } else {
      if (c->x <= c->endX)
        StampCanvasBrush(c, c->x + (c->step - c->height), c->endY, 0);
      else
        StampCanvasBrush(c, c->x - (c->step - c->height), c->endY, 0);
    }
    if (c->step == c->width + c->height)
      return 1;
    ++c->step;
  }
  return 0;
}
