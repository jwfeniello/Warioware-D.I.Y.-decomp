/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetDiagonalSlideOutMotion main_0200f558_usa_linear
#define SetSlideOutMotion target_0200f3f0
/* NAMES END */
#include "wwdiy/display.h"

/* Declared with int arguments: the retail code narrows only toX. */
extern void SetSlideOutMotion(DisplayObject *object, int fromX, int fromY, int toX, int toY);

/* Sets up the object's slide motion (SetSlideOutMotion) from its
 * place to (-distance, distance), down and to the left for a positive
 * distance. */
void SetDiagonalSlideOutMotion(DisplayObject *object, int distance) {
    SetSlideOutMotion(object, 0, 0, (short)-distance, distance);
}
