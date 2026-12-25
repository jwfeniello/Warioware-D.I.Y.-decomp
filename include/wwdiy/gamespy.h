/* GameSpy SDK as linked into the main binary (0x02050000-0x0206f3e0): the
 * common part (sockets, tasks, big numbers, XML, SOAP, UDP engine), ghttp,
 * GP (the presence client), gstats and gt2 (the UDP transport).
 *
 * Names follow the library: function prefixes gsi/gs (common), ghttp/ghi
 * (HTTP: public/internal), gp/gpi (presence), gt2/gti2 (transport). The
 * layouts below are those of this game's version, read from its code.
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. GAMESPY_FIELD checks each named field's offset
 * when a source includes this header, so a wrong pad size fails to compile.
 * C and C++ compatible, plain C types only. */
#ifndef WWDIY_GAMESPY_H
#define WWDIY_GAMESPY_H

#define GAMESPY_CAT2(a, b) a##b
#define GAMESPY_CAT(a, b) GAMESPY_CAT2(a, b)
#define GAMESPY_CHECK(condition) \
    typedef char GAMESPY_CAT(gamespy_offset_check_, __LINE__)[(condition) ? 1 : -1]
#define GAMESPY_FIELD(type, field, offset) \
    GAMESPY_CHECK((unsigned long)&((type *)0)->field == (offset))

/* GameSpy's containers (DArray and HashTable) are only handled by pointer. */
typedef struct GSArray GSArray;
typedef struct GSHashTable GSHashTable;

#define GS_NO_SOCKET (-1)
#define GS_SHUTDOWN_BOTH 2 /* nonport_shutdown: stop sending and receiving */

/* ---- common ---------------------------------------------------------- */

/* Static variables of the socket, memory and local address functions. */
typedef struct GSNonportState {
    char *noAliases;                     /* 0x00 an empty list */
    int lastError;                       /* 0x04 what GOAGetLastError returns */
    void *(*mallocCallback)(unsigned int size);                /* 0x08 */
    void (*freeCallback)(void *memory);                        /* 0x0C */
    void *(*reallocCallback)(void *memory, unsigned int size); /* 0x10 */
    void *(*memalignCallback)(unsigned int boundary, unsigned int size); /* 0x14 */
    /* 0x18 the host entry getlocalhost fills in (a GSHostEntry) */
    const char *hostName;                /* 0x18 */
    void *hostAliases;                   /* 0x1C */
    short hostAddressType;               /* 0x20 */
    short hostAddressLength;             /* 0x22 */
    void *hostAddressList;               /* 0x24 */
    unsigned int localAddress;           /* 0x28 0 = not connected */
    unsigned char unused2C[0x3C - 0x2C];
    unsigned int *addressList[2];        /* 0x3C ends with NULL */
} GSNonportState;
GAMESPY_FIELD(GSNonportState, lastError, 0x04);
GAMESPY_FIELD(GSNonportState, memalignCallback, 0x14);
GAMESPY_FIELD(GSNonportState, hostAddressList, 0x24);
GAMESPY_FIELD(GSNonportState, addressList, 0x3C);

/* Host entry as gethostbyname returns it. */
typedef struct GSHostEntry {
    char *name;
    unsigned char unused4[0xC - 0x4];
    unsigned int **addresses;            /* 0x0C */
} GSHostEntry;
GAMESPY_FIELD(GSHostEntry, addresses, 0x0C);

/* Answer of a host name lookup (it is finished as soon as it is started). */
typedef struct GSResolveHandle {
    unsigned char unused0[0x4 - 0x0];
    unsigned int ip;                     /* 0x04 */
} GSResolveHandle;

/* Availability check of the game's GameSpy services (gAvailableCheck). */
typedef struct GSAvailableCheck {
    int socket;                          /* 0x00 */
    unsigned char unused4[0x4C - 0x4];
    int packetSize;                      /* 0x4C */
    unsigned int sendTime;               /* 0x50 */
    unsigned char unused54[0x58 - 0x54];
} GSAvailableCheck;
GAMESPY_FIELD(GSAvailableCheck, packetSize, 0x4C);

typedef enum GSAvailableResult {
    GSIACWaiting,
    GSIACAvailable,
    GSIACUnavailable,
    GSIACTemporarilyUnavailable
} GSAvailableResult;

typedef enum GSTaskResult {
    GSTaskResult_None,
    GSTaskResult_InProgress,
    GSTaskResult_Canceled,
    GSTaskResult_TimedOut,
    GSTaskResult_Finished
} GSTaskResult;

