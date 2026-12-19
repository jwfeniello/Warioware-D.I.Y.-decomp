/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdMissLabel main_02048c1c_usa_call
#define ChooseScriptButton0 main_0204d160_usa_body
#define LoadScriptHandTiles main_0204d1b0_usa_call
#define DestructEventObject main_0204d470_usa_call
#define StartNextLesson main_0204ec60_usa_call
#define DeleteEventObject main_0204f664_usa_call
#define ArraySetElement main_0204f73c_usa_call
#define ArrayNew main_0204f760_usa_call
#define ArrayLength main_0204f800_usa
#define ArrayInsertSorted main_0204f8d0_usa_call
#define ArrayRemoveAt main_0204f924_usa_call
#define ArrayDeleteAt main_0204f97c_usa_call
#define ArrayClear main_0204fb0c_usa_call
#define TableNew main_0204fbf4_usa_call
#define TableRemove main_0204fdb0_usa_call
#define TableLookup main_0204fe2c_usa_call
#define MD5Digest main_0204ff9c_usa_call
#define gTutorialScript target_021cc990
#define ArrayNth target_0204f808
#define gScriptVariables target_021cc9dc
#define ArrayFreeElement target_0204f6e8
#define gsimalloc target_020511fc
#define ArraySearch target_0204f9c8
#define gScriptOperands target_021cc99c
#define OperatorDelete_02002878 target_02002878
#define UploadSpriteTilesToVram target_020087c8
#define GetSpriteTileNumber target_0200aa84
#define StartTutorial target_02034cdc
#define ResumeTutorialScript target_02046d6c
#define ReadScriptU8 target_0204c6d4
#define RestartEventScript target_0204eca4
#define MemCopyBytes target_020a8c44
#define MemMove target_020a8c64
#define ArrayInsertAt target_0204f84c
#define mybsearch target_0204fb90
#define TableNew2 target_0204fc1c
#define MD5Init target_0208766c
#define MD5Update target_02087678
#define MD5Final target_02087684
#define MD5Print target_0204ff40
/* NAMES END */
#include "wwdiy/canvas.h"
#include "wwdiy/event_script.h"

/* ---- Tutorial scripts ---- */

extern EventScriptState gTutorialScript;
extern EventScriptOperand gScriptOperands[EVENT_SCRIPT_OPERANDS];
extern EventScriptOperand gScriptVariables[EVENT_SCRIPT_VARIABLES];
void OperatorDelete_02002878(void *block);
void UploadSpriteTilesToVram(int target, const void *source, int offset, int size, void *owned);
int GetSpriteTileNumber(void *image);
void StartTutorial(EventScriptState *script, int kind, int series, int level);
int ResumeTutorialScript(EventProc *proc);
unsigned char ReadScriptU8(EventProc *proc, unsigned char *value, const EventScriptOperand *operand);
void RestartEventScript(EventScene *scene, MenuSprite *control);

/* SCRIPT_OP_MISS_LABEL: sets the label the script jumps to when the player
 * touches something other than the controls it waits for (ScriptCmdWaitControl). */
int ScriptCmdMissLabel(EventProc *proc)
{
  unsigned char label = 0;

  ReadScriptU8(proc, &label, gScriptOperands);
  proc->unknownD6 = label;
  return 1;
}

/* The player chose the first button of a script's question (ScriptCmdChoice):
 * puts 0 into variable 0, which the command then looks at. */
int ChooseScriptButton0(void)
{
  gScriptVariables[0].kind = EVENT_OPERAND_INT;
  gScriptVariables[0].data.word = 0;
  return 0;
}

#define HAND_TILE_BYTES 0x400          /* one hand: 32 x 64 or 64 x 32 pixels, 4 bits each */
#define OBJ_TILE_SHIFT 7               /* 128 bytes a tile number */

/* Changes whose hand points at things on the touch screen and the top screen:
 * copies picture `hand` of Hand.NCGR (0 Penny, 1 Wario, 2 the player's, as
 * enum ScriptHandCommand orders them) over the hand sprite's tiles. */
void LoadScriptHandTiles(EventProc *proc, int hand)
{
  int tile = GetSpriteTileNumber(proc->control120->image);

  UploadSpriteTilesToVram(GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ,
                          proc->image.pixels + hand * HAND_TILE_BYTES, tile << OBJ_TILE_SHIFT,
                          HAND_TILE_BYTES, 0);
}

/* ---- The tutorial stage (CEvent) ---- */

/* Destructor of a stage object: nothing to do. */
void DestructEventObject(void)
{
}

/* EVENT_CB_START_NEXT_LESSON: the fade after a finished lesson is over; starts
 * the next lesson of the series on the same stage. */
void StartNextLesson(EventScene *scene, MenuSprite *control)
{
  StartTutorial(&gTutorialScript, gTutorialScript.kind, gTutorialScript.series,
                gTutorialScript.level + 1);
  ResumeTutorialScript(&scene->script);
  RestartEventScript(scene, control);
}

/* Deleting destructor of a stage object. */
EventObject *DeleteEventObject(EventObject *object)
{
  OperatorDelete_02002878(object);
  return object;
}

/* ---- GameSpy's containers --------------------------------------------------
 * From here on the code is the common part of the GameSpy libraries that the
 * Wi-Fi code uses: a growing array of equal elements, a hash table made of
 * such arrays, and MD5. The member names are descriptive, not the library's. */

typedef struct DynamicArray {
  int count;                       /* 0x00 elements in use */
  int capacity;                    /* 0x04 */
  int elementSize;                 /* 0x08 */
  int growBy;                      /* 0x0C */
  void (*freeElement)(void *);     /* 0x10 called by ArrayFreeElement */
  unsigned char *elements;         /* 0x14 */
} DynamicArray;
typedef int (*CompareFunction)(const void *a, const void *b);
typedef int (*HashFunction)(const void *element, int buckets);

