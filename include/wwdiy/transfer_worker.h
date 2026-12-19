/* The Nintendo Wi-Fi Connection worker (main 0x02020b98-0x020265xx) and the
 * callback records of the local wireless (WM) handlers at
 * 0x02020120-0x020209fc. Field notes: docs/engine.md (from the core notes,
 * "Transfer worker").
 *
 * TransferWorker is a 0x31FC-byte singleton: CreateTransferWorker
 * (0x020262ec) allocates and constructs it (ConstructTransferWorker,
 * 0x02020e00) and GetOrCreateTransferWorker (0x02026318) keeps it behind a
 * 4-byte holder in the bss at 0x021a2b38. It wraps NitroDWC, which lives in
 * ov030: the 0x700-byte DWC_Init work buffer, DWC_InitInetEx with the
 * control at +0xA8, the friends-match login, 12-byte friend records
 * (DWCFriendData) and the 64-byte user data (DWCUserData), and the
 * DWC_GetLastErrorEx error code and type. The ov030 routines are unnamed;
 * the DWC names in comments come from argument sizes, return values and
 * the error code ranges, so they are probable, not confirmed.
 *
 * Unless manualUpdates is set, the work runs on its own thread (thread at
 * +0x1050, 0x2000-byte stack below +0x3110). The game side talks to it
 * through two blocks at the end: request flags with their arguments
 * (+0x3113-0x31A2), which ExchangeTransferRequests (0x020225b4) carries
 * out, and a status snapshot (+0x31A4-0x31F8) that the same routine copies
 * from the worker's own fields and that the Transfer_Get* accessors at
 * 0x02026428-0x02026534 read.
 *
 * Besides the levels (offline, internet, logged in) the worker runs two
 * services once logged in: operation B, the Nintendo download library
 * (DWC_Nd*: init with the config's game code and password, file list,
 * file; UpdateNdOperation 0x02025334), and operation C, the GameSpy Sake
 * online storage through NitroDWC's database functions
 * (UpdateStorageOperation 0x02025da4). ov030
 * holds their error texts ("sakeCreateRecord failed.", "get my records"),
 * and the Center passes the table names "box_us_eu" (the Warehouse's
 * Storage Crates) and "contest_us" (design challenge entries). The
 * NinSoft Store's games come from the download library. The login itself is
 * the 1->2 level step LoginStep (0x020240dc).
 *
 * The dialogue of a connection (the prompts the Center shows) runs through
 * the event queue: see enum TransferEvent and enum TransferNotice.
 *
 * Fields that got a name after finished sources used a placeholder name
 * keep both through TRANSFER_WORKER_ALIAS (an anonymous union).
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. TRANSFER_WORKER_FIELD checks each named field's
 * offset when a source includes this header. C and C++ compatible, plain C
 * types only. */
#ifndef WWDIY_TRANSFER_WORKER_H
#define WWDIY_TRANSFER_WORKER_H