/* A task of the core: work that gsCoreThink continues until it is done. */
typedef struct GSTask {
    int id;
    unsigned int timeout;                /* 0x04 ms, 0 = none */
    unsigned int startTime;              /* 0x08 */
    int autoThink;                       /* 0x0C gsCoreThink runs it */
    int isStarted;                       /* 0x10 */
    int isRunning;                       /* 0x14 */
    int isCanceled;                      /* 0x18 */
    int isCallbackPending;               /* 0x1C */
    void *data;                          /* 0x20 given to the callbacks */
    void (*execute)(void *data);         /* 0x24 */
    void (*callback)(void *data, int result); /* 0x28 */
    void (*cancel)(void *data);          /* 0x2C */
    int (*cleanup)(void *data);          /* 0x30 nonzero once freed */
    int (*think)(void *data);            /* 0x34 returns a GSTaskResult */
} GSTask;
GAMESPY_FIELD(GSTask, data, 0x20);
GAMESPY_FIELD(GSTask, think, 0x34);

#define GS_CORE_MAX_TASKS 40

/* The one core object: the list of running tasks, with a user count. */
typedef struct GSCore {
    int refCount;                        /* 0x00 */
    int isStaticInitialized;             /* 0x04 the lock exists */
    int isInitialized;                   /* 0x08 */
    int isShuttingDown;                  /* 0x0C */
    unsigned char queueLock[0x18];       /* 0x10 an OSMutex */
    GSTask *tasks[GS_CORE_MAX_TASKS];    /* 0x28 */
} GSCore;
GAMESPY_FIELD(GSCore, isShuttingDown, 0x0C);
GAMESPY_FIELD(GSCore, tasks, 0x28);

typedef enum GSCoreState {
    GSCore_IN_USE,
    GSCore_SHUTDOWN_PENDING,
    GSCore_SHUTDOWN_COMPLETE
} GSCoreState;

/* A big number (RSA), least significant word first. */
typedef struct GSLargeInt {
    unsigned int length;                 /* words in use */
    unsigned int data[0x40];
} GSLargeInt;

/* SHA-1 in progress (gsSHA1.c). */
typedef struct GSSHA1Context {
    unsigned int hash[5];
    unsigned int lengthLow;              /* 0x14 message length in bits */
    unsigned int lengthHigh;             /* 0x18 */
    unsigned short blockIndex;           /* 0x1C */
    unsigned char unused1E[0x60 - 0x1E];
    int computed;                        /* 0x60 */
    int corrupted;                       /* 0x64 */
} GSSHA1Context;
GAMESPY_FIELD(GSSHA1Context, blockIndex, 0x1C);
GAMESPY_FIELD(GSSHA1Context, computed, 0x60);

/* Growing text that a SOAP request is written to. */
typedef struct GSXmlWriter {
    char *buffer;
    int length;                          /* 0x04 */
    int capacity;                        /* 0x08 */
    int closed;                          /* 0x0C the envelope is ended */
} GSXmlWriter;
#define GS_XML_BUFFER_INCREMENT 0x400

/* One element the XML reader found. */
typedef struct GSXmlElement {
    const char *name;                    /* 0x00 not terminated */
    unsigned char unused4[0x8 - 0x4];
    const char *value;                   /* 0x08 not terminated */
    unsigned char unusedC[0x14 - 0xC];
    int parentIndex;                     /* 0x14 -1 = none */
} GSXmlElement;
GAMESPY_FIELD(GSXmlElement, parentIndex, 0x14);

typedef struct GSXmlAttribute {
    const char *name;                    /* same layout as GSXmlElement */
    unsigned char unused4[0x8 - 0x4];
    const char *value;
    unsigned char unusedC[0x14 - 0xC];
    int elementIndex;
} GSXmlAttribute;

typedef struct GSXmlReader {
    GSArray *elements;                   /* of GSXmlElement */
    GSArray *attributes;                 /* of GSXmlAttribute */
    int elementIndex;                    /* 0x08 element it is in, -1 = none */
    int valueIndex;                      /* 0x0C child read last, -1 = none */
} GSXmlReader;

/* A SOAP request and its answer: the data of a core task. */
typedef struct GSSoapTask {
    void (*callback)(int result, GSXmlWriter *request, GSXmlReader *response,
                     void *userData);
    void *customCallback;                /* 0x04 always NULL here */
    const char *url;                     /* 0x08 */
    const char *service;                 /* 0x0C */
    GSXmlWriter *request;                /* 0x10 */
    GSXmlReader *response;               /* 0x14 */
    char *responseText;                  /* 0x18 */
    struct GHIPost *post;                /* 0x1C */
    void *userData;                      /* 0x20 */
    GSTask *task;                        /* 0x24 */
    int httpRequest;                     /* 0x28 */
    int httpResult;                      /* 0x2C a GHTTPResult */
    int completed;                       /* 0x30 */
} GSSoapTask;
GAMESPY_FIELD(GSSoapTask, request, 0x10);
GAMESPY_FIELD(GSSoapTask, completed, 0x30);

/* ---- UDP engine: shares one gt2 socket between several users --------- */

#define GS_UDP_HEADER_LENGTH 16

typedef enum GSUdpError {
    GS_UDP_NO_ERROR,
    GS_UDP_NO_MEMORY,
    GS_UDP_REJECTED,
    GS_UDP_NETWORK_ERROR
} GSUdpError;

