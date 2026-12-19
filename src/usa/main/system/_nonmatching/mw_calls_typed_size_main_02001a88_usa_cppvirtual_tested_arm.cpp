/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteAllChildren main_02001a88_usa_cppvirtual
#define MemClear target_020b68d0
#define SwapWords_02001c0c target_02001c0c
#define SwapWords_02001c20 target_02001c20
#define IteratorNotEqual_020017cc target_020017cc
#define GetVectorReverseBegin target_020017e4
#define MakeReverseIterator target_02001840
#define AllocPointerVectorStorage target_02001e14
#define MemMove target_020a8c64
#define DereferenceReverseIterator target_0200180c
#define PostIncrementReverseIterator target_02001820
#define DestroyVectorStorage_02001dd4 target_02001dd4
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int uint;

/* A child of the update list. */
struct Child {
    virtual void destruct();
    virtual int destructAndDelete(...);
};
extern "C" {
int *SwapWords_02001c0c(...);
int *SwapWords_02001c20(...);
int IteratorNotEqual_020017cc(...);
int GetVectorReverseBegin(...);
int MakeReverseIterator(...);              /* the reverse end */
int AllocPointerVectorStorage(...);
int MemMove(...);
int MemClear(...);
uint DereferenceReverseIterator(...);
uint PostIncrementReverseIterator(...);
void *DestroyVectorStorage_02001dd4(...);
}

/* An object with an update list (IComposite): the list is at 0x04. */
#define CHILDREN(object) (*(PointerVector *)((object) + 4))

/* Draft, not matching yet. Deletes every child of the update list, the last
 * one first, and empties the list; then swaps the list with a copy of itself,
 * which gives the unused capacity back (std::vector's shrink to fit). The
 * one-byte MemClear calls are left by inlined library helper objects. */
extern "C" void DeleteAllChildren(int object, int, int, int unused)
{
    uint bytesSigned;
    uint count;
    int *child;
    int bytes;
    char *data;
    char tag1;
    char tag2;
    char tag3[2];
    char end[8];
    char previous[8];
    char cursor[8];
    int copyData;
    int copySize[3];                   /* size and capacity; [2] only keeps the stack layout */

    copySize[2] = unused;
    GetVectorReverseBegin((int)cursor, object + 4);
    while (true) {
        MakeReverseIterator((int)end, (int *)(object + 4));
        bytes = IteratorNotEqual_020017cc(cursor, end);
        if (bytes == 0)
            break;
        child = (int *)DereferenceReverseIterator((uint)cursor);
        if ((int *)*child != (int *)0x0) {
            ((Child *)(*child))->destructAndDelete();
        }
        PostIncrementReverseIterator((uint)previous, (uint)cursor);
    }
    bytes = *(int *)(object + 8);
    MemClear(tag3, 1);
    *(int *)(object + 8) = *(int *)(object + 8) - bytes;
    copyData = 0;
    copySize[0] = 0;
    copySize[1] = 0;
    data = *(char **)(object + 4);
    bytes = *(int *)(object + 8) * 4;
    bytesSigned = bytes >> 1;
    count = (int)(bytes + (bytesSigned >> 0x1e)) >> 2;
    if (count != 0) {
        MemClear(&tag2, 1);
        AllocPointerVectorStorage(&copyData, count);
        MemClear(&tag1, 1);
        MemMove((char *)(copyData + copySize[0] * 4), data,
                ((int)(bytes + (bytesSigned >> 0x1e)) >> 2) << 2);
        copySize[0] = copySize[0] + ((int)(bytes + (bytesSigned >> 0x1e)) >> 2);
    }
    SwapWords_02001c0c(copySize + 1, (int *)(object + 0xc));
    SwapWords_02001c20(&copyData, (int *)(object + 4));
    SwapWords_02001c0c(copySize, (int *)(object + 8));
    DestroyVectorStorage_02001dd4(&copyData);
    return;
}
