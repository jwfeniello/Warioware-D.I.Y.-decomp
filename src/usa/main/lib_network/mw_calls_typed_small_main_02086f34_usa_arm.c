/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WcmGetOldestApList main_02086f34_usa_call
#define WcmSearchApList main_02086f64_usa_call
#define WCMi_CpsifSendNullPacket main_02087150_usa_call
#define WCM_CompareBssID main_020874e8_usa_body
#define WCM_GetLinkLevel main_02087514_usa_call
#define NNS_FndInitList main_02087690_usa
#define list_SetFirstObject main_020876a8_usa_body
#define NNS_FndAppendListObject main_020876d4_usa_call
#define NNS_FndPrependListObject main_02087728_usa_call
#define RemoveMBlock main_020879b8_usa_body
#define InsertMBlock main_020879e0_usa_body
#define InitFreeMBlock main_02087a10_usa_body
#define InitFrameHeap main_02087f5c_usa_call
#define WCMi_GetSystemWork target_0208578c
#define gWcmCpsifMutex target_021cf51c
#define WcmCpsifTryLockMutexInIRQ target_02087460
#define WCMi_CpsifUnlockMutexInIRQ target_020874b0
#define WcmGetLinkLevel target_020875d8
#define NNSi_FndInitHeapHead target_020878f8
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define WM_SetDCFData target_0209fb54
#define WcmCpsifKACallback target_0208744c
/* NAMES END */
/* WCM: searching the access points, keep-alive packets; NNS_Fnd: linked lists
 * and the blocks of heaps. */
#include "wwdiy/net_stack.h"

/* The build resolves calls by address, so a call to a function of this very
 * file goes through these names. */
#define CallWCM_CompareBssID target_020874e8
#define Calllist_SetFirstObject target_020876a8

extern WcmWork *WCMi_GetSystemWork();
extern int WcmCpsifTryLockMutexInIRQ();
extern int WCMi_CpsifUnlockMutexInIRQ();
extern int CallWCM_CompareBssID();
extern int WcmGetLinkLevel();
extern FndList *Calllist_SetFirstObject();
extern int NNSi_FndInitHeapHead();
extern int OS_DisableInterrupts();
extern int OS_RestoreInterrupts();
extern int WM_SetDCFData();
extern void WcmCpsifKACallback();
extern u8 gWcmCpsifMutex[];

#define WM_ERROR_OPERATING 2

/* The access point that has been in the list longest, NULL if the list is
 * empty or has no memory. */
WcmAccessPoint *WcmGetOldestApList()
{
  WcmWork *work;
  WcmAccessPointList *list;

  work = WCMi_GetSystemWork();
  list = work->apList;
  if ( list != 0 && work->apListSize > sizeof(WcmAccessPointList) )
    return list->head;
  else
    return 0;
}

/* The access point with the given MAC address, or NULL. */
WcmAccessPoint *WcmSearchApList(u8 *bssid)
{
  WcmWork *work;
  WcmAccessPoint *accessPoint;
  WcmAccessPointList *list;

  work = WCMi_GetSystemWork();
  accessPoint = 0;
  list = work->apList;
  if ( bssid == 0 )
    return 0;
  if ( list != 0 && work->apListSize > sizeof(WcmAccessPointList) )
  {
    for ( accessPoint = list->head; accessPoint != 0; accessPoint = accessPoint->next )
    {
      if ( CallWCM_CompareBssID(accessPoint->bssid, bssid) != 0 )
        break;
    }
  }
  return accessPoint;
}

/* Sends an empty packet to the access point while connected, unless another
 * packet is on its way. */
void WCMi_CpsifSendNullPacket()
{
  WcmWork *work;

  work = WCMi_GetSystemWork();
  if ( work != 0 )
  {
    if ( work->phase == WCM_PHASE_CONNECTED )
    {
      if ( work->resetting != 1 )
      {
        if ( WcmCpsifTryLockMutexInIRQ(gWcmCpsifMutex) != 0 )
        {
          if ( WM_SetDCFData(WcmCpsifKACallback, work->apMacAddress, work->sendBuffer, 0) != WM_ERROR_OPERATING )
            WCMi_CpsifUnlockMutexInIRQ(gWcmCpsifMutex);
        }
      }
    }
  }
}

