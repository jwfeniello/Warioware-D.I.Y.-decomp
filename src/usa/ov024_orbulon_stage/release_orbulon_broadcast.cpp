#include "wwdiy/orbulon_stage.h"
#include "wwdiy/display.h"

extern "C" void FreeMessageBank(MessageBank *, int bank), ReleaseImageBuffer(CanvasSurface *),
    ReleaseTilemapCells(BgLayer *);
extern "C" MessageBank gMessageBank;

#define REMOVE_SPRITE(sprite) \
  DISPLAY_VIRTUAL(&stage->play.stepList)->RemoveChild((DisplayObject *)(sprite))

// The broadcast is over (OrbulonStage_PrepareSession): takes its sprites and
// the subtitles off the display list and frees its messages and pictures.
extern "C" void ReleaseOrbulonBroadcast(OrbulonStage *stage) {
  REMOVE_SPRITE(&stage->demoLive);
  REMOVE_SPRITE(&stage->demoCloud);
  REMOVE_SPRITE(&stage->reporter);
  REMOVE_SPRITE(&stage->subtitleBand);
  REMOVE_SPRITE(&stage->liftoff);
  for (int i = 0; i < 2; i++)
    REMOVE_SPRITE(&stage->demoRocket[i]);
  REMOVE_SPRITE(&stage->oinker);
  REMOVE_SPRITE(&stage->demoSmoke);
  for (int i = 0; i < 2; i++)
    REMOVE_SPRITE(&stage->demoOrbulon[i]);
  REMOVE_SPRITE(&stage->demoPuff);
  REMOVE_SPRITE(&stage->subtitle);
  FreeMessageBank(&gMessageBank, ORBULON_MESSAGES);
  for (int i = 0; i < ORBULON_DEMO_IMAGES; i++)
    ReleaseImageBuffer(&stage->demoImages[i]);
  ReleaseTilemapCells(&stage->logoScreen);
  for (int i = 0; i < ORBULON_DEMO_SCREENS; i++)
    ReleaseTilemapCells(&stage->demoScreens[i]);
}
