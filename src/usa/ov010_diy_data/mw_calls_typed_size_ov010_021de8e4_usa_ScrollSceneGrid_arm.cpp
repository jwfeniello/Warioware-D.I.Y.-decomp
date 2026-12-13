/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateDiyData ov010_021de8e4_usa_ScrollSceneGrid
#define SetControlVisibility target_0200ea20
#define StartInterpolationReversed target_0200c558
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/diy_data.h"
typedef unsigned char u8;
/* The scene's control (base.control); its virtual slot 3 updates it with
 * the frame time. */
struct View {
  virtual void f0();
  virtual void f1();
  virtual void f2();
  virtual void update(int);
};
extern "C" {
void SetControlVisibility(void *, int);
int StartInterpolationReversed(int, int, int, int, int);
}

/* The screen's per-frame update (Thunk_ScrollSceneGrid): while a page
 * slides, moves the medals' background (main BG0) and the medal list one
 * frame, shows only the medal sprites on or near the screen (a "new" mark only
 * for a new medal) and hides buttons[1] until the slide ends; then updates
 * the scene's control with the frame time. */
extern "C" void UpdateDiyData(DiyData *data) {
  if (data->scrollFrames) {
    --data->scrollFrames;
    data->scrollX =
        StartInterpolationReversed(DIY_DATA_PAGE_FRAMES - data->scrollFrames, 0, DIY_DATA_PAGE_FRAMES,
                        data->scrollFrom, data->scrollTo);
    gScreens[SCREEN_MAIN].bgScroll[0][0] = -data->scrollX;
    data->gridList.x = data->scrollX;
    for (int i = 0; i < DIY_DATA_MEDALS; ++i) {
      short x = data->gridSprites[i].screenX;
      if (x < DIY_DATA_VISIBLE_LEFT || x > DIY_DATA_VISIBLE_RIGHT) {
        SetControlVisibility(&data->gridSprites[DIY_DATA_GRID_FRAME + i], 0);
        SetControlVisibility(&data->gridSprites[DIY_DATA_GRID_PICTURE + i], 0);
        SetControlVisibility(&data->gridSprites[DIY_DATA_GRID_NEW + i], 0);
      } else {
        SetControlVisibility(&data->gridSprites[DIY_DATA_GRID_FRAME + i], 1);
        SetControlVisibility(&data->gridSprites[DIY_DATA_GRID_PICTURE + i], 1);
        if (data->medalNew[i])
          SetControlVisibility(&data->gridSprites[DIY_DATA_GRID_NEW + i], 1);
      }
    }
    SetControlVisibility(&data->buttons[1], 0);
    if (!data->scrollFrames)
      SetControlVisibility(&data->buttons[1], 1);
  }
  /* The frame time from the virtual base (vtable[-3] holds its offset). */
  ((View *)&data->base.control)->update(*(int *)((u8 *)data + (*(int **)data)[-3] + DIY_DATA_VIRTUAL_BASE_TIME));
}