/* 1 if two MAC addresses are the same. */
int WCM_CompareBssID(u8 *left, u8 *right)
{
  int i;

  for ( i = 0; i < 6; ++i )
  {
    if ( left[i] != right[i] )
      return 0;
  }
  return 1;
}

/* Signal strength while connected, 0 to 3. */
int WCM_GetLinkLevel(int unused)
{
  int irq;
  WcmWork *work;
  int level;

  irq = OS_DisableInterrupts(unused);
  work = WCMi_GetSystemWork();
  level = 0;
  if ( work != 0 && work->phase == WCM_PHASE_CONNECTED )
    level = WcmGetLinkLevel();
  OS_RestoreInterrupts(irq);
  return level;
}

/* Empties a list; `linkOffset` is where its objects keep their FndLink. */
void NNS_FndInitList(FndList *list, u32 linkOffset)
{
    list->head = 0;
    list->tail = 0;
    list->count = 0;
    list->linkOffset = linkOffset;
}

/* Adds the first object to an empty list. */
FndList *list_SetFirstObject(FndList *list, void *object)
{
  FndLink *link;

  link = FND_LINK(list, object);
  link->next = 0;
  link->previous = 0;
  list->head = object;
  list->tail = object;
  ++list->count;
  return list;
}

/* Adds an object at the end of a list, or at the front. */
FndList *NNS_FndAppendListObject(FndList *list, void *object)
{
  u32 offset;

  if ( list->head == 0 )
    return Calllist_SetFirstObject(list, object);
  offset = list->linkOffset;
  ((FndLink *)((u32)object + offset))->previous = list->tail;
  ((FndLink *)((u32)object + offset))->next = 0;
  FND_LINK(list, list->tail)->next = object;
  list->tail = object;
  ++list->count;
  return list;
}

FndList *NNS_FndPrependListObject(FndList *list, void *object)
{
  u32 offset;

  if ( list->head == 0 )
    return Calllist_SetFirstObject(list, object);
  offset = list->linkOffset;
  ((FndLink *)((u32)object + offset))->previous = 0;
  ((FndLink *)((u32)object + offset))->next = list->head;
  FND_LINK(list, list->head)->previous = object;
  list->head = object;
  ++list->count;
  return list;
}

/* Expanded heap: takes a block out of a list; returns the one before it. */
ExpHeapBlock *RemoveMBlock(ExpHeapBlockList *list, ExpHeapBlock *block)
{
  ExpHeapBlock *previous;
  ExpHeapBlock *next;

  previous = block->previous;
  next = block->next;
  if ( previous != 0 )
    previous->next = next;
  else
    list->head = next;
  if ( next != 0 )
    next->previous = previous;
  else
    list->tail = previous;
  return previous;
}

/* Puts a block into a list after `previous`, or first if that is NULL. */
ExpHeapBlock *InsertMBlock(ExpHeapBlockList *list, ExpHeapBlock *block, ExpHeapBlock *previous)
{
  ExpHeapBlock *next;

  block->previous = previous;
  if ( previous != 0 )
  {
    next = previous->next;
    previous->next = block;
  }
  else
  {
    next = list->head;
    list->head = block;
  }
  block->next = next;
  if ( next != 0 )
    next->previous = block;
  else
    list->tail = block;
  return block;
}

/* Makes a region of memory into one block: its header, then the rest. */
ExpHeapBlock *InitFreeMBlock(ExpHeapRegion *region, short signature)
{
  ExpHeapBlock *block;

  block = region->start;
  block->signature = signature;
  block->attribute = 0;
  block->size = region->end - (u32)(block + 1);
  block->previous = 0;
  block->next = 0;
  return block;
}

/* Frame heap: sets up the header; everything after it is free. */
FrameHeap *InitFrameHeap(FrameHeap *heap, u32 end, unsigned char options)
{
  NNSi_FndInitHeapHead(heap, FRAME_HEAP_SIGNATURE, heap + 1, end, options);
  heap->freeStart = heap->heapStart;
  heap->freeEnd = heap->heapEnd;
  heap->savedStates = 0;
  return heap;
}
