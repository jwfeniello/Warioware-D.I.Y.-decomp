/* The routines of the Nintendo Wi-Fi Connection worker that its own sources
 * share (main 0x02020b8c-0x02026560, with wwdiy/transfer_worker.h), and the
 * ov030 routines (NitroDWC) they call. Declared by address, so that a source
 * calls them under the name its NAMES block gives; the DWC names are
 * probable: they come from arguments, results and the code's behavior.
 *
 * The game never holds the worker itself but a holder: 4 bytes with a
 * pointer to it (GetOrCreateTransferWorker, gTransferWorkerHolder). The
 * accessors at 0x020263a8-0x020269xx take the holder and pass the worker on.
 *
 * C and C++ compatible. */
#ifndef WWDIY_TRANSFER_CALLS_H
#define WWDIY_TRANSFER_CALLS_H
#include "wwdiy/transfer_worker.h"

/* One field of a storage record, 16 bytes: the start of CenterField
 * (wwdiy/center.h), which has all the kinds of value. */
typedef struct TransferField {
    const char *name;
    int type;                      /* 0x04 enum CenterFieldType */
    int value;                     /* 0x08 */
    int valueHigh;                 /* 0x0C for the wider types */
} TransferField;
TRANSFER_WORKER_CHECK(sizeof(TransferField) == 16);
#define TRANSFER_FIELD_INT 2       /* CENTER_FIELD_INT */

/* TransferWorker.storageCall, the storage request that is running. */
enum TransferStorageCall {
    TRANSFER_STORAGE_IDLE = 0,
    TRANSFER_STORAGE_SINGLE = 1,   /* one request */
    TRANSFER_STORAGE_UPLOAD = 2,   /* an upload; its file id is then stored in a record */
    TRANSFER_STORAGE_QUERY = 3     /* a record query; the file it names is then downloaded */
};

/* TransferWorker.ndCall for "no download library call". */
#define TRANSFER_ND_CALL_NONE 4

/* GetUserDataFlags's bits: the state of the user data. */
#define TRANSFER_USER_VALID 1          /* its checksum is right */
#define TRANSFER_USER_OWN_SYSTEM 2     /* it belongs to this DS system (or to none yet) */
#define TRANSFER_USER_HAS_PROFILE 4    /* it has been online before */
#define TRANSFER_USER_UNCHANGED 0x8000 /* nothing to save */

/* GetFriendRecordFlags's bits: the state of a friend record. */
#define TRANSFER_FRIEND_USED 1         /* a friend is registered in it */
#define TRANSFER_FRIEND_MUTUAL 2       /* the friend registered this player too */
/* What the record holds: one bit for an exchange token, two for a friend
 * key, three for a profile id (probably, by DWC_GetFriendDataType). */
#define TRANSFER_FRIEND_IS_TOKEN 0x1000
#define TRANSFER_FRIEND_IS_KEY 0x2000
#define TRANSFER_FRIEND_IS_PROFILE 0x4000