typedef struct GSUdpEngine {
    struct GTI2Socket *socket;           /* 0x00 */
    GSArray *remotePeers;                /* 0x04 of GSUdpRemotePeer */
    GSArray *messageHandlers;            /* 0x08 of GSUdpMessageHandler */
    int initialized;                     /* 0x0C */
    unsigned char unused10[0x24 - 0x10];
    void (*networkError)(int error, void *userData); /* 0x24 the app's */
    int (*unknownMessage)(unsigned int ip, int port, char *message,
                          int length, void *userData); /* 0x28 the app's */
    void *userData;                      /* 0x2C */
    unsigned char unused30[0x38 - 0x30];
    unsigned short localPort;            /* 0x38 */
} GSUdpEngine;
GAMESPY_FIELD(GSUdpEngine, networkError, 0x24);
GAMESPY_FIELD(GSUdpEngine, localPort, 0x38);

typedef struct GSUdpRemotePeer {
    unsigned int ip;
    unsigned short port;                 /* 0x04 */
    struct GTI2Connection *connection;   /* 0x08 */
} GSUdpRemotePeer;

typedef struct GSUdpMessageHandler {
    unsigned char initialMessage[GS_UDP_HEADER_LENGTH];
    unsigned char header[GS_UDP_HEADER_LENGTH];
    GSArray *pendingConnections;         /* 0x20 */
    unsigned char unused24[0x34 - 0x24];
    void (*networkError)(int error, void *userData); /* 0x34 */
    void *userData;                      /* 0x38 */
} GSUdpMessageHandler;
GAMESPY_FIELD(GSUdpMessageHandler, networkError, 0x34);

/* ---- ghttp ----------------------------------------------------------- */

typedef enum GHTTPState {
    GHTTPSocketInit,
    GHTTPHostLookup,
    GHTTPLookupPending,
    GHTTPConnecting,
    GHTTPSecuringSession,
    GHTTPSendingRequest,
    GHTTPPosting,
    GHTTPWaiting,
    GHTTPReceivingStatus,
    GHTTPReceivingHeaders,
    GHTTPReceivingFile
} GHTTPState;

typedef enum GHTTPResult {
    GHTTPSuccess,
    GHTTPOutOfMemory,
    GHTTPBufferOverflow,
    GHTTPParseURLFailed,
    GHTTPHostLookupFailed,
    GHTTPSocketFailed,
    GHTTPConnectFailed,
    GHTTPBadResponse,
    GHTTPRequestRejected,
    GHTTPUnauthorized,
    GHTTPForbidden,
    GHTTPFileNotFound,
    GHTTPServerError,
    GHTTPFileWriteFailed,
    GHTTPFileReadFailed,
    GHTTPFileIncomplete,
    GHTTPFileToBig,
    GHTTPEncryptionError,
    GHTTPRequestCancelled
} GHTTPResult;

/* How a request was made. */
typedef enum GHIRequestType {
    GHIGET,
    GHISAVE,
    GHISTREAM,
    GHIHEAD,
    GHIPOST
} GHIRequestType;

typedef enum GHTTPBool {
    GHTTPFalse,
    GHTTPTrue
} GHTTPBool;

/* What ghiDoReceive returns. */
typedef enum GHIRecvResult {
    GHIRecvData,
    GHINoData,
    GHIConnClosed,
    GHIError
} GHIRecvResult;

/* What ghiTrySendThenBuffer returns. */
typedef enum GHITrySendResult {
    GHITrySendError,
    GHITrySendSent,
    GHITrySendBuffered
} GHITrySendResult;

/* What the functions that send one part of a post return. */
typedef enum GHIPostingResult {
    GHIPostingError,
    GHIPostingDone,
    GHIPostingWaitForContinue
} GHIPostingResult;

typedef enum GHIEncryptionResult {
    GHIEncryptionResult_None,
    GHIEncryptionResult_Success,
    GHIEncryptionResult_BufferTooSmall,
    GHIEncryptionResult_Error
} GHIEncryptionResult;

#define GHTTPEncryptionEngine_None 0
#define GHTTPEncryptionEngine_GameSpy 1

#define GHIHttps 1                       /* GHIConnection.protocol */
#define GHI_MAX_REDIRECTS 10
#define GHI_CHUNK_HEADER_LENGTH 10

/* Text or data a connection builds, sends or receives. */
typedef struct GHIBuffer {
    struct GHIConnection *connection;
    char *data;                          /* 0x04 */
    int size;                            /* 0x08 */
    int length;                          /* 0x0C */
    int position;                        /* 0x10 read or sent so far */
    int sizeIncrement;                   /* 0x14 */
    int fixed;                           /* 0x18 cannot grow */
    int dontFree;                        /* 0x1C data belongs to the caller */
    int readOnly;                        /* 0x20 */
} GHIBuffer;

