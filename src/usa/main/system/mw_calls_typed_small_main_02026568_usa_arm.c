/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Transfer_GetEventNotice main_02026568_usa
#define Transfer_GetPendingFriend main_020265a4_usa
#define Transfer_GetOwnFriendCode main_020265c0_usa
#define Transfer_AddFriendCode main_02026674_usa_call
#define Transfer_AddFriendRecord main_0202669c_usa_call
#define Transfer_IsDownloadRunning main_020266f4_usa_body
#define Transfer_HasDownloadFailed main_02026714_usa_body
#define Transfer_ClearDownloadFailed main_02026724_usa_body
#define RequestDownloadAttributes main_02026748_usa_body
#define Transfer_RequestFileCount main_02026764_usa_call
#define Transfer_GetFileCount main_02026780_usa_body
#define Transfer_RequestFileList main_02026790_usa_body
#define Transfer_RequestFile main_020267b0_usa_body
#define Transfer_HasStorageFailed main_020267f0_usa_body
#define Transfer_ClearStorageFailed main_02026800_usa_body
#define ConstructLid main_020268fc_usa_call
#define OnBeforeLidSleep main_02026df8_usa
#define OnAfterLidSleep main_02026e04_usa
#define ConstructCompositeInPlace main_02027398_usa_body
#define DoNothing_02027bb4 main_02027bb4_usa_call
#define DrawGameApp main_02027d14_usa_body
#define ClearGameAppFrameReady main_02027d28_usa
#define AddFriendByCodeNow target_020220cc
#define AddFriendNow target_02022154
#define InitLidState target_0202695c
/* NAMES END */
#include "wwdiy/scene_manager.h"
#include "wwdiy/transfer_worker.h"

int AddFriendByCodeNow(TransferWorker *worker, unsigned long long friendCode, int *outIndex,
                          int index, unsigned char probe);
int AddFriendNow(TransferWorker *worker, const TransferFriend *record, int *outIndex,
                                int index, unsigned char probe);
/* RequestDownloadAttributes, below. */
void target_02026748(TransferWorker *worker, int attribute1, int attribute2, int attribute3);
void InitLidState(LidState *lid);

/* ---- The Wi-Fi Connection worker, as the Center uses it -----------------
 * The Center has a holder of the worker (GetTransferContext) and passes it to
 * these. The "status" fields are the copy the worker publishes at each
 * update, the "req" fields the requests it picks up at the next one. */

/* The notice of the first waiting event (enum TransferNotice): the question or
 * message of the connection dialogue to show. */
int Transfer_GetEventNotice(TransferWorker **holder)
{
  return (*holder)->eventValue[0];
}

/* The friend being registered (TransferWorker.pendingFriend). */
TransferFriend *Transfer_GetPendingFriend(TransferWorker **holder)
{
  return (*holder)->pendingFriend;
}

/* The player's own friend code, 0 until there is one. */
unsigned long long Transfer_GetOwnFriendCode(TransferWorker **holder)
{
  return (*holder)->ownFriendKey;
}

/* Registers the friend code the player typed. `index` is the place in the
 * friend list; `outIndex`, if given, gets the one used; with `probe` set it
 * only checks and writes nothing. Returns enum TransferFriendResult. */
int Transfer_AddFriendCode(TransferWorker **holder, unsigned long long friendCode, int *outIndex,
                             int index, unsigned char probe)
{
  return AddFriendByCodeNow(*holder, friendCode, outIndex, index, probe);
}

/* The same for the friend record of a system met over local wireless. */
int Transfer_AddFriendRecord(TransferWorker **holder, const TransferFriend *record, int *outIndex,
                         int index, unsigned char probe)
{
  return AddFriendNow(*holder, record, outIndex, index, probe);
}

/* -- the download library (the NinSoft Store's games and the design
 *    challenges) -- */

/* Whether it is running. */
int Transfer_IsDownloadRunning(TransferWorker **holder)
{
  return (*holder)->statusOperationBRunning;
}

/* Whether a request failed; it stays set until the game clears it with
 * Transfer_ClearDownloadFailed. */
int Transfer_HasDownloadFailed(TransferWorker **holder)
{
  return (*holder)->statusNdFailed;
}

