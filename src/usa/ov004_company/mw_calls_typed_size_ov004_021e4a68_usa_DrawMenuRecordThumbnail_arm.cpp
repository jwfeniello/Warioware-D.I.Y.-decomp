/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowJobDetails ov004_021e4a68_usa_DrawMenuRecordThumbnail
#define ShowButtonStateAndPlaySound target_02037bd4
#define DrawCenteredTextPanel target_021de738
#define DrawCachedSpriteLabel target_021deb3c
#define ShowNumberSprites target_021e4eb4
#define CopySurfacePixelRegion target_01ff84c8
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define ShowJobDetails_data_021ea6cc target_021ea6cc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
void ShowButtonStateAndPlaySound(CompanyScene *, CompanySprite *, int, int, int);
void DrawCenteredTextPanel(CompanyLabels *, int, int, const char *, int, int, int, int, int, int, int,
                     int, int, int),
    DrawCachedSpriteLabel(CompanyLabels *, int, CompanySprite *, const char *, int, int);
void ShowNumberSprites(CompanyScene *, CompanySprite *, int, int, int),
    CopySurfacePixelRegion(CanvasSurface *, int, int, int, int, CanvasSurface *, int, int),
    QueueCanvasToVramDmaCopy(CanvasSurface *, int, int, int, int);
extern const u8 ShowJobDetails_data_021ea6cc[];     /* per job: the mark's animation (0 or 1) */
}

/* VRAM targets (GRAPHICS_* of wwdiy/canvas.h). */
#define TARGET_SUB_BG1 (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1)
#define TARGET_SUB_OBJ (GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)
/* A job thumbnail: 96 x 64 pixels, two to a row in jobThumbnails; sent to
 * sub BG1 as 8 rows of 12 tiles (384 bytes) from character 448, 32
 * characters a row. */
#define THUMB_W 96
#define THUMB_H 64
#define THUMB_ROWS 8
#define THUMB_ROW_BYTES 384
#define THUMB_FIRST_TILE 448
#define THUMB_ROW_TILES 32
#define PANEL_FIRST_TILE 896

/* Shows job `job` in the job room: its number, its name on the name
 * sprite, its thumbnail, its description in a text panel and its mark. */
extern "C" void ShowJobDetails(CompanyScene *s, int job) {
  ShowNumberSprites(s, &s->jobDetailSprites[COMPANY_JOB_NUMBER], job + 1, 1, 1);
  DrawCachedSpriteLabel(&s->labels, TARGET_SUB_OBJ, &s->jobDetailSprites[COMPANY_JOB_NAME],
                        s->jobNames[job], 0, 1);
  CopySurfacePixelRegion(&s->jobThumbnail, 0, 0, THUMB_W, THUMB_H, &s->jobThumbnails, (job % 2) * THUMB_W,
                  (job / 2) * THUMB_H);
  for (int i = 0; i < THUMB_ROWS; ++i)
    QueueCanvasToVramDmaCopy(&s->jobThumbnail, TARGET_SUB_BG1, i * THUMB_ROW_BYTES,
                             (i * THUMB_ROW_TILES + THUMB_FIRST_TILE) * 32, THUMB_ROW_BYTES);
  DrawCenteredTextPanel(&s->labels, TARGET_SUB_BG1, PANEL_FIRST_TILE, s->jobDescriptions[job], 14, 5, 16, 8,
                  0, 14, 0, 2, 0, 0);
  if (ShowJobDetails_data_021ea6cc[job])
    ShowButtonStateAndPlaySound(s, &s->jobDetailSprites[COMPANY_JOB_MARK], 0, 1, 0);
  else
    ShowButtonStateAndPlaySound(s, &s->jobDetailSprites[COMPANY_JOB_MARK], 0, 0, 0);
}