/* Encryption of an https connection. */
typedef struct GHIEncryptor {
    struct GHISslState *session;         /* 0x00 */
    int engine;                          /* 0x04 GHTTPEncryptionEngine_* */
    int initialized;                     /* 0x08 */
    int sessionEstablished;              /* 0x0C */
    int (*init)(struct GHIConnection *connection, struct GHIEncryptor *encryptor);
    int (*cleanup)(struct GHIConnection *connection, struct GHIEncryptor *encryptor);
    int (*encrypt)();                    /* 0x18 */
    int (*decrypt)();                    /* 0x1C */
} GHIEncryptor;

/* Body of a POST request: form fields, files or one XML text. */
typedef struct GHIPost {
    GSArray *data;                       /* 0x00 of GHIPostData */
    void *callback;
    unsigned char unused8[0xC - 0x8];
    int hasFiles;                        /* 0x0C */
    int hasSoap;                         /* 0x10 */
    int useDIME;                         /* 0x14 */
    int autoFree;                        /* 0x18 freed with its request */
} GHIPost;

typedef enum GHIPostDataType {
    GHIString,
    GHIFileDisk,
    GHIFileMemory,
    GHIXmlData
} GHIPostDataType;

typedef struct GHIPostData {
    int type;                            /* a GHIPostDataType */
    unsigned char unused4[0x8 - 0x4];
    GSXmlWriter *xml;                    /* 0x08 (GHIXmlData) */
    unsigned char unusedC[0x18 - 0xC];
} GHIPostData;

/* Progress of one GHIPostData while it is sent. */
typedef struct GHIPostState {
    GHIPostData *data;
    int position;
    void *file;                          /* 0x08 (GHIFileDisk) */
} GHIPostState;

/* One HTTP request; its slot number is what the user knows it by. */
typedef struct GHIConnection {
    int inUse;                           /* 0x00 */
    int request;                         /* 0x04 slot number */
    unsigned char unused8[0xC - 0x8];
    int type;                            /* 0x0C a GHIRequestType */
    int state;                           /* 0x10 a GHTTPState */
    char *URL;                           /* 0x14 */
    char *serverAddress;                 /* 0x18 */
    unsigned int serverIP;               /* 0x1C */
    unsigned short serverPort;           /* 0x20 */
    char *requestPath;                   /* 0x24 */
    int protocol;                        /* 0x28 GHIHttps = encrypted */
    char *sendHeaders;                   /* 0x2C */
    unsigned char unused30[0x3C - 0x30];
    int result;                          /* 0x3C a GHTTPResult */
    void (*progressCallback)(int request, int state, const char *buffer,
                             int bufferLength, int bytesReceived, int totalSize,
                             void *param); /* 0x40 */
    int (*completedCallback)(int request, int result, char *buffer,
                             int bufferLength, void *param); /* 0x44 */
    void *callbackParam;                 /* 0x48 */
    int socket;                          /* 0x4C */
    int socketError;                     /* 0x50 */
    GHIBuffer sendBuffer;                /* 0x54 waits for the socket */
    GHIBuffer encodeBuffer;              /* 0x78 plain text to encrypt */
    GHIBuffer recvBuffer;                /* 0x9C plain answer */
    GHIBuffer decodeBuffer;              /* 0xC0 encrypted answer */
    GHIBuffer getFileBuffer;             /* 0xE4 the requested file */
    unsigned char unused108[0x10C - 0x108];
    int statusMajorVersion;              /* 0x10C */
    int statusMinorVersion;              /* 0x110 */
    int statusCode;                      /* 0x114 */
    int statusStringIndex;               /* 0x118 */
    int headerStringIndex;               /* 0x11C in recvBuffer */
    int completed;                       /* 0x120 */
    int fileBytesReceived;               /* 0x124 */
    int totalSize;                       /* 0x128 -1 = unknown */
    char *redirectURL;                   /* 0x12C */
    int redirectCount;                   /* 0x130 */
    int chunkedTransfer;                 /* 0x134 */
    char chunkHeader[12];                /* 0x138 */
    int chunkHeaderLength;               /* 0x144 */
    int chunkBytesLeft;                  /* 0x148 */
    int chunkReadingState;               /* 0x14C */
    int processing;                      /* 0x150 guards against reentry */
    int connectionClosed;                /* 0x154 */
    unsigned char unused158[0x160 - 0x158];
    GHIPost *post;                       /* 0x160 */
    GSArray *postStates;                 /* 0x164 of GHIPostState */
    int postIndex;                       /* 0x168 */
    int postBytesPosted;                 /* 0x16C */
    int postTotalBytes;                  /* 0x170 */
    void (*postCallback)(int request, int bytesPosted, int totalBytes,
                         int objectsPosted, int totalObjects, void *param);
    unsigned char unused178[0x17C - 0x178];
    int waitPostContinue;                /* 0x17C */
    unsigned char unused180[0x184 - 0x180];
    unsigned int maxRecvTime;            /* 0x184 ms per think */
    char *proxyServer;                   /* 0x188 */
    unsigned char unused18C[0x190 - 0x18C];
    GHIEncryptor encryptor;              /* 0x190 */
    GSResolveHandle *lookup;             /* 0x1B0 */
} GHIConnection;
GAMESPY_FIELD(GHIConnection, sendHeaders, 0x2C);
GAMESPY_FIELD(GHIConnection, result, 0x3C);
GAMESPY_FIELD(GHIConnection, completedCallback, 0x44);
GAMESPY_FIELD(GHIConnection, sendBuffer, 0x54);
GAMESPY_FIELD(GHIConnection, encodeBuffer, 0x78);
GAMESPY_FIELD(GHIConnection, recvBuffer, 0x9C);
GAMESPY_FIELD(GHIConnection, decodeBuffer, 0xC0);
GAMESPY_FIELD(GHIConnection, getFileBuffer, 0xE4);
GAMESPY_FIELD(GHIConnection, completed, 0x120);
GAMESPY_FIELD(GHIConnection, chunkHeader, 0x138);
GAMESPY_FIELD(GHIConnection, connectionClosed, 0x154);
GAMESPY_FIELD(GHIConnection, post, 0x160);
GAMESPY_FIELD(GHIConnection, postCallback, 0x174);
GAMESPY_FIELD(GHIConnection, maxRecvTime, 0x184);
GAMESPY_FIELD(GHIConnection, encryptor, 0x190);
GAMESPY_FIELD(GHIConnection, lookup, 0x1B0);