#define TRANSFER_WORKER_CAT2(a, b) a##b
#define TRANSFER_WORKER_CAT(a, b) TRANSFER_WORKER_CAT2(a, b)
#define TRANSFER_WORKER_FIELD(type, field, offset) \
    typedef char TRANSFER_WORKER_CAT(transfer_worker_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define TRANSFER_WORKER_CHECK(condition) \
    typedef char TRANSFER_WORKER_CAT(transfer_worker_check_, __LINE__)[(condition) ? 1 : -1]

/* A field known by a newer name: the anonymous union keeps the older
 * placeholder name that finished sources still use. */
#define TRANSFER_WORKER_ALIAS(type, oldName, newName)     union { type oldName; type newName; }

/* ---- Constants ---------------------------------------------------------- */

/* Connection levels (TransferWorker.level and levelQueue). The worker
 * moves one level at a time; each move installs a step routine
 * (TransferWorker.levelStep) from the table at 0x020b7a3c:
 *   0->1 0x02023db0 (installs ConnectInternetStep, which runs
 *        DWC_InitInetEx / DWC_ConnectInetAsync),
 *   1->0 0x02023f70 (installs DisconnectInternetStep),
 *   1->2 0x02024048 (installs LoginStep, the login),
 *   2->1 0x02024468 (calls ov030 0x022171ec, probably
 *        DWC_ShutdownFriendsMatch, and clears friendsMatchRunning).
 * Level 2 is the one in which ProcessFriendsMatch runs every update. */
enum TransferLevel {
    TRANSFER_LEVEL_OFFLINE = 0,
    TRANSFER_LEVEL_INTERNET = 1,       /* probably: connected to an access point */
    TRANSFER_LEVEL_LOGGED_IN = 2,      /* probably: logged in to the friends-match server */
    TRANSFER_LEVEL_NONE = 3            /* end marker of levelQueue */
};
#define TRANSFER_LEVEL_QUEUE_SIZE 16

/* TransferConfig.mode: the level the worker aims for. IsAtTargetLevel
 * waits for level 1 in mode 0 and level 2 in mode 1; AdvanceNetworkStateMachine
 * queues level 2 in mode 1. */
enum TransferMode {
    TRANSFER_MODE_INTERNET = 0,
    TRANSFER_MODE_LOGIN = 1
};

/* TransferWorker.errorState. CheckForTransferError (0x02023ab0) sets it
 * from the DWC error type (DWC_ETYPE_*, TransferWorker.errorType), or from
 * TransferWorker.localError when there is no DWC error. Fatal states (3, 5)
 * are never cleared by ClearTransferError. */
enum TransferErrorState {
    TRANSFER_ERROR_NONE = 0,
    TRANSFER_ERROR_SHOW = 1,           /* DWC_ETYPE_SHOW_ERROR, SHUTDOWN_GHTTP, SHUTDOWN_ND */
    TRANSFER_ERROR_DISCONNECT = 2,     /* DWC_ETYPE_SHUTDOWN_FM, DISCONNECT */
    TRANSFER_ERROR_FATAL = 3,          /* DWC_ETYPE_FATAL */
    TRANSFER_ERROR_LOCAL_DISCONNECT = 4, /* localError 4 */
    TRANSFER_ERROR_LOCAL_FATAL = 5     /* localError 5, e.g. a full level queue */
};

/* DWC error types (NitroDWC dwc_error.h, DWCErrorType), TransferWorker.errorType. */
enum TransferDwcErrorType {
    TRANSFER_DWC_ETYPE_NO_ERROR = 0,
    TRANSFER_DWC_ETYPE_LIGHT = 1,
    TRANSFER_DWC_ETYPE_SHOW_ERROR = 2,
    TRANSFER_DWC_ETYPE_SHUTDOWN_FM = 3,
    TRANSFER_DWC_ETYPE_SHUTDOWN_GHTTP = 4,
    TRANSFER_DWC_ETYPE_SHUTDOWN_ND = 5,
    TRANSFER_DWC_ETYPE_DISCONNECT = 6,
    TRANSFER_DWC_ETYPE_FATAL = 7
};

/* Kinds in TransferWorker.eventKind; 0 is an empty slot. AnswerTransferEvent
 * pushes them with PushTransferEvent (0x02023d6c), the Center shows and
 * answers them (UpdateConnectionDialogue, ov005 0x02200870). */
#define TRANSFER_EVENT_SLOTS 4
enum TransferEvent {
    TRANSFER_EVENT_NONE = 0,
    TRANSFER_EVENT_NOTICE = 1,         /* show a notice; eventValue is enum TransferNotice */
    TRANSFER_EVENT_SAVE = 2,           /* the user data changed: write it to the save */
    /* Message 0x7006e, "Your friend code has also changed. ..." */
    TRANSFER_EVENT_CODE_CHANGED = 3
};
/* eventValue of TRANSFER_EVENT_NOTICE: the Center shows message
 * TRANSFER_NOTICE_MESSAGE + value (MesgCenterW), quoted here. */
#define TRANSFER_NOTICE_MESSAGE 0x70051
enum TransferNotice {
    TRANSFER_NOTICE_ERASED = 1,        /* "Your ... User Information may have been erased." */
    TRANSFER_NOTICE_ASK_CONNECT = 2,   /* "Connect to Nintendo Wi-Fi Connection?" */
    TRANSFER_NOTICE_ASK_FIRST = 3,     /* "... Save this system's ... User Information to this Game Card and connect ...?" */
    TRANSFER_NOTICE_SAVED = 4,         /* "... User Information for this system has been saved to the Game Card." */
    TRANSFER_NOTICE_OTHER_SYSTEM = 5,  /* "The DS system and DS Game Card Wi-Fi User Information is different." */
    TRANSFER_NOTICE_ASK_UPDATE = 6,    /* "Update ... User Information saved on the Game Card?" */
    TRANSFER_NOTICE_ASK_UPDATE_CONNECT = 7, /* "Connect ... to update ... User Information?" */
    TRANSFER_NOTICE_CONNECTING = 8,    /* "Connecting to Nintendo Wi-Fi Connection..." */
    TRANSFER_NOTICE_9 = 9,             /* an empty message */
    TRANSFER_NOTICE_ASK_DISCONNECT = 10, /* "Is it OK to disconnect ...?" */
    TRANSFER_NOTICE_DISCONNECTING = 11, /* "Disconnecting from Nintendo Wi-Fi Connection..." */
    TRANSFER_NOTICE_DISCONNECTED = 12  /* "You have been disconnected from Nintendo WFC." */
};
/* How a notice is shown (GetHeadEventGroup; the table at 0x020b7a0c gives
 * the group of each notice). TRANSFER_EVENT_SAVE is in the last group and
 * TRANSFER_EVENT_CODE_CHANGED in the first. */
enum TransferEventGroup {
    TRANSFER_GROUP_OK = 0,             /* one button; answer TRANSFER_ANSWER_OK */
    TRANSFER_GROUP_YES_NO = 1,         /* TRANSFER_ANSWER_YES or _NO */
    TRANSFER_GROUP_PROGRESS = 2        /* no button; TRANSFER_ANSWER_DONE after a second */
};
/* AnswerTransferEvent's answer. */
enum TransferAnswer {
    TRANSFER_ANSWER_OK = 0,
    TRANSFER_ANSWER_YES = 1,
    TRANSFER_ANSWER_NO = 2,
    TRANSFER_ANSWER_DONE = 3
};
/* TransferWorker.linkState: where the dialogue is (AnswerTransferEvent). */
enum TransferLinkState {
    TRANSFER_LINK_IDLE = 0,
    TRANSFER_LINK_ASK_FIRST = 1,       /* first connection: save the user data? */
    TRANSFER_LINK_ASK_CONNECT = 2,
    TRANSFER_LINK_OTHER_SYSTEM = 3,    /* the card belongs to another system: update? */
    TRANSFER_LINK_ASK_UPDATE = 4,      /* connect to update? (yes clears the user data) */
    TRANSFER_LINK_CONNECTING = 5,      /* until statusSessionReady */
    TRANSFER_LINK_CONNECTED = 6,
    TRANSFER_LINK_ASK_DISCONNECT = 7,
    TRANSFER_LINK_DISCONNECTING = 8,   /* until statusIdle */
    TRANSFER_LINK_DISCONNECTED = 9,
    TRANSFER_LINK_SAVING = 10          /* the last TRANSFER_EVENT_SAVE */
};

/* TransferWorker.reqCommand: the Sake requests of operation C (the DWC
 * database functions at ov030 0x0224aa44-0x0224b010). A field is a
 * 12-byte {name, type, value} record (types: 0 byte, 1 short, 2 int). Names
 * from the arguments and the "get my records" etc. texts. */
enum TransferCommand {
    TRANSFER_COMMAND_NONE = 0,
    TRANSFER_COMMAND_CREATE_RECORD = 1, /* table, fields, count, record id out */
    TRANSFER_COMMAND_UPDATE_RECORD = 2, /* table, record id, fields, count */
    TRANSFER_COMMAND_DELETE_RECORD = 3, /* table, record id */
    TRANSFER_COMMAND_4 = 4,            /* only checks that a request could start */
    TRANSFER_COMMAND_MY_RECORDS = 5,   /* table, field names, count, callback, its argument */
    TRANSFER_COMMAND_MY_RECORD_IDS = 6, /* table, ids out, capacity, count out (CopyResultValues) */
    /* table, record id, field name, file name, data, size: upload a file,
     * then store its id in the record's field */
    TRANSFER_COMMAND_UPLOAD_TO_RECORD = 7,
    TRANSFER_COMMAND_UPLOAD = 8,       /* file name, data, size, file id out */
    /* table, record id, field name, buffer, size: read the file id in the
     * record's field, then download the file */
    TRANSFER_COMMAND_DOWNLOAD_OF_RECORD = 9,
    TRANSFER_COMMAND_DOWNLOAD = 10,    /* file id, buffer, size */
    TRANSFER_COMMAND_GET_RECORDS = 11, /* table, record ids, count, field names, count, callback, its argument */
    TRANSFER_COMMAND_SEARCH_RECORDS = 12 /* table, field names, count, search, callback, its argument */
};

/* The value TransferWorker.linkLevel takes: DWC_GetLinkLevel (WMLinkLevel,
 * 0 none to 3 strong), read only while inetConnected is set. */
#define TRANSFER_LINK_LEVEL_MAX 3

/* Sizes of the DWC buffers the worker allocates. */
#define TRANSFER_DWC_INIT_WORK_SIZE 0x700        /* DWC_INIT_WORK_SIZE */
#define TRANSFER_DWC_UTILITY_WORK_SIZE 0x40000   /* DWC_UTILITY_WORK_SIZE */
#define TRANSFER_THREAD_STACK_SIZE 0x2000
#define TRANSFER_NAME_CHARS 26                   /* TransferName, 25 characters and a terminator */

/* ---- Records ------------------------------------------------------------ */

/* A 12-byte friend record, probably DWCFriendData: the worker keeps an
 * array of TransferConfig.friendCapacity of them, IsFriendRecordValid
 * passes one to ov030 0x02244e78 (probably DWC_IsValidFriendData). */
typedef struct TransferFriend {
    unsigned int word[3];
} TransferFriend;
TRANSFER_WORKER_CHECK(sizeof(TransferFriend) == 12);

/* The 64-byte record at TransferWorker.userData, probably DWCUserData. */
typedef struct TransferUserData {
    unsigned int word[16];
} TransferUserData;
TRANSFER_WORKER_CHECK(sizeof(TransferUserData) == 0x40);

/* A member-function pointer as the worker stores it (8 bytes): word[0] the
 * function, word[1] the `this` adjustment. gNoCallback (0x020bfc00) is the
 * empty one. The C++ sources call through it as a TransferWorker member
 * function pointer. */
typedef struct TransferCallback {
    unsigned int word[2];
} TransferCallback;

typedef struct TransferName {
    unsigned short chars[TRANSFER_NAME_CHARS];
} TransferName;

/* The worker's settings, 0x70 bytes: InitTransferConfig (0x02020b98)
 * fills the defaults, CopyTransferConfig (0x02022510) copies one into
 * TransferWorker.config. */
typedef struct TransferConfig {
    /* 0x00, 0x04 the worker's memory functions: AllocWorkerBufferAligned
     * (0x020261ac) wants 32-byte aligned blocks from the first and
     * CallWorkerFreeCallback (0x0202621c) frees with the second. The
     * Center passes AllocateSceneMemory and FreeSceneMemory. */
    TRANSFER_WORKER_ALIAS(int, unknown0, allocate);
    TRANSFER_WORKER_ALIAS(int, unknown4, release);
    int threadPriority;                /* 0x08 default 16; OS_CreateThread's priority */
    int mode;                          /* 0x0C enum TransferMode, default 1 */
    int friendCapacity;                /* 0x10 friend records to allocate, must be > 0 */
    int friendDataSize;                /* 0x14 bytes of game data per friend, 0 for none */
    /* 0x18 passed with userData to ov030 0x02245458 by
     * StartLocalConnectionStage (probably DWC_CreateUserData's game code);
     * the Center sets 'UORE'. */
    TRANSFER_WORKER_ALIAS(int, unknown18, gameCode);
    /* 0x1C-0x24 DWC_InitFriendsMatch's productID, gameName and secretKey
     * (LoginStep). */
    TRANSFER_WORKER_ALIAS(int, unknown1C, productId);
    TRANSFER_WORKER_ALIAS(const void *, unknown20, gameName); /* 0x20 default 0x020c0b4c */
    TRANSFER_WORKER_ALIAS(const void *, unknown24, secretKey); /* 0x24 default 0x020c0b4c */
    TransferName name;                 /* 0x28 CopyWideStringName25 sets it; default 0x020c0b50 */
    unsigned short dmaNo;              /* 0x5C default 3; DWC_InitInetEx's dmaNo */
    unsigned short sslPriority;        /* 0x5E default 20; DWC_InitInetEx's ssl_priority */
    /* 0x60 and 0x64 DWC_NdInitAsync's gamecd and passwd (operation B,
     * Nintendo download; UpdateNdOperation). */
    union { unsigned int flags; char *ndGameCode; };
    union { unsigned int unknown64; char *ndPassword; };
    /* 0x68 the first argument of ov030 0x0224a894 with userData
     * (UpdateStorageOperation), which starts the Sake storage: the GameSpy
     * game id, 0x802 in the Center (InitCenterTransferConfig). */
    union { unsigned int unknown68; const char *rankInitData; int storageGameId; };
    unsigned char unknown6C;           /* 0x6C 0 in the Center; only copied in the code known */
    unsigned char pad6D[0x70 - 0x6D];
} TransferConfig;
TRANSFER_WORKER_FIELD(TransferConfig, threadPriority, 0x08);
TRANSFER_WORKER_FIELD(TransferConfig, mode, 0x0C);
TRANSFER_WORKER_FIELD(TransferConfig, friendCapacity, 0x10);
TRANSFER_WORKER_FIELD(TransferConfig, friendDataSize, 0x14);
TRANSFER_WORKER_FIELD(TransferConfig, name, 0x28);
TRANSFER_WORKER_FIELD(TransferConfig, dmaNo, 0x5C);
TRANSFER_WORKER_FIELD(TransferConfig, sslPriority, 0x5E);
TRANSFER_WORKER_FIELD(TransferConfig, flags, 0x60);
TRANSFER_WORKER_FIELD(TransferConfig, ndPassword, 0x64);
TRANSFER_WORKER_FIELD(TransferConfig, release, 0x04);
TRANSFER_WORKER_FIELD(TransferConfig, storageGameId, 0x68);
TRANSFER_WORKER_FIELD(TransferConfig, productId, 0x1C);
TRANSFER_WORKER_FIELD(TransferConfig, secretKey, 0x24);
TRANSFER_WORKER_FIELD(TransferConfig, unknown6C, 0x6C);
TRANSFER_WORKER_CHECK(sizeof(TransferConfig) == 0x70);

/* A 5-byte operation record; the worker has three (+0xFBC, +0xFC1,
 * +0xFEA). InitTransferOperation (0x02020c78) clears bytes 0-3 and sets idle. The
 * byte meanings are probable: the start routine (0x02020c98) asserts idle
 * and !finishing and, unless running, clears idle and sets started; the
 * end routine (0x02020d9c) asserts !running, !started and finishing. */
typedef struct TransferOperation {
    unsigned char enabled;             /* +0 the Set*Guarded routines write it */
    unsigned char started;             /* +1 */
    unsigned char running;             /* +2 requests that need it run only while set */
    unsigned char finishing;           /* +3 */
    unsigned char idle;                /* +4 */
} TransferOperation;
TRANSFER_WORKER_CHECK(sizeof(TransferOperation) == 5);

/* One of the two 8-byte slots at TransferWorker+0x1040. */
typedef struct TransferSlot {
    /* +0 the asynchronous call was started: [0] DWC_LoginAsync, [1]
     * DWC_UpdateServersAsync (LoginStep). */
    TRANSFER_WORKER_ALIAS(unsigned char, busy, started);
    /* +1 its callback came (OnLoginDone for the login,
     * OnServersUpdated for the server update); `value` holds the
     * DWCError it passed. */
    TRANSFER_WORKER_ALIAS(unsigned char, active, answered);
    unsigned char pad2[2];
    int value;                         /* +4 */
} TransferSlot;
TRANSFER_WORKER_CHECK(sizeof(TransferSlot) == 8);

/* ---- The worker --------------------------------------------------------- */

typedef struct TransferWorker {
    unsigned char initialized;         /* 0x0000 InitializeWorkerStorage sets it */
    unsigned char manualUpdates;       /* 0x0001 no thread: the game drives the updates */
    /* 0x0002 the user data or the friend list changed and must be saved:
     * StartConnectionStage (0x020248b0), a change of the friend list and
     * the first connection set it. With userDataDirtyChanged set
     * ExchangeTransferRequests publishes it as statusUserDataDirty,
     * otherwise it takes the game's statusUserDataDirty back (the Center
     * clears it once saved, CopyWifiDataToSave). */
    TRANSFER_WORKER_ALIAS(unsigned char, notice, userDataDirty);
    TRANSFER_WORKER_ALIAS(unsigned char, noticeChanged, userDataDirtyChanged); /* 0x0003 */
    int linkLevel;                     /* 0x0004 0-3, DWC_GetLinkLevel while inetConnected */
    TransferConfig config;             /* 0x0008 */
    TransferUserData *userData;        /* 0x0078 0x40 bytes, probably DWCUserData */
    TransferFriend *friends;           /* 0x007C friendCount records */
    unsigned int *friendOrder;         /* 0x0080 friendCount indices, set to 0..n-1 */
    /* 0x0084 one byte per friend: its DWC_GetFriendStatus result (DWC_STATUS_*),
     * refreshed by the server update callback (OnServersUpdated). */
    unsigned char *friendFlags;
    /* 0x0088 friendDataSize bytes per friend, or none: the status string
     * DWC_GetFriendStatus fills. */
    unsigned char *friendData;
    unsigned int friendCount;          /* 0x008C TransferConfig.friendCapacity */
    /* 0x0090 FindFriendIndex refuses a key that matches this record,
     * so it is probably the player's own friend record. */
    TransferFriend *selfFriend;
    TransferFriend *pendingFriend;     /* 0x0094 */
    TransferFriend *scratchFriend;     /* 0x0098 */
    /* 0x009C the player's own friend code (a friend key, probably
     * DWC_CreateFriendKey, ov030 0x02245694), 0 until there is one;
     * RefreshOwnFriendData. */
    union {
        struct {
            int unknown9C;
            int unknownA0;
        };
        unsigned long long ownFriendKey;
    };
    /* 0x00A4 RefreshOwnFriendData found no friend key and made selfFriend an
     * exchange token (copied to scratchFriend). */
    TRANSFER_WORKER_ALIAS(unsigned char, unknownA4, selfIsToken);
    unsigned char padA5[0xA8 - 0xA5];
    /* 0x00A8 starts with the control block passed to ov030 0x02215d24,
     * probably DWC_InitInetEx's DWCInetControl; where it ends is not known. */
    unsigned char inetControl[0x10C - 0xA8];
    /* 0x010C DWC_InitFriendsMatch's DWCFriendsMatchControl (LoginStep). */
    unsigned char friendsMatchControl[0xF1C - 0x10C];
    int level;                         /* 0x0F1C enum TransferLevel, the current level */
    /* 0x0F20 the levels still to visit, in order, ended by
     * TRANSFER_LEVEL_NONE. GetLastConnectionState returns the last one. */
    int levelQueue[TRANSFER_LEVEL_QUEUE_SIZE];
    unsigned char levelStepWaiting;    /* 0x0F60 the step routine returned 1 (wait) */
    unsigned char levelCommit;         /* 0x0F61 move to levelQueue[0] at the next commit */
    unsigned char levelCommitClears;   /* 0x0F62 the commit empties the queue instead */
    unsigned char levelBusy;           /* 0x0F63 a step waits or a move is queued (UpdateStateBusyFlag) */
    /* 0x0F64 the worker should go offline: CheckWorkerReleased sets it;
     * while set each update queues a move back to level 0. Cleared when
     * the connection step gives up or the disconnection step ends. */
    unsigned char shutdownRequested;
    /* 0x0F65 the running step must give up: ConnectInternetStep sets it
     * on an error that needs a shutdown; cleared when a move starts
     * (RunQueuedStateTransitions) and ends (EndLevelStep). */
    unsigned char stepAbort;
    unsigned char inetStarted;         /* 0x0F66 DWC_InitInetEx / DWC_ConnectInetAsync done */
    unsigned char inetConnected;       /* 0x0F67 */
    unsigned char friendsMatchRunning; /* 0x0F68 ProcessFriendsMatch runs every update */
    /* 0x0F69 DWC_LoginAsync succeeded; operations B and C wait for it. */
    TRANSFER_WORKER_ALIAS(unsigned char, unknownF69, loggedIn);
    /* 0x0F6A DWC_UpdateServersAsync succeeded; the 1->2 move then ends. */
    TRANSFER_WORKER_ALIAS(unsigned char, unknownF6A, serversUpdated);
    /* 0x0F6B DWC_NdInitAsync was started (UpdateNdOperation). */
    TRANSFER_WORKER_ALIAS(unsigned char, unknownF6B, ndStarted);
    unsigned char sessionRequested;    /* 0x0F6C RequestSessionStart sets it */
    unsigned char sessionArg;          /* 0x0F6D */
    /* 0x0F6E once logged in and the servers are updated, rebuild the own
     * friend data (StartConnectionStage, RefreshOwnFriendData); AnswerTransferEvent sets it. */
    TRANSFER_WORKER_ALIAS(unsigned char, unknownF6E, refreshOwnFriend);
    unsigned char padF6F[1];
    unsigned int updateRequests;       /* 0x0F70 RequestWorkerUpdate counts them */
    unsigned int updatesSeen;          /* 0x0F74 updateRequests at the last update */
    TransferCallback levelStep;        /* 0x0F78 run every update while set */
    int linkState;                     /* 0x0F80 enum TransferLinkState (AnswerTransferEvent) */
    int errorState;                    /* 0x0F84 enum TransferErrorState */
    int localError;                    /* 0x0F88 4 or 5, SetConnectionState */
    unsigned char errorClearable;      /* 0x0F8C !errorNeedsShutdown when the error came */
    unsigned char errorNeedsShutdown;  /* 0x0F8D DWC_ETYPE_SHUTDOWN_FM / DISCONNECT, localError 4 */
    unsigned char errorReported;       /* 0x0F8E MarkConnectionStateDone sets it */
    unsigned char errorDisconnects;    /* 0x0F8F errorState 2 or 4 */
    int dwcError;                      /* 0x0F90 DWCError from DWC_GetLastErrorEx */
    int errorCode;                     /* 0x0F94 DWC error code, negative */
    int errorType;                     /* 0x0F98 enum TransferDwcErrorType */
    int eventKind[TRANSFER_EVENT_SLOTS];  /* 0x0F9C enum TransferEvent */
    int eventValue[TRANSFER_EVENT_SLOTS]; /* 0x0FAC enum TransferNotice for TRANSFER_EVENT_NOTICE */
    TransferOperation operationA;      /* 0x0FBC StartPendingConnectionOp clears enabled on a shutdown error */
    TransferOperation operationB;      /* 0x0FC1 the download library (NinSoft Store) */
    unsigned char operationBPending;   /* 0x0FC6 SetPendingFlagFC6 sets it and clears operationB.enabled */
    /* 0x0FC7 an operation B request was refused or a download failed;
     * requests wait until the game clears it (reqClearFC7). */
    TRANSFER_WORKER_ALIAS(unsigned char, unknownFC7, ndFailed);
    unsigned char unknownFC8;          /* 0x0FC8 only cleared (ResetTransferConnectionState) */
    unsigned char padFC9[0xFCC - 0xFC9];
    /* 0x0FCC takes ndValue when an ND call of kind 1 succeeds; the game
     * reads it as statusFCC. Probably a file count. */
    TRANSFER_WORKER_ALIAS(int, unknownFCC, ndCount);
    TRANSFER_WORKER_ALIAS(int, unknownFD0, ndValue);  /* 0x0FD0 */
    /* 0x0FD4 and 0x0FD8 DWC_NdGetFileListAsync's offset and num
     * (StartNdFileListRequest). */
    TRANSFER_WORKER_ALIAS(int, unknownFD4, ndListOffset);
    TRANSFER_WORKER_ALIAS(int, unknownFD8, ndListCount);
    /* 0x0FDC an ND call of kind 2 succeeded; StartNdFileListRequest clears it. */
    TRANSFER_WORKER_ALIAS(unsigned char, unknownFDC, ndListReady);
    TRANSFER_WORKER_ALIAS(unsigned char, unknownFDD, ndBusy); /* 0x0FDD an ND call waits for its callback */
    TRANSFER_WORKER_ALIAS(unsigned char, unknownFDE, ndDone); /* 0x0FDE its callback came */
    unsigned char padFDF[1];
    /* 0x0FE0 the kind of the ND call in flight: 0 DWC_NdInitAsync, 1-3
     * the requests; ResetTransferConnectionState sets 4 (none). */
    TRANSFER_WORKER_ALIAS(int, unknownFE0, ndCall);
    /* 0x0FE4 the result the callback passed: 0 success, 6 treated apart
     * (no failure, but operation B stops). */
    TRANSFER_WORKER_ALIAS(int, unknownFE4, ndResult);
    TRANSFER_WORKER_ALIAS(unsigned char, unknownFE8, ndCleanupBusy); /* 0x0FE8 DWC_NdCleanupAsync waits */
    TRANSFER_WORKER_ALIAS(unsigned char, unknownFE9, ndCleanupDone); /* 0x0FE9 its callback came */
    TransferOperation operationC;      /* 0x0FEA the Sake storage (Warehouse, challenge entries) */
    unsigned char padFEF[1];
    /* 0x0FF0 the operation C call in flight, 0 none: 1 a single request,
     * 2 an upload whose file id is then stored in a record, 3 a record
     * query whose file is then downloaded. */
    union { int unknownFF0; int rankCall; int storageCall; };
    /* 0x0FF4 a storage request failed or timed out; the game clears it
     * (reqClearStorageFailed). */
    union { unsigned char unknownFF4; unsigned char rankFailed; unsigned char storageFailed; };
    unsigned char padFF5[0xFF8 - 0xFF5];
    /* 0x0FF8-0x1017 cleared by ResetTransferConnectionState. */
    union {
        int unknownFF8[8];
        struct {
            /* 0x0FF8 updatesSeen when the call started: a call in state 2
             * fails after 7200 updates (UpdateStorageOperation). */
            int rankStartTime;
            int unknownFFC[3];
            /* 0x1008-0x1014 the second request of a call of kind 2, the
             * record update after the upload:
             * StartNetworkRequestIfReadyC(table, recordId, {fieldName, 2, fileId}). */
            int rankNextA;
            int rankNextB;
            int rankNextId;
            int rankNextValue;
        };
        struct {
            int storageStartTime;      /* 0x0FF8 */
            /* 0x0FFC-0x1004 where TRANSFER_COMMAND_MY_RECORD_IDS puts its
             * result (CopyResultValues, 0x02025fe8). */
            int *recordIds;
            int recordIdCapacity;      /* 0x1000 */
            int *recordIdCount;        /* 0x1004 */
            /* 0x1008-0x1014 TRANSFER_COMMAND_UPLOAD_TO_RECORD. */
            const char *uploadTable;
            int uploadRecordId;        /* 0x100C */
            const char *uploadFieldName; /* 0x1010 */
            int uploadedFileId;        /* 0x1014 written by the upload */
        };
    };
    /* 0x1018 the 12-byte field {name, type, value} of that update. */
    union { int rankNextRecord[3]; int uploadField[3]; };
    unsigned char pad1024[0x1028 - 0x1024];
    /* 0x1028-0x103C TRANSFER_COMMAND_DOWNLOAD_OF_RECORD and _DOWNLOAD: the
     * record and field that hold the file id, the file id found
     * (StoreTransferResult, 0x02026090), and the buffer CopyBufferChecked
     * (0x020260d4) copies the file to, which must be exactly
     * downloadSize bytes. */
    TRANSFER_WORKER_ALIAS(int, unknown1028, downloadRecordId);
    TRANSFER_WORKER_ALIAS(int, unknown102C, downloadFieldName);
    union { int unknown1030; int rankNextArg; int downloadFileId; };
    union { unsigned char unknown1034; unsigned char rankNextAllowed; unsigned char downloadFound; };
    unsigned char pad1035[0x1038 - 0x1035];
    union { int unknown1038; int rankNextX; int downloadBuffer; };
    union { int unknown103C; int rankNextY; int downloadSize; };
    /* 0x1040 two slots; StartLoginStep (the 1->2 level step) asserts
     * both are not busy and clears active and value. */
    TransferSlot slots[2];
    unsigned char thread[0x1110 - 0x1050];   /* 0x1050 OSThread of RunBackgroundWorker */
    unsigned char stack[TRANSFER_THREAD_STACK_SIZE]; /* 0x1110 the thread's stack; its top is 0x3110 */

    /* -- shared with the game -- */
    unsigned char updatePending;       /* 0x3110 an update is queued for the thread */
    unsigned char threadIdle;          /* 0x3111 the thread waits to be woken */
    unsigned char stopThread;          /* 0x3112 ReleaseWorkerResources asks the thread to end */

    /* -- requests: set by the game, carried out and cleared by
     *    ExchangeTransferRequests; the name says which routine runs -- */
    unsigned char reqAdvance;          /* 0x3113 AdvanceNetworkStateMachine */
    unsigned char reqStartSession;     /* 0x3114 RequestSessionStart(reqStartSessionArg) */
    unsigned char reqStartSessionArg;  /* 0x3115 */
    unsigned char reqCancelError;      /* 0x3116 CancelPendingConnectionOp: forget the reported error */
    unsigned char reqAddFriend;        /* 0x3117 FindOrInsertEntry */
    TransferFriend reqAddFriendRecord; /* 0x3118 */
    int reqAddFriendArg1;              /* 0x3124 */
    int reqAddFriendArg2;              /* 0x3128 */
    unsigned char reqAddFriendArg3;    /* 0x312C */
    unsigned char reqSetFriend;        /* 0x312D SetUniqueEntry */
    unsigned char pad312E[0x3130 - 0x312E];
    TransferFriend reqSetFriendRecord; /* 0x3130 */
    int reqSetFriendArg;               /* 0x313C */
    unsigned char reqRemoveFriend;     /* 0x3140 ResetWorkerEntry(reqRemoveFriendIndex) */
    unsigned char pad3141[0x3144 - 0x3141];
    int reqRemoveFriendIndex;          /* 0x3144 */
    unsigned char reqCompactFriends;   /* 0x3148 CompactEntryList */
    unsigned char reqEnableOperationB; /* 0x3149 SetFlagFC1Guarded(reqOperationBEnabled) */
    unsigned char reqOperationBEnabled; /* 0x314A */
    TRANSFER_WORKER_ALIAS(unsigned char, reqClearFC7, reqClearNdFailed); /* 0x314B */
    /* 0x314C-0x317B: operation B requests, carried out only while
     * operationB.running, dropped otherwise. */
    TRANSFER_WORKER_ALIAS(unsigned char, reqOperationB0, reqNdCancel); /* 0x314C IsWorkerResultReady: ov030 0x02216c60, probably DWC_NdCancelAsync */
    TRANSFER_WORKER_ALIAS(unsigned char, reqOperationB1, reqNdSetAttributes); /* 0x314D CheckConnectionOrSetError(args): ov030 0x02216b88, probably DWC_NdSetAttr */
    unsigned char pad314E[0x3150 - 0x314E];
    int reqOperationB1Args[3];         /* 0x3150 */
    TRANSFER_WORKER_ALIAS(unsigned char, reqOperationB2, reqNdCount); /* 0x315C BeginWorkerUpdate: count the files */
    TRANSFER_WORKER_ALIAS(unsigned char, reqOperationB3, reqNdList); /* 0x315D StartNdFileListRequest(args) */
    unsigned char pad315E[0x3160 - 0x315E];
    int reqOperationB3Args[3];         /* 0x3160 */
    TRANSFER_WORKER_ALIAS(unsigned char, reqOperationB4, reqNdFile); /* 0x316C StartNdFileRequest(args) */
    unsigned char pad316D[0x3170 - 0x316D];
    int reqOperationB4Args[3];         /* 0x3170 */
    unsigned char reqEnableOperationC; /* 0x317C SetFlagFEAGuarded(reqOperationCEnabled) */
    unsigned char reqOperationCEnabled; /* 0x317D */
    TRANSFER_WORKER_ALIAS(unsigned char, reqClearFF4, reqClearStorageFailed); /* 0x317E */
    unsigned char pad317F[1];
    /* 0x3180 enum TransferCommand: one of the StartNetwork* routines, run
     * only while operationC.running; 0 for none. */
    int reqCommand;
    int reqCommandArgs[7];             /* 0x3184 */
    unsigned char unknown31A0;         /* 0x31A0-0x31A2 only cleared by the constructor */
    unsigned char unknown31A1;
    unsigned char unknown31A2;
    unsigned char pad31A3[1];

    /* -- status: written by ExchangeTransferRequests, read by the game -- */
    int statusLinkLevel;               /* 0x31A4 linkLevel */
    unsigned char statusLevelBusy;     /* 0x31A8 levelBusy */
    /* 0x31A9 IsAtTargetLevel: online (logged in); requests are dropped
     * while clear */
    unsigned char statusSessionReady;
    unsigned char statusIdle;          /* 0x31AA IsTransferIdleState (level 0 and nothing queued) */
    unsigned char statusHasError;      /* 0x31AB errorState != 0 */
    unsigned char statusErrorReported; /* 0x31AC errorReported && errorState */
    unsigned char pad31AD[0x31B0 - 0x31AD];
    int statusErrorState;              /* 0x31B0 errorState once reported, else 0 */
    int statusErrorCode;               /* 0x31B4 -errorCode once reported, else 0 */
    unsigned char statusErrorDisconnects; /* 0x31B8 errorDisconnects */
    unsigned char pad31B9[0x31BC - 0x31B9];
    /* 0x31BC ClassifyConnectionError, 1-14: the Center shows message
     * TRANSFER_ERROR_MESSAGE + it ("Unable to connect to ...") */
    int statusErrorClass;
    TransferUserData *statusUserData;  /* 0x31C0 copy of *userData */
    /* 0x31C4 bit 2 of ResetConnectionEntryState: the user data holds a
     * profile, so it has been online before (else the connection asks
     * TRANSFER_NOTICE_ASK_FIRST) */
    TRANSFER_WORKER_ALIAS(unsigned char, statusFlag4, statusHasProfile);
    unsigned char pad31C5[0x31C8 - 0x31C5];
    /* 0x31C8 ov030 0x02245634(userData, selfFriend), probably
     * DWC_GetGsProfileId: the player's own profile id, the "ownerid" of
     * their storage records */
    TRANSFER_WORKER_ALIAS(int, status31C8, statusProfileId);
    TransferFriend *statusFriends;     /* 0x31CC copy of friends */
    unsigned int *statusFriendOrder;   /* 0x31D0 */
    unsigned char *statusFriendFlags;  /* 0x31D4 */
    unsigned char *statusFriendData;   /* 0x31D8 */
    unsigned char statusFriendsChanged; /* 0x31DC a friend request finished */
    unsigned char pad31DD[0x31E0 - 0x31DD];
    int statusFriendResult;            /* 0x31E0 the result of the last add/set friend request */
    unsigned char statusOperationBRunning; /* 0x31E4 operationB.running */
    unsigned char statusOperationBReady;   /* 0x31E5 operationB.idle && !operationB.enabled */
    unsigned char statusOperationBBusy;    /* 0x31E6 unknownFDD || operationBPending */
    TRANSFER_WORKER_ALIAS(unsigned char, statusFC7, statusNdFailed); /* 0x31E7 ndFailed */
    TRANSFER_WORKER_ALIAS(int, statusFCC, statusNdCount); /* 0x31E8 ndCount */
    /* 0x31EC, 0x31F0 the outputs of ov030 0x02216c7c while
     * operationB.running, probably DWC_NdGetProgress: bytes received and
     * the size of the file */
    TRANSFER_WORKER_ALIAS(int, status31EC, statusNdReceived);
    TRANSFER_WORKER_ALIAS(int, status31F0, statusNdSize);
    unsigned char statusOperationCRunning; /* 0x31F4 operationC.running */
    unsigned char statusOperationCReady;   /* 0x31F5 operationC.idle && !operationC.enabled */
    TRANSFER_WORKER_ALIAS(unsigned char, statusFF0Set, statusStorageBusy); /* 0x31F6 storageCall != 0 */
    TRANSFER_WORKER_ALIAS(unsigned char, statusFF4, statusStorageFailed); /* 0x31F7 storageFailed */
    TRANSFER_WORKER_ALIAS(unsigned char, statusNotice, statusUserDataDirty); /* 0x31F8 see userDataDirty */
    unsigned char pad31F9[0x31FC - 0x31F9];
} TransferWorker;
TRANSFER_WORKER_FIELD(TransferWorker, linkLevel, 0x0004);
TRANSFER_WORKER_FIELD(TransferWorker, config, 0x0008);
TRANSFER_WORKER_FIELD(TransferWorker, userData, 0x0078);
TRANSFER_WORKER_FIELD(TransferWorker, friendCount, 0x008C);
TRANSFER_WORKER_FIELD(TransferWorker, scratchFriend, 0x0098);
TRANSFER_WORKER_FIELD(TransferWorker, ownFriendKey, 0x009C);
TRANSFER_WORKER_FIELD(TransferWorker, unknownA4, 0x00A4);
TRANSFER_WORKER_FIELD(TransferWorker, friendsMatchControl, 0x010C);
TRANSFER_WORKER_FIELD(TransferWorker, loggedIn, 0x0F69);
TRANSFER_WORKER_FIELD(TransferWorker, ndStarted, 0x0F6B);
TRANSFER_WORKER_FIELD(TransferWorker, refreshOwnFriend, 0x0F6E);
TRANSFER_WORKER_FIELD(TransferWorker, ndFailed, 0x0FC7);
TRANSFER_WORKER_FIELD(TransferWorker, ndListOffset, 0x0FD4);
TRANSFER_WORKER_FIELD(TransferWorker, ndResult, 0x0FE4);
TRANSFER_WORKER_FIELD(TransferWorker, ndCleanupDone, 0x0FE9);
TRANSFER_WORKER_FIELD(TransferWorker, rankStartTime, 0x0FF8);
TRANSFER_WORKER_FIELD(TransferWorker, rankNextA, 0x1008);
TRANSFER_WORKER_FIELD(TransferWorker, rankNextValue, 0x1014);
TRANSFER_WORKER_FIELD(TransferWorker, rankNextRecord, 0x1018);
TRANSFER_WORKER_FIELD(TransferWorker, rankNextArg, 0x1030);
TRANSFER_WORKER_FIELD(TransferWorker, rankNextY, 0x103C);
TRANSFER_WORKER_FIELD(TransferWorker, inetControl, 0x00A8);
TRANSFER_WORKER_FIELD(TransferWorker, level, 0x0F1C);
TRANSFER_WORKER_FIELD(TransferWorker, levelQueue, 0x0F20);
TRANSFER_WORKER_FIELD(TransferWorker, levelStepWaiting, 0x0F60);
TRANSFER_WORKER_FIELD(TransferWorker, sessionArg, 0x0F6D);
TRANSFER_WORKER_FIELD(TransferWorker, updateRequests, 0x0F70);
TRANSFER_WORKER_FIELD(TransferWorker, levelStep, 0x0F78);
TRANSFER_WORKER_FIELD(TransferWorker, linkState, 0x0F80);
TRANSFER_WORKER_FIELD(TransferWorker, errorState, 0x0F84);
TRANSFER_WORKER_FIELD(TransferWorker, errorClearable, 0x0F8C);
TRANSFER_WORKER_FIELD(TransferWorker, errorType, 0x0F98);
TRANSFER_WORKER_FIELD(TransferWorker, eventKind, 0x0F9C);
TRANSFER_WORKER_FIELD(TransferWorker, eventValue, 0x0FAC);
TRANSFER_WORKER_FIELD(TransferWorker, operationA, 0x0FBC);
TRANSFER_WORKER_FIELD(TransferWorker, operationB, 0x0FC1);
TRANSFER_WORKER_FIELD(TransferWorker, operationBPending, 0x0FC6);
TRANSFER_WORKER_FIELD(TransferWorker, unknownFCC, 0x0FCC);
TRANSFER_WORKER_FIELD(TransferWorker, unknownFD0, 0x0FD0);
TRANSFER_WORKER_FIELD(TransferWorker, unknownFDC, 0x0FDC);
TRANSFER_WORKER_FIELD(TransferWorker, unknownFDD, 0x0FDD);
TRANSFER_WORKER_FIELD(TransferWorker, unknownFE0, 0x0FE0);
TRANSFER_WORKER_FIELD(TransferWorker, unknownFE8, 0x0FE8);
TRANSFER_WORKER_FIELD(TransferWorker, unknownFF8, 0x0FF8);
TRANSFER_WORKER_FIELD(TransferWorker, unknown1028, 0x1028);
TRANSFER_WORKER_FIELD(TransferWorker, unknown1034, 0x1034);
TRANSFER_WORKER_FIELD(TransferWorker, unknown1038, 0x1038);
TRANSFER_WORKER_FIELD(TransferWorker, slots, 0x1040);
TRANSFER_WORKER_FIELD(TransferWorker, operationC, 0x0FEA);
TRANSFER_WORKER_FIELD(TransferWorker, unknownFF0, 0x0FF0);
TRANSFER_WORKER_FIELD(TransferWorker, unknownFF4, 0x0FF4);
TRANSFER_WORKER_FIELD(TransferWorker, thread, 0x1050);
TRANSFER_WORKER_FIELD(TransferWorker, stack, 0x1110);
TRANSFER_WORKER_FIELD(TransferWorker, updatePending, 0x3110);
TRANSFER_WORKER_FIELD(TransferWorker, reqAdvance, 0x3113);
TRANSFER_WORKER_FIELD(TransferWorker, reqAddFriendRecord, 0x3118);
TRANSFER_WORKER_FIELD(TransferWorker, reqAddFriendArg3, 0x312C);
TRANSFER_WORKER_FIELD(TransferWorker, reqSetFriendRecord, 0x3130);
TRANSFER_WORKER_FIELD(TransferWorker, reqSetFriendArg, 0x313C);
TRANSFER_WORKER_FIELD(TransferWorker, reqRemoveFriendIndex, 0x3144);
TRANSFER_WORKER_FIELD(TransferWorker, reqCompactFriends, 0x3148);
TRANSFER_WORKER_FIELD(TransferWorker, reqOperationB1Args, 0x3150);
TRANSFER_WORKER_FIELD(TransferWorker, reqOperationB3Args, 0x3160);
TRANSFER_WORKER_FIELD(TransferWorker, reqOperationB4Args, 0x3170);
TRANSFER_WORKER_FIELD(TransferWorker, reqEnableOperationC, 0x317C);
TRANSFER_WORKER_FIELD(TransferWorker, reqCommand, 0x3180);
TRANSFER_WORKER_FIELD(TransferWorker, reqCommandArgs, 0x3184);
TRANSFER_WORKER_FIELD(TransferWorker, unknown31A0, 0x31A0);
TRANSFER_WORKER_FIELD(TransferWorker, statusLinkLevel, 0x31A4);
TRANSFER_WORKER_FIELD(TransferWorker, statusErrorState, 0x31B0);
TRANSFER_WORKER_FIELD(TransferWorker, statusErrorDisconnects, 0x31B8);
TRANSFER_WORKER_FIELD(TransferWorker, statusErrorClass, 0x31BC);
TRANSFER_WORKER_FIELD(TransferWorker, statusUserData, 0x31C0);
TRANSFER_WORKER_FIELD(TransferWorker, statusFlag4, 0x31C4);
TRANSFER_WORKER_FIELD(TransferWorker, status31C8, 0x31C8);
TRANSFER_WORKER_FIELD(TransferWorker, statusFriends, 0x31CC);
TRANSFER_WORKER_FIELD(TransferWorker, statusFriendData, 0x31D8);
TRANSFER_WORKER_FIELD(TransferWorker, statusFriendsChanged, 0x31DC);
TRANSFER_WORKER_FIELD(TransferWorker, statusFriendResult, 0x31E0);
TRANSFER_WORKER_FIELD(TransferWorker, statusOperationBRunning, 0x31E4);
TRANSFER_WORKER_FIELD(TransferWorker, statusFCC, 0x31E8);
TRANSFER_WORKER_FIELD(TransferWorker, status31EC, 0x31EC);
TRANSFER_WORKER_FIELD(TransferWorker, statusOperationCRunning, 0x31F4);
TRANSFER_WORKER_FIELD(TransferWorker, statusUserDataDirty, 0x31F8);
TRANSFER_WORKER_FIELD(TransferWorker, userDataDirty, 0x0002);
TRANSFER_WORKER_FIELD(TransferWorker, recordIds, 0x0FFC);
TRANSFER_WORKER_FIELD(TransferWorker, uploadedFileId, 0x1014);
TRANSFER_WORKER_FIELD(TransferWorker, downloadFileId, 0x1030);
TRANSFER_WORKER_FIELD(TransferWorker, downloadSize, 0x103C);
TRANSFER_WORKER_FIELD(TransferWorker, reqNdFile, 0x316C);
TRANSFER_WORKER_FIELD(TransferWorker, statusProfileId, 0x31C8);
TRANSFER_WORKER_FIELD(TransferWorker, statusNdSize, 0x31F0);
TRANSFER_WORKER_CHECK(sizeof(TransferWorker) == 0x31FC);

/* The message of statusErrorClass 0 (the classes start at 1), bank 7. */
#define TRANSFER_ERROR_MESSAGE 0x7005d

/* The friend flags of the accessors at 0x02026624-0x02026654: bit 0 of
 * GetNetworkStatusFlags is "a record is registered in this slot", bit 1 "the
 * friend registered this player too" (probably DWC_IsBuddyFriendData). */

/* The result of the friend requests (AddFriend, SetFriendAt and the
 * accessors built on them, statusFriendResult), with the message the
 * Center shows for it (AcceptFriendCode, ov005 0x021f90c4). */
enum TransferFriendResult {
    TRANSFER_FRIEND_DONE = 0,
    TRANSFER_FRIEND_LOCKED = 1,        /* the list cannot change now; "The friend code is incorrect." */
    TRANSFER_FRIEND_INVALID = 2,       /* "The friend code is incorrect." */
    TRANSFER_FRIEND_FULL = 3,          /* no free entry; the same message */
    TRANSFER_FRIEND_KNOWN = 4,         /* "This friend code has already been registered." */
    TRANSFER_FRIEND_SELF = 5           /* "This is your own friend code." */
};

/* ---- Local wireless (WM) callback records --------------------------------
 * The handlers at 0x02020120-0x02020800 receive NitroSDK WM callback
 * records; these are the layouts of the SDK 4.2 structs they read
 * (tools/NitroSDK/include/nitro/wm/common/wm.h), cut to the fields used.
 * The first argument of those handlers is the wireless session object
 * CMpMgr (MpMgr in wwdiy/multiplayer.h, global 0x021a2b34). */

/* WM_STATECODE_* values seen in the handlers. */
enum TransferWmState {
    TRANSFER_WM_STATE_PARENT_START = 0,
    TRANSFER_WM_STATE_BEACON_SENT = 2,
    TRANSFER_WM_STATE_PARENT_NOT_FOUND = 4,
    TRANSFER_WM_STATE_PARENT_FOUND = 5,
    TRANSFER_WM_STATE_CONNECT_START = 6,
    TRANSFER_WM_STATE_CONNECTED = 7,
    TRANSFER_WM_STATE_BEACON_LOST = 8,
    TRANSFER_WM_STATE_DISCONNECTED = 9,
    TRANSFER_WM_STATE_MP_START = 10,
    TRANSFER_WM_STATE_MPEND_IND = 11,
    TRANSFER_WM_STATE_MP_IND = 12,
    TRANSFER_WM_STATE_MPACK_IND = 13,
    TRANSFER_WM_STATE_DISCONNECTED_FROM_MYSELF = 26
};

/* WM_ERRCODE_* values seen in the handlers. */
enum TransferWmError {
    TRANSFER_WM_ERROR_SUCCESS = 0,
    TRANSFER_WM_ERROR_FAILED = 1,
    TRANSFER_WM_ERROR_TIMEOUT = 9,
    TRANSFER_WM_ERROR_NO_ENTRY = 11,
    TRANSFER_WM_ERROR_OVER_MAX_ENTRY = 12,
    TRANSFER_WM_ERROR_INVALID_POLLBITMAP = 13,
    TRANSFER_WM_ERROR_SEND_FAILED = 15
};

/* WMGameInfo attribute bits (gameInfo.attribute). */
#define TRANSFER_WM_ATTR_ENTRY 1       /* WM_ATTR_FLAG_ENTRY: the parent accepts children */
#define TRANSFER_WM_ATTR_MB 2          /* WM_ATTR_FLAG_MB: a download play parent */
#define TRANSFER_WM_MAC_SIZE 6

/* WMStartScanCallback, through the first word of gameInfo.userGameInfo. */
typedef struct TransferWmScanResult {
    unsigned short apiid;
    unsigned short errcode;            /* 0x02 */
    unsigned short wlCmdID;
    unsigned short wlResult;
    unsigned short state;              /* 0x08 */
    unsigned char macAddress[TRANSFER_WM_MAC_SIZE]; /* 0x0A */
    unsigned short channel;            /* 0x10 */
    unsigned short linkLevel;
    unsigned short ssidLength;
    unsigned short ssid[16];           /* 0x16 */
    unsigned short gameInfoLength;     /* 0x36 */
    /* 0x38 WMGameInfo */
    unsigned short magicNumber;
    unsigned char ver;
    unsigned char platform;
    unsigned int ggid;                 /* 0x3C */
    unsigned short tgid;
    unsigned char userGameInfoLength;
    unsigned char attribute;           /* 0x43 TRANSFER_WM_ATTR_* */
    unsigned short parentMaxSize;
    unsigned short childMaxSize;
    unsigned int userGameInfo0;        /* 0x48 the first word of the game's own beacon data */
} TransferWmScanResult;
TRANSFER_WORKER_FIELD(TransferWmScanResult, state, 0x08);
TRANSFER_WORKER_FIELD(TransferWmScanResult, gameInfoLength, 0x36);
TRANSFER_WORKER_FIELD(TransferWmScanResult, magicNumber, 0x38);
TRANSFER_WORKER_FIELD(TransferWmScanResult, attribute, 0x43);
TRANSFER_WORKER_FIELD(TransferWmScanResult, userGameInfo0, 0x48);

/* WMStartConnectCallback (the child's connection to a parent). */
typedef struct TransferWmConnectResult {
    unsigned short apiid;
    unsigned short errcode;            /* 0x02 */
    unsigned short wlCmdID;
    unsigned short wlResult;
    unsigned short state;              /* 0x08 */
    unsigned short aid;                /* 0x0A association ID given by the parent */
    unsigned short reason;
    unsigned short wlStatus;
    unsigned char macAddress[TRANSFER_WM_MAC_SIZE]; /* 0x10 */
    unsigned short parentSize;
    unsigned short childSize;
} TransferWmConnectResult;
TRANSFER_WORKER_FIELD(TransferWmConnectResult, aid, 0x0A);
TRANSFER_WORKER_FIELD(TransferWmConnectResult, macAddress, 0x10);

/* WMStartParentCallback (a child connecting to this parent). */
typedef struct TransferWmParentResult {
    unsigned short apiid;
    unsigned short errcode;            /* 0x02 */
    unsigned short wlCmdID;
    unsigned short wlResult;
    unsigned short state;              /* 0x08 */
    unsigned char macAddress[TRANSFER_WM_MAC_SIZE]; /* 0x0A */
    unsigned short aid;                /* 0x10 */
    unsigned short reason;
    unsigned char ssid[24];            /* 0x14 the child's data */
    unsigned short parentSize;
    unsigned short childSize;
} TransferWmParentResult;
TRANSFER_WORKER_FIELD(TransferWmParentResult, aid, 0x10);
TRANSFER_WORKER_FIELD(TransferWmParentResult, ssid, 0x14);

/* WMStartMPCallback, through state. */
typedef struct TransferWmMPResult {
    unsigned short apiid;
    unsigned short errcode;            /* 0x02 */
    unsigned short state;              /* 0x04 */
} TransferWmMPResult;
TRANSFER_WORKER_FIELD(TransferWmMPResult, state, 0x04);

#endif
