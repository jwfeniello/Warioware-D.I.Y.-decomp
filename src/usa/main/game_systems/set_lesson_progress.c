#include "wwdiy/save.h"

/* Sets byte `i` of kind `kind` in SaveRecord.lessonStepsDone. */
void SetLessonProgress(SaveRecord *save, int kind, int i, unsigned char value) {
    save->lessonStepsDone[kind][i] = value;
}
