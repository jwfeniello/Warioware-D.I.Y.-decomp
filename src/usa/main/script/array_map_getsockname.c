/* GameSpy's socket wrappers and dynamic array (darray); the member names are
 * descriptive, not the library's. */
typedef struct DynamicArray {
  int count;                       /* 0x00 elements in use */
  int capacity;                    /* 0x04 */
  int elementSize;                 /* 0x08 */
  int growBy;                      /* 0x0C */
  void (*freeElement)(void *);     /* 0x10 called by ArrayFreeElement */
  unsigned char *elements;         /* 0x14 */
} DynamicArray;

void *ArrayNth(DynamicArray *array, int index);
int RecordErrorCode(int result, int failure);
/* The DS socket library's getsockname: fills `address`. */
int SOC_GetSockName(int socket, unsigned char *address);

/* getsockname in its usual form: the DS library keeps the length of an address
 * in its first byte, so it is copied there and back. Returns -1 on failure and
 * keeps the error. */
void nonport_getsockname(int socket, unsigned char *address, int *length)
{
  int result;

  *address = *length;
  result = SOC_GetSockName(socket, address);
  *length = *address;
  RecordErrorCode(result, -1);
}

/* Calls `function` with each element and `argument`, the last element first, so
 * that the function may delete its element. */
void ArrayMapBackwards(DynamicArray *array, void (*function)(void *element, void *argument),
                       void *argument)
{
  int i;

  for (i = array->count - 1; i >= 0; --i)
    function(ArrayNth(array, i), argument);
}

/* Frees what element `index` holds, with the array's function for that; the
 * element stays in the array. */
void ArrayFreeElement(DynamicArray *array, int index)
{
  if (array->freeElement != 0)
    array->freeElement(ArrayNth(array, index));
}
