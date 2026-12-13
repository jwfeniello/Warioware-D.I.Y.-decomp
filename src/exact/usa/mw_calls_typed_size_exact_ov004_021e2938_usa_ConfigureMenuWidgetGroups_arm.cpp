/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildCompanyWidgetTree ov004_021e2938_usa_ConfigureMenuWidgetGroups
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define AttachSwingSpritesToList target_021dedb0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"

struct Receiver {
  u8 pad[56];
};
/* The receiver passed to the sprites: the scene seen as its control base
 * (a C++ base class at 0x38), which is how the callbacks address it. */
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
/* Layout record tables (64 bytes a sprite), one per group. */
extern "C" {
extern u8 target_021ea7fc[];
extern u8 target_021ea87c[];
extern u8 target_021ed658[];
extern u8 target_021ed758[];
extern u8 target_021ed918[];
extern u8 target_021edad8[];
extern u8 target_021edc98[];
extern u8 target_021ede98[];
extern u8 target_021ee118[];
extern u8 target_021ee618[];
extern u8 target_021ee9d8[];
extern u8 target_021eedd8[];
extern u8 target_021ef298[];
extern u8 target_021efb18[];
void AttachSpriteWidgetToVector(void *, void *, u8 *, int, Parent *, int, int, int),
    AttachSwingSpritesToList(void *, void *, u8 *, int, Parent *, int, int, int);
int AttachChildToVector_02010eb0(void *, void *);

}
#define RECEIVER(s) ((Parent *)(Scene *)(s))
#define GROUP(s, list, sprites, layouts, count) \
  AttachSpriteWidgetToVector(&(s)->lists[list], (s)->sprites, layouts, count, RECEIVER(s), \
                  (s)->spriteFiles.palette, (s)->spriteFiles.characters, 0)
/* The addresses of these members are written as byte offsets, as in the
 * matched code; &s->member compiles differently here. */
#define AT(s, member) ((u8 *)((unsigned)(s) + (unsigned)&((CompanyScene *)0)->member))

/* Builds the scene's widget tree: every sprite group gets the CompanyO0
 * sprite files and its layout records and is attached to its list; sets
 * which widget the sprites follow (the job detail, a lesson sprite and a
 * sprites19BC0 sprite follow widgets[1]; the job list, the step rows and
 * listSprites[13] and [14] follow widgets[0]; the scroll bar sprites
 * listSprites[2]-[10] follow the handle, listSprites[1]); numbers the
 * selectable job list sprites 18-21 and step rows 6-9 as 0-3; then
 * attaches the lists, widgets, keyboard, prompt and speech window and
 * fade to the scene's control. */
extern "C" void BuildCompanyWidgetTree(CompanyScene *s) {
  GROUP(s, COMPANY_GROUP_LOBBY, lobbySprites, target_021ede98, 0xA);
  AttachSwingSpritesToList(&s->lists[COMPANY_GROUP_ZOOM], s->zoomSprites, target_021ea7fc, 2,
                  RECEIVER(s), s->spriteFiles.palette, s->spriteFiles.characters, 0);
  GROUP(s, COMPANY_GROUP_JOBS, jobSprites, target_021ed758, 7);
  GROUP(s, COMPANY_GROUP_JOB_LIST, jobListSprites, target_021ef298, 0x22);
  GROUP(s, COMPANY_GROUP_JOB_DETAIL, jobDetailSprites, target_021ea87c, 4);
  GROUP(s, COMPANY_GROUP_CLASS, classSprites, target_021eedd8, 0x13);
  GROUP(s, COMPANY_GROUP_LESSONS, lessonSprites, target_021ee9d8, 0x10);
  GROUP(s, COMPANY_GROUP_LIST, listSprites, target_021ee618, 0xF);
  GROUP(s, COMPANY_GROUP_8, sprites19BC0, target_021edad8, 7);
  GROUP(s, COMPANY_GROUP_STEPS, stepSprites, target_021ee118, 0xA);
  GROUP(s, COMPANY_GROUP_DOJO, dojoSprites, target_021efb18, 0x4A);
  GROUP(s, COMPANY_GROUP_PROBLEM, problemSprites, target_021edc98, 8);
  GROUP(s, COMPANY_GROUP_12, sprites22A10, target_021ed658, 4);
  GROUP(s, COMPANY_GROUP_HINT, hintSprites, target_021ed918, 7);
  for (int i = 0; i < 4; ++i)
    s->jobDetailSprites[i].follow = &s->widgets[1];
  s->lessonSprites[3].follow = &s->widgets[1];
  s->sprites19BC0[3].follow = &s->widgets[1];
  s->listSprites[13].follow = &s->widgets[0];
  s->listSprites[14].follow = &s->widgets[0];
  for (int i = 0; i < 34; i++) {
    s->jobListSprites[i].follow = &s->widgets[0];
    if (i >= 18 && i <= 21)
      s->jobListSprites[i].id = i - 18;
  }
  for (int i = 0; i < 10; i++) {
    s->stepSprites[i].follow = &s->widgets[0];
    if (i >= 6 && i <= 9)
      s->stepSprites[i].id = i - 6;
  }
  for (int i = 2; i <= 10; i++)
    s->listSprites[i].follow = &s->listSprites[1];
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[0]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[1]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[4]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[2]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[5]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[6]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[7]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[8]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[9]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[10]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[11]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[12]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[13]);
  AttachChildToVector_02010eb0(&s->base.control, &s->lists[3]);
  AttachChildToVector_02010eb0(&s->base.control, &s->widgets[0]);
  AttachChildToVector_02010eb0(&s->base.control, &s->widgets[3]);
  AttachChildToVector_02010eb0(&s->base.control, &s->widgets[4]);
  AttachChildToVector_02010eb0(&s->base.control, AT(s, widgets[2]));
  AttachChildToVector_02010eb0(&s->base.control, AT(s, widgets[1]));
  AttachChildToVector_02010eb0(&s->base.control, AT(s, keyboard));
  AttachChildToVector_02010eb0(&s->base.control, AT(s, promptSprite));
  AttachChildToVector_02010eb0(&s->base.control, &s->base.promptList);
  AttachChildToVector_02010eb0(&s->base.control, &s->speechWindow);
  AttachChildToVector_02010eb0(&s->base.control, &s->fade);
}
