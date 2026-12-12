/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceSceneScrollPosition ov016_021deecc_usa_AdvanceSceneScrollPosition
#define SetScrollScale target_021e4034
#define UpdateSceneDisplayWindow target_021e3fdc
/* NAMES END */
typedef unsigned char u8;
typedef void (*Update)(u8 *, int);
extern "C" {
void SetScrollScale(u8 *), UpdateSceneDisplayWindow(u8 *);
}
struct Widget {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void update(int);
};

extern "C" void AdvanceSceneScrollPosition(u8 *scene) {
  int adjust = (*(int **)scene)[-3];
  ((Widget *)(scene + 56))->update(*(int *)(scene + adjust + 28));
  if ((*(int *)(scene + 0xc6ec)) == (*(int *)(scene + 0xc6e8)))
    return;
  (*(int *)(scene + 0xc6ec)) += (*(int *)(scene + 0xc6f0));
  SetScrollScale(scene);
  if (((*(int *)(scene + 0xc6f0)) > 0 &&
       (*(int *)(scene + 0xc6ec)) >= (*(int *)(scene + 0xc6e8))) ||
      ((*(int *)(scene + 0xc6f0)) < 0 &&
       (*(int *)(scene + 0xc6ec)) <= (*(int *)(scene + 0xc6e8)))) {
    (*(int *)(scene + 0xc6ec)) = (*(int *)(scene + 0xc6e8));
    UpdateSceneDisplayWindow(scene);
  }
}
