#include "wwdiy/menu_ui.h"
typedef unsigned short u16;

short GetDisplayObjectX(MenuMask *mask);
short GetDisplayObjectY(MenuMask *mask);
void DrawMaskRoundedRect(MenuMask *mask, int x, int y, u16 halfWidth, u16 halfHeight, u16 radius);
void DrawMaskCircle(MenuMask *mask, int x, int y, int radius);
void DrawMaskDiamond(MenuMask *mask, int x, int y, int halfWidth, u16 halfHeight);
void DrawMaskRect(MenuMask *mask, int x, int y, int halfWidth, u16 halfHeight);

/* Draws the mask's shape at its full size around its position into the rows
 * of this frame. */
void DrawMaskShape(MenuMask *mask) {
    int x;
    int y;

    switch (mask->shape) {
    case MASK_SHAPE_ROUNDED_RECT:
        x = GetDisplayObjectX(mask);
        y = GetDisplayObjectY(mask);
        DrawMaskRoundedRect(mask, x, y, mask->halfWidth, mask->halfHeight, mask->radius);
        break;
    case MASK_SHAPE_CIRCLE:
        x = GetDisplayObjectX(mask);
        y = GetDisplayObjectY(mask);
        DrawMaskCircle(mask, x, y, mask->radius);
        break;
    case MASK_SHAPE_DIAMOND:
        x = GetDisplayObjectX(mask);
        y = GetDisplayObjectY(mask);
        DrawMaskDiamond(mask, x, y, mask->halfWidth, mask->halfHeight);
        break;
    case MASK_SHAPE_RECT:
        x = GetDisplayObjectX(mask);
        y = GetDisplayObjectY(mask);
        DrawMaskRect(mask, x, y, mask->halfWidth, mask->halfHeight);
        break;
    default:
        return;
    }
}