/* The connection slots (ghiConnectionList). */
typedef struct GHIConnectionList {
    int count;                           /* slots */
    int used;                            /* requests in progress */
} GHIConnectionList;

/* SSL state of one connection. */
typedef struct GHISslState {
    unsigned char unused0[0x5A4 - 0x0];
    unsigned char handshakeMD5[0x58];    /* 0x5A4 an MD5 context */
    GSSHA1Context handshakeSHA1;         /* 0x5FC */
    unsigned char unused664[0x684 - 0x664];
    unsigned char clientRandom[0x20];    /* 0x684 time (4), random (28) */
    unsigned char unused6A4[0x704 - 0x6A4];
} GHISslState;
GAMESPY_FIELD(GHISslState, handshakeSHA1, 0x5FC);
GAMESPY_FIELD(GHISslState, clientRandom, 0x684);
GAMESPY_CHECK(sizeof(GHISslState) == 0x704);

/* ---- GP -------------------------------------------------------------- */

typedef enum GPResult {
    GP_NO_ERROR,
    GP_MEMORY_ERROR,
    GP_PARAMETER_ERROR,
    GP_NETWORK_ERROR,
    GP_SERVER_ERROR
} GPResult;

typedef enum GPIBool {
    GPIFalse,
    GPITrue
} GPIBool;

#define GP_FATAL 1

/* GP error codes used by matched code. */
#define GP_NETWORK 0x05
#define GP_CONNECTION_CLOSED 0x07
#define GP_LOGIN_CONNECTION_FAILED 0x107

#define GP_ERROR_STRING_LENGTH 0x100

/* GPIConnection.connectState; the numbers are what the code shows, the
 * names of 0 and 1 are the library's. */
typedef enum GPIConnectState {
    GPI_NOT_CONNECTED,
    GPI_CONNECTING,
    GPI_NEGOTIATING,
    GPI_CONNECTED,
    GPI_DISCONNECTED,
    GPI_PROFILE_DELETING
} GPIConnectState;

/* State of a socket that gpiCheckSocketConnect reports. */
#define GPI_SOCKET_NOT_CONNECTED 0
#define GPI_SOCKET_DISCONNECTED 4

typedef struct GPIBuffer {
    char *buffer;
    int size;                            /* 0x04 */
    int length;                          /* 0x08 */
    int position;                        /* 0x0C */
} GPIBuffer;

/* A request the server or the search manager still has to answer. */
typedef struct GPIOperation {
    int type;                            /* a GPIOperationType */
    void *data;                          /* 0x04 */
    int blocking;                        /* 0x08 */
    void *callback;                      /* 0x0C */
    void *callbackParam;                 /* 0x10 */
    int state;                           /* 0x14 */
    int id;                              /* 0x18 */
} GPIOperation;

typedef enum GPIOperationType {
    GPI_CONNECT,
    GPI_NEW_PROFILE,
    GPI_GET_INFO,
    GPI_PROFILE_SEARCH
} GPIOperationType;

typedef struct GPIKey {
    char *name;
    char *value;
} GPIKey;

/* What the server told about a buddy: the old text status ... */
typedef struct GPIBuddyStatus {
    int buddyIndex;
    int status;                          /* 0x04 */
    char *statusString;                  /* 0x08 */
    char *locationString;                /* 0x0C */
    unsigned int ip;                     /* 0x10 */
    unsigned short port;                 /* 0x14 */
    int quietModeFlags;                  /* 0x18 */
} GPIBuddyStatus;

