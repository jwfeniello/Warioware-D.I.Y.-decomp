#include "wwdiy/display.h"

void SwapVectorSizes(unsigned int *a, unsigned int *b);
void SwapVectorData(DisplayObject ***a, DisplayObject ***b);

/* std::vector<CDisplayObject *>::swap: the two child vectors change places. */
void SwapPointerVectors(DisplayChildVector *a, DisplayChildVector *b)
{
    SwapVectorSizes(&a->capacity, &b->capacity);
    SwapVectorData(&a->data, &b->data);
    SwapVectorSizes(&a->size, &b->size);
}
