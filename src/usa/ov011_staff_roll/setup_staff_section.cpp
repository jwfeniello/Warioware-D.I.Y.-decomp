#include "wwdiy/staff_roll.h"
#include "generated/text_direction.h"
extern "C" {
extern u8 gFont[], gMessageBank[], gRandom[];
/* The three formations for 1 to 6 names. */
extern StaffFormation *gOneNameFormations[], *gTwoNameFormations[], *gThreeNameFormations[],
    *gFourNameFormations[], *gFiveNameFormations[], *gSixNameFormations[];
int GetSpriteTileNumber(void *);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *characters, int width, int height, int colorBits);
const char *GetMessageString(u8 *, int);
void NNSi_G2dTextCanvasDrawText(TextCanvas *, int x, int y, int color, int flags, const char *, Direction);
int RandomRangeInclusive_01ff80b4(u8 *, int, int);
void PositionStaffTargetSprites(StaffRoll *, int, int x, int y);
void SetControlVisibility(void *, int);
int GetStaffCreatureAnimation(StaffRoll *, int kind);
void SetSpriteAnimationIndex(void *, int);
}
#pragma always_inline on

#define NAME_WIDTH 18            /* the name sprite in characters */
#define NAME_HEIGHT 2
#define NAME_COLOR 2
#define NAME_CENTRED 0x212       /* see TEXT_CENTRED in draw_sprite_text_0203753c.cpp */
#define LONG_STAY_FRAMES 155

struct AttributeBits { unsigned short tile : 10, priority : 2, palette : 4; };
static inline void SetPalette(MenuSprite *sprite, int palette) {
    ((AttributeBits *)&sprite->attributes)->palette = palette;
}
static inline int TileOf(MenuSprite *sprite) { return GetSpriteTileNumber(sprite->image); }
/* NNS_G2dTextCanvasInit */
static inline void InitTextCanvas(TextCanvas *text, CharCanvas *characters, void *font, int horizontal,
                                  int vertical) {
    text->characters = characters;
    text->font = font;
    text->horizontalSpacing = horizontal;
    text->verticalSpacing = vertical;
}
/* DrawOrientedText (main/display/draw_oriented_text.cpp) */
static inline void DrawOriented(TextCanvas *canvas, int x, int y, int color, int flags, const char *text) {
    Direction dir;
    void *font = canvas->font;
    MemClear(&dir, sizeof(dir));
    switch (static_cast<const CanvasFont *>(font)->info->glyph->flags) {
    case 0:
    case 7:
        dir.x = 1;
        break;
    case 1:
    case 2:
        dir.y = 1;
        break;
    case 3:
    case 4:
        dir.x = -1;
        break;
    case 5:
    case 6:
        dir.y = -1;
        break;
    }
    NNSi_G2dTextCanvasDrawText(canvas, x, y, color, flags, text, dir);
}

/* Starts section `which` of the credits: draws the name of each of its up to
 * six people into a sprite, picks one of three formations for that many at
 * random and gives each name its creature, its path and the touches it
 * takes. Half of the time, at random, every name stays 155 frames instead of
 * the formation's own times. */
extern "C" void SetupStaffSection(StaffRoll *scene, int which) {
    scene->targetCount = 0;
    for (int i = 0; i < STAFF_TARGETS; i++) {
        if (gStaffSections[which].names[i] == STAFF_NO_NAME)
            continue;
        scene->targetCount++;
        int tile = TileOf(&scene->targetSprites[STAFF_NAME(i)]);
        CharCanvas characters;
        unsigned base = SCENE_MAIN_OBJ_VRAM;
        base += tile * SCENE_OBJ_TILE_BYTES;
        NNS_G2dCharCanvasInitForOBJ1D(&characters, (u8 *)base, NAME_WIDTH, NAME_HEIGHT, 4);
        characters.methods->clear(&characters, 0);
        TextCanvas text;
        InitTextCanvas(&text, &characters, gFont, 0, 1);
        DrawOriented(&text, 64, 8, NAME_COLOR, NAME_CENTRED,
                     GetMessageString(gMessageBank, gStaffSections[which].names[i] + STAFF_MSG_NAMES));
    }

    StaffFormation *formation = 0;
    int choice = RandomRangeInclusive_01ff80b4(gRandom, 0, 2);
    switch (scene->targetCount) {
    case 0:
        break;
    case 1:
        formation = gOneNameFormations[choice];
        break;
    case 2:
        formation = gTwoNameFormations[choice];
        break;
    case 3:
        formation = gThreeNameFormations[choice];
        break;
    case 4:
        formation = gFourNameFormations[choice];
        break;
    case 5:
        formation = gFiveNameFormations[choice];
        break;
    case 6:
        formation = gSixNameFormations[choice];
        break;
    }
    bool longStay = false;
    if (RandomRangeInclusive_01ff80b4(gRandom, 0, 1))
        longStay = true;
    if (formation) {
        for (int i = 0; i < scene->targetCount; i++) {
            StaffTarget *target = &scene->targets[i];
            if (formation[i].delay)
                target->state = STAFF_TARGET_WAIT;
            else
                target->state = STAFF_TARGET_ENTER;
            target->timer = 0;
            target->startX = formation[i].restX + formation[i].startDX;
            target->restX = formation[i].restX;
            target->endX = formation[i].restX + formation[i].endDX;
            target->startY = formation[i].restY + formation[i].startDY;
            target->restY = formation[i].restY;
            target->endY = formation[i].restY + formation[i].endDY;
            target->x = target->startX;
            target->y = target->startY;
            target->frames = 0;
            target->angle = RandomRangeInclusive_01ff80b4(gRandom, 0, 0xFFFF);
            target->fadeFrames = 0;
            target->enterFrames = formation[i].enterFrames;
            target->leaveFrames = formation[i].leaveFrames;
            if (longStay) {
                target->stayFrames = LONG_STAY_FRAMES;
                target->delay = 0;
            } else {
                target->stayFrames = formation[i].stayFrames;
                target->delay = formation[i].delay;
            }
            if (scene->targetCount == 1 && gStaffSections[which].kinds[i] != STAFF_KIND_GUARDED) {
                target->kind = STAFF_KIND_BIG;
                target->hitsLeft = STAFF_LONE_HITS;
            } else {
                target->kind = gStaffSections[which].kinds[i];
                target->hitsLeft = gStaffSections[which].hits[i];
            }
        }
    }

    for (int i = 0; i < STAFF_TARGETS; i++) {
        StaffTarget *target = &scene->targets[i];
        if (i < scene->targetCount) {
            PositionStaffTargetSprites(scene, i, target->x, target->y);
            MenuSprite *sprite = &scene->targetSprites[STAFF_CREATURE(i)];
            SetControlVisibility(sprite, 1);
            SetSpriteAnimationIndex(sprite->image, GetStaffCreatureAnimation(scene, target->kind));
            sprite = &scene->targetSprites[STAFF_PLATE(i)];
            SetControlVisibility(sprite, 1);
            SetSpriteAnimationIndex(sprite->image, STAFF_ANIM_PLATE);
            sprite = &scene->targetSprites[STAFF_NAME(i)];
            SetControlVisibility(sprite, 1);
            SetPalette(sprite, STAFF_NAME_PALETTE);
        } else {
            SetControlVisibility(&scene->targetSprites[STAFF_CREATURE(i)], 0);
            SetControlVisibility(&scene->targetSprites[STAFF_PLATE(i)], 0);
            SetControlVisibility(&scene->targetSprites[STAFF_NAME(i)], 0);
        }
    }
}