/* ... and the newer one with its game fields. */
typedef struct GPIBuddyStatusInfo {
    int buddyIndex;
    int statusState;                     /* 0x04 */
    char *richStatus;                    /* 0x08 */
    char *gameType;                      /* 0x0C */
    char *gameVariant;                   /* 0x10 */
    char *gameMapName;                   /* 0x14 */
    unsigned char unused18[0x1C - 0x18];
    unsigned int buddyIp;                /* 0x1C */
    unsigned short buddyPort;            /* 0x20 */
    unsigned char unused22[0x30 - 0x22];
    int quietModeFlags;                  /* 0x30 */
    unsigned char unused34[0x38 - 0x34];
    GSArray *extendedInfoKeys;           /* 0x38 of GPIKey */
} GPIBuddyStatusInfo;
GAMESPY_FIELD(GPIBuddyStatusInfo, buddyPort, 0x20);
GAMESPY_FIELD(GPIBuddyStatusInfo, quietModeFlags, 0x30);
GAMESPY_FIELD(GPIBuddyStatusInfo, extendedInfoKeys, 0x38);

/* Someone the client knows something about. */
typedef struct GPIProfile {
    int profileId;
    int userId;                          /* 0x04 */
    GPIBuddyStatus *buddyStatus;         /* 0x08 NULL = no buddy */
    GPIBuddyStatusInfo *buddyStatusInfo; /* 0x0C */
    void *cache;                         /* 0x10 cached profile info */
    char *authSig;                       /* 0x14 of a buddy request */
    int requestCount;                    /* 0x18 */
    char *peerSig;                       /* 0x1C */
} GPIProfile;
GAMESPY_FIELD(GPIProfile, peerSig, 0x1C);
GAMESPY_CHECK(sizeof(GPIProfile) == 0x20);

/* A message to another client: type below 100 is a buddy message. */
typedef struct GPIMessage {
    GPIBuffer buffer;
    int type;                            /* 0x10 */
    int start;                           /* 0x14 text within the buffer */
} GPIMessage;
#define GPI_BM_NUM_TYPES 100
GAMESPY_CHECK(sizeof(GPIMessage) == 0x18);

typedef struct GPIPeerOp {
    int state;
    void *userData;
    void *callback;                      /* 0x08 */
    struct GPIPeerOp *next;              /* 0x0C */
} GPIPeerOp;

/* GPIPeer.state. */
typedef enum GPIPeerState {
    GPI_PEER_NOT_CONNECTED = 100,
    GPI_PEER_GETTING_SIG,
    GPI_PEER_GOT_SIG,
    GPI_PEER_CONNECTING,
    GPI_PEER_WAITING,
    GPI_PEER_CONNECTED,
    GPI_PEER_DISCONNECTED
} GPIPeerState;

/* Direct connection to another client. */
typedef struct GPIPeer {
    int state;                           /* a GPIPeerState */
    int initiated;                       /* 0x04 by this side */
    unsigned int ip;                     /* 0x08 */
    unsigned short port;                 /* 0x0C */
    int profile;                         /* 0x10 */
    int timeout;                         /* 0x14 */
    unsigned char unused18[0x1C - 0x18];
    GPIBuffer inputBuffer;               /* 0x1C */
    GPIBuffer outputBuffer;              /* 0x2C */
    GSArray *messages;                   /* 0x3C of GPIMessage */
    GPIPeerOp *opList;                   /* 0x40 */
    GPIPeerOp *firstOp;                  /* 0x44 */
    GPIPeerOp *lastOp;                   /* 0x48 */
    struct GPIPeer *next;                /* 0x4C */
} GPIPeer;
GAMESPY_FIELD(GPIPeer, messages, 0x3C);
GAMESPY_CHECK(sizeof(GPIPeer) == 0x50);

/* Data of a GPI_PROFILE_SEARCH operation. */
typedef struct GPISearchData {
    int type;                            /* GPI_SEARCH_* */
    int socket;                          /* 0x04 */
    unsigned char unused8[0x14C - 0x8];
    int *buddyProfileIds;                /* 0x14C */
    int buddyProfileCount;               /* 0x150 */
} GPISearchData;
GAMESPY_FIELD(GPISearchData, buddyProfileIds, 0x14C);
#define GPI_SEARCH_OTHERS_BUDDY_LIST 9

/* State of the presence client; the user holds a pointer to it, so the
 * functions take a GPIConnection **. */