void *gsimalloc(int size);
void *MemCopyBytes(void *dest, const void *source, int size);
void *MemMove(void *dest, const void *source, int size);
void *ArrayNth(DynamicArray *array, int index);
void ArrayFreeElement(DynamicArray *array, int index);
void ArrayInsertAt(DynamicArray *array, const void *element, int index);
int ArraySearch(DynamicArray *array, const void *element, CompareFunction compare, int from, int sorted);
void *mybsearch(const void *key, void *base, int count, int size, CompareFunction compare, int *found);
/* Functions of this file under the link names the calls use. */
int target_0204f800(DynamicArray *array);              /* ArrayLength */
void target_0204f924(DynamicArray *array, int index);  /* ArrayRemoveAt */
void target_0204f97c(DynamicArray *array, int index);  /* ArrayDeleteAt */

/* Copies a value over element `index`. */
void ArraySetElement(DynamicArray *array, const void *element, int index)
{
  MemCopyBytes(ArrayNth(array, index), element, array->elementSize);
}

#define ARRAY_DEFAULT_GROWTH 8

/* Makes an empty array with room for `capacity` elements, which is also how
 * many it grows by (8 when it is 0). `freeElement` may be null. */
DynamicArray *ArrayNew(int elementSize, int capacity, void (*freeElement)(void *))
{
  DynamicArray *array = gsimalloc(sizeof(DynamicArray));

  if (capacity == 0)
    capacity = ARRAY_DEFAULT_GROWTH;
  array->count = 0;
  array->capacity = capacity;
  array->elementSize = elementSize;
  array->growBy = capacity;
  array->freeElement = freeElement;
  if (array->capacity != 0)
    array->elements = gsimalloc(array->capacity * array->elementSize);
  else
    array->elements = 0;
  return array;
}

/* The number of elements. */
int ArrayLength(DynamicArray *array)
{
  return array->count;
}

/* Inserts an element into a sorted array at its place by `compare`. */
void ArrayInsertSorted(DynamicArray *array, const void *element, CompareFunction compare)
{
  int found;
  unsigned char *place = mybsearch(element, array->elements, array->count, array->elementSize,
                                   compare, &found);

  ArrayInsertAt(array, element, (place - array->elements) / array->elementSize);
}

/* Takes an element out without freeing what it holds; the later ones move
 * down. */
void ArrayRemoveAt(DynamicArray *array, int index)
{
  int last = array->count - 1;

  if (index < last) {
    void *hole = ArrayNth(array, index);
    void *next = ArrayNth(array, index + 1);

    MemMove(hole, next, array->elementSize * (last - index));
  }
  --array->count;
}

/* Frees an element and takes it out. */
void ArrayDeleteAt(DynamicArray *array, int index)
{
  ArrayFreeElement(array, index);
  target_0204f924(array, index);
}

/* Deletes every element, the last first. */
void ArrayClear(DynamicArray *array)
{
  int i;

  for (i = target_0204f800(array) - 1; i >= 0; --i)
    target_0204f97c(array, i);
}

/* A hash table: each bucket is an array of the elements with its hash. */
typedef struct HashTable {
  DynamicArray **buckets;          /* 0x00 */
  int bucketCount;                 /* 0x04 */
  void (*freeElement)(void *);     /* 0x08 */
  HashFunction hash;               /* 0x0C gives the bucket of an element */
  CompareFunction compare;         /* 0x10 0 for equal elements */
} HashTable;
#define TABLE_BUCKET_ROOM 4            /* elements a bucket has room for at first */
#define NOT_FOUND (-1)
HashTable *TableNew2(int elementSize, int bucketCount, int bucketRoom, HashFunction hash,
                     CompareFunction compare, void (*freeElement)(void *));

/* Makes an empty table. */
HashTable *TableNew(int elementSize, int bucketCount, HashFunction hash, CompareFunction compare,
                    void (*freeElement)(void *))
{
  return TableNew2(elementSize, bucketCount, TABLE_BUCKET_ROOM, hash, compare, freeElement);
}

/* Deletes the element equal to `element`. Returns whether there was one. */
int TableRemove(HashTable *table, const void *element)
{
  int bucket;
  int index;

  if (table == 0)
    return 0;
  bucket = table->hash(element, table->bucketCount);
  index = ArraySearch(table->buckets[bucket], element, table->compare, 0, 0);
  if (index == NOT_FOUND)
    return 0;
  target_0204f97c(table->buckets[bucket], index);
  return 1;
}

/* The table's element equal to `element`, null for none. */
void *TableLookup(HashTable *table, const void *element)
{
  int bucket;
  int index;

  if (table == 0)
    return 0;
  bucket = table->hash(element, table->bucketCount);
  index = ArraySearch(table->buckets[bucket], element, table->compare, 0, 0);
  if (index == NOT_FOUND)
    return 0;
  return ArrayNth(table->buckets[bucket], index);
}

#define MD5_CONTEXT_SIZE 88
#define MD5_DIGEST_SIZE 16
void MD5Init(unsigned char *context);
void MD5Update(unsigned char *context, const void *data, int size);
void MD5Final(unsigned char *digest, unsigned char *context);
void MD5Print(const unsigned char *digest, char *text);

/* Writes the MD5 digest of `size` bytes to `text` as 32 hexadecimal digits. */
void MD5Digest(const void *data, int size, char *text)
{
  unsigned char digest[MD5_DIGEST_SIZE];
  unsigned char context[MD5_CONTEXT_SIZE];

  MD5Init(context);
  MD5Update(context, data, size);
  MD5Final(digest, context);
  MD5Print(digest, text);
}