/* Clears that note. */
void Transfer_ClearDownloadFailed(TransferWorker **holder)
{
  (*holder)->reqClearNdFailed = 1;
}

/* Choose the files the next requests are about, by the three attributes the
 * server keeps of each file. */
void RequestDownloadAttributes(TransferWorker *worker, int attribute1, int attribute2, int attribute3)
{
  worker->reqNdSetAttributes = 1;
  worker->reqOperationB1Args[0] = attribute1;
  worker->reqOperationB1Args[1] = attribute2;
  worker->reqOperationB1Args[2] = attribute3;
}

/* Ask how many files have the three attributes. */
void Transfer_RequestFileCount(TransferWorker **holder, int attribute1, int attribute2, int attribute3)
{
  TransferWorker *worker = *holder;

  worker->reqNdCount = 1;
  target_02026748(worker, attribute1, attribute2, attribute3);
}

/* The answer: the number of files. */
int Transfer_GetFileCount(TransferWorker **holder)
{
  return (*holder)->statusNdCount;
}

/* Ask for the list entries of `count` files, from the `first`, into `files`. */
void Transfer_RequestFileList(TransferWorker **holder, int files, int first, int count)
{
  TransferWorker *worker = *holder;

  worker->reqNdList = 1;
  worker->reqOperationB3Args[0] = files;
  worker->reqOperationB3Args[1] = first;
  worker->reqOperationB3Args[2] = count;
}

/* Download the file of a list entry into `buffer`. */
void Transfer_RequestFile(TransferWorker **holder, int file, int buffer, int size)
{
  TransferWorker *worker = *holder;

  worker->reqNdFile = 1;
  worker->reqOperationB4Args[0] = file;
  worker->reqOperationB4Args[1] = buffer;
  worker->reqOperationB4Args[2] = size;
}

/* -- the online storage (the Warehouse) -- */

/* Whether a storage request failed, until the game clears it with the
 * next. */
int Transfer_HasStorageFailed(TransferWorker **holder)
{
  return (*holder)->statusStorageFailed;
}

/* Clears that note. */
void Transfer_ClearStorageFailed(TransferWorker **holder)
{
  (*holder)->reqClearStorageFailed = 1;
}

/* ---- The lid ---- */

/* The static constructor of gLid. */
LidHolder *ConstructLid(LidHolder *holder)
{
  InitLidState(&holder->lid);
  return holder;
}

/* The sleep callbacks of gLid: LidState.screensOff is set before the system
 * sleeps and cleared after it wakes up. */
void OnBeforeLidSleep(unsigned char *screensOff)
{
  *screensOff = 1;
}

/* After waking up. */
void OnAfterLidSleep(unsigned char *screensOff)
{
  *screensOff = 0;
}

/* ---- The application ---- */

/* IComposite, the base class of the application object and the scenes: a task
 * with a list of children. */
typedef struct Composite {
  int *vtable;
  PointerVector children;          /* 0x04 */
} Composite;
/* The vtables it has while a derived class is being built. */
typedef struct BaseVtables {
  int *own;
  int *task;                       /* for the virtual base */
} BaseVtables;

/* Its constructor when it runs as part of a derived class's: no children. The
 * derived class builds the Task itself. */
Composite *ConstructCompositeInPlace(Composite *object, BaseVtables *vtables)
{
  object->vtable = vtables->own;
  TASK_OF(object)->vtable = vtables->task;
  object->children.data = 0;
  object->children.size = 0;
  object->children.capacity = 0;
  return object;
}

/* Empty; the Center calls it when it starts a transfer mode and when it opens
 * a received item, for a purpose that is not left in the game. */
void DoNothing_02027bb4(void)
{
}

typedef void (*AppMethod)(GameApp *);
#define APP_DRAW_CHILDREN 10       /* virtual slot: DispatchCollectionItems */

/* The application's drawing (slot 11): draws its children, that is, the scene
 * manager with the scene on it. */
void DrawGameApp(GameApp *app)
{
  (*(AppMethod **)app)[APP_DRAW_CHILDREN](app);
}

/* Called by the VBlank interrupt: the frame the main loop finished has been
 * taken. */
void ClearGameAppFrameReady(GameApp *app)
{
  app->frameReady = 0;
}