typedef struct GPIConnection {
    char errorString[GP_ERROR_STRING_LENGTH];
    unsigned char unused100[0x104 - 0x100];
    int infoCachingBuddyOnly;            /* 0x104 */
    int simulation;                      /* 0x108 no network at all */
    unsigned char unused10C[0x198 - 0x10C];
    int sessionKey;                      /* 0x198 */
    int userId;                          /* 0x19C */
    int profileId;                       /* 0x1A0 */
    int partnerId;                       /* 0x1A4 */
    unsigned char unused1A8[0x1F0 - 0x1A8];
    int socket;                          /* 0x1F0 of the connection manager */
    int connectState;                    /* 0x1F4 a GPIConnectState */
    GPIBuffer socketBuffer;              /* 0x1F8 received */
    char *inputBuffer;                   /* 0x208 one message of it */
    int inputBufferSize;                 /* 0x20C */
    GPIBuffer outputBuffer;              /* 0x210 to send */
    char udpHeader[GS_UDP_HEADER_LENGTH]; /* 0x220 of the UDP engine */
    unsigned char unused230[0x238 - 0x230];
    int searchCount;                     /* 0x238 */
    unsigned char unused23C[0x3B4 - 0x23C];
    GSArray *extendedInfoKeys;           /* 0x3B4 of GPIKey */
    unsigned char unused3B8[0x5B8 - 0x3B8];
    int errorCode;                       /* 0x5B8 */
    unsigned char unused5BC[0x5C4 - 0x5BC];
    GPIOperation *operations;            /* 0x5C4 */
    GSHashTable *profiles;               /* 0x5C8 of GPIProfile */
    int profileCount;                    /* 0x5CC */
    int buddyCount;                      /* 0x5D0 */
    GPIPeer *peers;                      /* 0x5D4 */
    unsigned char unused5D8[0x5E0 - 0x5D8];
    GPIBuffer updateproBuffer;           /* 0x5E0 changed profile fields */
    GPIBuffer updateuiBuffer;            /* 0x5F0 changed user fields */
    unsigned char unused600[0x610 - 0x600];
    char loginTicket[0x1C];              /* 0x610 */
    int quietModeFlags;                  /* 0x62C */
    int keepAliveTime;                   /* 0x630 of the last traffic */
} GPIConnection;
GAMESPY_FIELD(GPIConnection, socket, 0x1F0);
GAMESPY_FIELD(GPIConnection, outputBuffer, 0x210);
GAMESPY_FIELD(GPIConnection, extendedInfoKeys, 0x3B4);
GAMESPY_FIELD(GPIConnection, errorCode, 0x5B8);
GAMESPY_FIELD(GPIConnection, peers, 0x5D4);
GAMESPY_FIELD(GPIConnection, updateuiBuffer, 0x5F0);
GAMESPY_FIELD(GPIConnection, keepAliveTime, 0x630);

#define GP_LOGIN_TICKET_LENGTH 25
#define GPI_KEEP_ALIVE_DELAY 120000      /* ms */

/* What gpGetBuddyStatus fills in. */
typedef struct GPBuddyStatus {
    int profile;
    int status;                          /* 0x04 */
    char statusString[0x100];            /* 0x08 */
    char locationString[0x100];          /* 0x108 */
    unsigned int ip;                     /* 0x208 */
    int port;                            /* 0x20C */
    int quietModeFlags;                  /* 0x210 */
} GPBuddyStatus;
GAMESPY_FIELD(GPBuddyStatus, quietModeFlags, 0x210);

/* ---- gstats ---------------------------------------------------------- */

typedef enum GSBucketType {
    bt_int,
    bt_float,
    bt_string
} GSBucketType;

/* One statistic of a game (gbucket.c). */
typedef struct GSBucket {
    char *name;
    int type;                            /* 0x04 a GSBucketType */
    int sampleCount;                     /* 0x08 values averaged so far */
    int value[2];                        /* 0x0C int, double or char * */
} GSBucket;

/* Values handed to the bucket functions by address (gBucketValues). */
typedef struct GSBucketValues {
    unsigned char unused0[0x4 - 0x0];
    int integer;                         /* 0x04 */
    int number[2];                       /* 0x08 a double */
} GSBucketValues;

/* Variables of gstats.c with a start value (gStatsSocketData). */
typedef struct GSStatsSocketData {
    unsigned char unused0[0x4 - 0x0];
    int socket;                          /* 0x04 */
} GSStatsSocketData;

/* Variables of gstats.c without one (gStatsState). */
typedef struct GSStatsState {
    unsigned char unused0[0x8 - 0x0];
    int receivedLength;                  /* 0x08 */
    unsigned char unusedC[0x14 - 0xC];
    GSArray *requests;                   /* 0x14 of GSStatsRequest */
    int receiveBufferSize;               /* 0x18 */
    unsigned char unused1C[0x28 - 0x1C];
    char *receiveBuffer;                 /* 0x28 */
    unsigned char unused2C[0x30 - 0x2C];
} GSStatsState;
GAMESPY_FIELD(GSStatsState, requests, 0x14);
GAMESPY_FIELD(GSStatsState, receiveBuffer, 0x28);

typedef enum GSStatsRequestType {
    rt_authcb,
    rt_datacb,
    rt_savecb,
    rt_profilecb
} GSStatsRequestType;

/* A question to the stats server that waits for its answer. */
typedef struct GSStatsRequest {
    int type;                            /* a GSStatsRequestType */
    unsigned char unused4[0x8 - 0x4];
    int profileId;                       /* 0x08 */
} GSStatsRequest;

