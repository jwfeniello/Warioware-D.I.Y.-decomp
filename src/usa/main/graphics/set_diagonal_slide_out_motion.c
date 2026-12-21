#include "wwdiy/display.h"

/* Declared with int arguments: the retail code narrows only toX. */
extern void SetSlideOutMotion(DisplayObject *object, int fromX, int fromY, int toX, int toY);

/* Sets up the object's slide motion (SetSlideOutMotion) from its
 * place to (-distance, distance), down and to the left for a positive
 * distance. */
void SetDiagonalSlideOutMotion(DisplayObject *object, int distance) {
    SetSlideOutMotion(object, 0, 0, (short)-distance, distance);
}
