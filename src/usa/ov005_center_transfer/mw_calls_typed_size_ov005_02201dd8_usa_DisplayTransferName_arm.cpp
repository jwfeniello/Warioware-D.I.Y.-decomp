/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCatalogOwner ov005_02201dd8_usa_DisplayTransferName
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawCatalogOwner target_021fc840
/* NAMES END */
#include "wwdiy/center_exchange.h"
/* gSaveManager.record.playerName */
#define gPlayerName target_021a2d5f
extern "C" {
extern unsigned char gPlayerName[];
void SetControlVisibility(MenuSprite *, int), SetSpriteAnimationIndex(unsigned char *, short),
    DrawCatalogOwner(CenterScene *, const char *);
}
#define ANIM_TAB_OWN 121
#define ANIM_TAB_PARTNER 122

/* The tab over the shelf: whose products it shows, the player's or the
 * partner's. Nintendo WFC has no tab. */
extern "C" void ShowCatalogOwner(CenterScene *scene, int own) {
  const char *name = 0;
  if (scene->connection != CENTER_CONNECTION_WFC) {
    SetControlVisibility(&scene->titleSprites[0], 1);
    SetSpriteAnimationIndex(scene->titleSprites[0].image, own ? ANIM_TAB_OWN : ANIM_TAB_PARTNER);
    name =
        own ? (const char *)gPlayerName : (const char *)scene->partnerName;
  }
  DrawCatalogOwner(scene, name);
}