/* ---- gt2 ------------------------------------------------------------- */

typedef enum GT2Result {
    GT2Success,
    GT2OutOfMemory,
    GT2Rejected,
    GT2NetworkError,
    GT2AddressError,
    GT2DuplicateAddress,
    GT2TimedOut,
    GT2NegotiationError
} GT2Result;

typedef enum GT2CloseReason {
    GT2LocalClose,
    GT2RemoteClose,
    GT2CommunicationError,
    GT2SocketError,
    GT2NotEnoughMemory
} GT2CloseReason;

/* What gt2GetConnectionState reports. */
typedef enum GT2ConnectionState {
    GT2Connecting,
    GT2Connected,
    GT2Closing,
    GT2Closed
} GT2ConnectionState;

/* GTI2Connection.state. */
typedef enum GTI2ConnectionState {
    GTI2AwaitingServerChallenge,
    GTI2AwaitingAcceptance,
    GTI2AwaitingClientChallenge,
    GTI2AwaitingClientResponse,
    GTI2AwaitingAcceptReject,
    GTI2Connected,
    GTI2Closing,
    GTI2Closed
} GTI2ConnectionState;

/* Types of the reliable messages. */
typedef enum GTI2MessageType {
    GTI2MsgAppReliable,
    GTI2MsgClientChallenge,
    GTI2MsgServerChallenge,
    GTI2MsgClientResponse,
    GTI2MsgAccept,
    GTI2MsgReject,
    GTI2MsgClose,
    GTI2MsgKeepAlive
} GTI2MessageType;

#define GTI2_CHALLENGE_LENGTH 32
#define GTI2_RESPONSE_LENGTH 32
/* Header of a reliable message: magic (2), type (1), two serial numbers. */
#define GTI2_RELIABLE_HEADER_LENGTH 7
#define GTI2_KEEP_ALIVE_TIME 30000       /* ms */
#define GTI2_PENDING_ACK_TIME 100        /* ms */

typedef struct GTI2Buffer {
    char *buffer;
    int size;                            /* 0x04 */
    int length;                          /* 0x08 */
} GTI2Buffer;

typedef struct GTI2Socket {
    int socket;                          /* 0x00 */
    unsigned int ip;                     /* 0x04 */
    unsigned short port;                 /* 0x08 */
    GSHashTable *connections;            /* 0x0C of GTI2Connection * */
    unsigned char unused10[0x18 - 0x10];
    int error;                           /* 0x18 */
    unsigned char unused1C[0x20 - 0x1C];
    void *connectAttemptCallback;        /* 0x20 */
    unsigned char unused24[0x30 - 0x24];
    void *unrecognizedMessageCallback;   /* 0x30 */
    unsigned char unused34[0x44 - 0x34];
    int protocolOffset;                  /* 0x44 bytes before gt2's header */
} GTI2Socket;
GAMESPY_FIELD(GTI2Socket, unrecognizedMessageCallback, 0x30);
GAMESPY_FIELD(GTI2Socket, protocolOffset, 0x44);

typedef struct GTI2Connection {
    unsigned int ip;
    unsigned short port;                 /* 0x04 */
    GTI2Socket *socket;                  /* 0x08 */
    int state;                           /* 0x0C a GTI2ConnectionState */
    int initiated;                       /* 0x10 by this side */
    unsigned char unused14[0x38 - 0x14];
    char *initialMessage;                /* 0x38 */
    unsigned char unused3C[0x40 - 0x3C];
    void *userData;                      /* 0x40 */
    GTI2Buffer incomingBuffer;           /* 0x44 */
    GTI2Buffer outgoingBuffer;           /* 0x50 */
    GSArray *incomingMessages;           /* 0x5C of GTI2IncomingMessage */
    GSArray *outgoingMessages;           /* 0x60 */
    unsigned short serialNumber;         /* 0x64 */
    unsigned char unused66[0x68 - 0x66];
    char response[GTI2_RESPONSE_LENGTH]; /* 0x68 */
    unsigned int lastSend;               /* 0x88 */
    unsigned int challengeTime;          /* 0x8C */
    int pendingAck;                      /* 0x90 */
    unsigned int pendingAckTime;         /* 0x94 */
    GSArray *sendFilters;                /* 0x98 */
    GSArray *receiveFilters;             /* 0x9C */
} GTI2Connection;
GAMESPY_FIELD(GTI2Connection, userData, 0x40);
GAMESPY_FIELD(GTI2Connection, outgoingBuffer, 0x50);
GAMESPY_FIELD(GTI2Connection, lastSend, 0x88);
GAMESPY_CHECK(sizeof(GTI2Connection) == 0xA0);

/* A reliable message that arrived before the ones it follows. */
typedef struct GTI2IncomingMessage {
    int start;                           /* in incomingBuffer */
    int length;
    int type;                            /* 0x08 */
    unsigned short serialNumber;         /* 0x0C */
} GTI2IncomingMessage;

#endif