#ifdef __cplusplus
extern "C" {
#endif

extern TransferWorker **target_021a2b38;   /* gTransferWorkerHolder */

/* A failed check; `line` is the line of the original source. It hangs. */
void target_02020b8c(int line);
void *target_02002840(unsigned size);      /* OperatorNew */
void target_02002878(void *memory);        /* OperatorDelete */
void target_020956d8(const void *source, void *destination, unsigned size); /* MI_CpuCopy8 */

/* -- operations (A, B, C) -- */
void target_02020c78(TransferOperation *operation); /* InitTransferOperation */

/* -- the worker's life -- */
void target_02020b98(TransferConfig *config);       /* InitTransferConfig */
void target_02020c24(TransferConfig *config, const unsigned short *name); /* SetTransferConfigName */
TransferWorker *target_02020e00(TransferWorker *worker); /* ConstructTransferWorker */
void target_02022f34(TransferWorker *worker);       /* ResetTransferConnectionState */
void target_0202178c(TransferWorker *worker);       /* ReleaseWorkerResources */
void target_02020fe4(TransferWorker *worker);       /* RequestWorkerUpdate */
void target_020211f4(TransferWorker *worker, const TransferConfig *config, int language,
                     int region, int atSettings);   /* RunWfcSetupUtility */
TransferWorker **target_020262ec(TransferWorker **holder); /* CreateTransferWorker */
void *target_020261ac(TransferWorker *worker, unsigned size); /* AllocWorkerBuffer */
void target_0202621c(TransferWorker *worker, void *buffer);   /* FreeWorkerBuffer */

/* -- the dialogue -- */
void target_02023c3c(TransferWorker *worker);       /* ClearTransferEvents */
void target_02023d6c(TransferWorker *worker, int kind, int value); /* PushTransferEvent */
int target_02023c64(TransferWorker *worker);        /* GetHeadEventGroup */
int target_02021ae8(TransferWorker *worker, int answer); /* AnswerTransferEvent */

/* -- levels and errors -- */
int target_02022f04(TransferWorker *worker);        /* IsTransferIdleState */
int target_02022e04(TransferWorker *worker);        /* IsAtTargetLevel */
void target_02023130(TransferWorker *worker, int level); /* QueueStateTransition */
void target_02022e68(TransferWorker *worker);       /* QueueInternetLevel */
void target_02022ec4(TransferWorker *worker);       /* QueueOfflineLevel */
void target_020230f0(TransferWorker *worker, TransferCallback step); /* SetLevelStep */
void target_020234d8(TransferWorker *worker, int failed, int level); /* MarkLevelCommit */
void target_02023464(TransferWorker *worker);       /* CommitQueuedStateTransitions */
void target_020239dc(TransferWorker *worker, int error, int line); /* SetLocalTransferError */

/* -- user data and friends -- */
int target_02024770(TransferWorker *worker);        /* GetUserDataFlags: TRANSFER_USER_ bits */
void target_02024800(TransferWorker *worker);       /* StartLocalConnectionStage */
void target_020248b0(TransferWorker *worker);       /* MarkUserDataDirty */
void target_02024900(TransferWorker *worker);       /* RefreshOwnFriendData */
int target_020249b4(const TransferFriend *record);  /* GetFriendRecordFlags: TRANSFER_FRIEND_ bits */
int target_02024a88(TransferWorker *worker, TransferFriend *record, const unsigned *key); /* MakeFriendFromKey */
int target_02024bf8(TransferWorker *worker, const TransferFriend *record, int *outIndex,
                    int index, int probe);          /* AddFriend */
int target_02024d68(TransferWorker *worker, unsigned keyLow, unsigned keyHigh, int index); /* SetFriendFromKey */
int target_02024db4(TransferWorker *worker, const TransferFriend *record, int index); /* SetFriendAt */
void target_02024eac(TransferWorker *worker, unsigned index); /* DeleteFriendAt: deletes a friend */
void target_02024fd8(TransferWorker *worker);       /* PublishFriendList: publishes the list */

/* -- operation B, the download library -- */
int target_02025094(TransferWorker *worker);        /* StopNdAndStorage */
int target_0202511c(TransferWorker *worker);        /* StopNd */
int target_02025148(TransferWorker *worker);        /* CanStartNdRequest */
void target_02025620(TransferWorker *worker);       /* BeginNdCall */
void target_02025678(TransferWorker *worker);       /* FailNdCall */

/* -- operation C, the storage -- */
int target_0202584c(TransferWorker *worker);        /* StopStorage */
int target_02025d0c(TransferWorker *worker);        /* CanStartStorageRequest */
int target_02025d84(TransferWorker *worker, int error); /* FinishStorageStart */
void target_02025fe8(int count, TransferField **rows, TransferWorker *worker); /* OnMyRecordIds */
void target_02026090(int count, TransferField **rows, TransferWorker *worker); /* OnDownloadFileId */
void target_020260d4(const void *data, int size, TransferWorker *worker); /* OnFileDownloaded */

/* -- NitroDWC in ov030; every name is probable -- */
int target_02215a14(int *errorCode);                /* DWC_GetLastError */
void target_022171ec(void);                         /* DWC_ShutdownFriendsMatch */
int target_02216b88(int attribute1, int attribute2, int attribute3); /* DWC_NdSetAttr */
int target_02216bbc(int *count);                    /* DWC_NdGetFileListNumAsync */
int target_02216c60(void);                          /* DWC_NdCancelAsync */
void target_02218fcc(TransferFriend *record);       /* DWC_DeleteBuddyFriendData */
int target_02245434(const TransferFriend *record);  /* DWC_IsValidFriendData */
int target_02244e10(const TransferFriend *record);  /* DWC_IsBuddyFriendData */
unsigned target_02244edc(const TransferFriend *record); /* DWC_GetFriendDataType, 0-3 */
int target_02245464(const TransferUserData *userData); /* DWC_CheckUserData */
int target_022454a8(const TransferUserData *userData); /* DWC_CheckHasProfile */
int target_022454d8(const TransferUserData *userData); /* DWC_CheckValidConsole */
int target_02245598(const TransferUserData *userData); /* DWC_CheckDirtyFlag */
void target_022455bc(TransferUserData *userData);   /* DWC_ClearDirtyFlag */
unsigned long long target_0224560c(const TransferFriend *record); /* DWC_GetFriendKey */
int target_02245634(const TransferUserData *userData, const TransferFriend *record); /* DWC_GetGsProfileId */

/* The storage requests; all return 0 when the request was started. */
int target_0224aa44(const char *table, const TransferField *fields, int count, int *recordId);
int target_0224aaf0(const char *table, int recordId);
int target_0224ab8c(const char *table, int recordId, const TransferField *fields, int count);
int target_0224ac38(int fileId, int size, int tries, void (*done)(const void *, int, TransferWorker *),
                    TransferWorker *worker);
int target_0224ad2c(const char *fileName, const void *data, int size, int *fileId);
int target_0224ae98(const char *table, const char **fieldNames, int count,
                    void *callback, void *argument);
int target_0224af44(const char *table, const int *recordIds, int recordCount,
                    const char **fieldNames, int fieldCount, void *callback, void *argument);
int target_0224b010(const char *table, const char **fieldNames, int count, const void *search,
                    void *callback, void *argument);

#ifdef __cplusplus
}
#endif
#endif
