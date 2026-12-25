/* Network libraries of the main binary, 0x0206e270-0x02087ec8, in link order:
 *
 *   gt2              reliable UDP messages between players (Gt2Connection)
 *   natneg           NAT negotiation (NatNegotiator) and the NAT type test
 *   qr2              tells the master server about a hosted game (Qr2Record)
 *   serverbrowsing   asks the master server for games (SBServerBrowser)
 *   sake             GameSpy's data base on the web (SakeRequest)
 *   CRYPTO_RC4       stand-alone RC4
 *   SOCL / SOC       sockets on top of CPS: a command thread per direction
 *   CPS              the TCP/IP stack (CpsSocket, CpsWork), and its SSL
 *   WCM              connection to an access point (WcmWork)
 *   NNS_Fnd          linked lists and heaps (FndList, ExpHeapBlock)
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. NET_FIELD checks a field's offset, so a wrong
 * pad size fails to compile. C and C++ compatible. */
#ifndef WWDIY_NET_STACK_H
#define WWDIY_NET_STACK_H

typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

#ifndef NULL
#define NULL 0
#endif

#define NET_CAT2(a, b) a##b
#define NET_CAT(a, b) NET_CAT2(a, b)
#define NET_FIELD(type, field, offset) \
    typedef char NET_CAT(net_offset_check_, __LINE__)[ \
        ((u32)&((type *)0)->field == (offset)) ? 1 : -1]
#define NET_SIZE(type, size) \
    typedef char NET_CAT(net_size_check_, __LINE__)[ \
        (sizeof(type) == (size)) ? 1 : -1]

/* Network byte order <-> the CPU's. */
#define NET_SWAP16(v) ((u16)((u8)((s32)(v) >> 8) | (((v) << 8) & 0xFF00)))
#define NET_SWAP32(v) \
    ((((v) << 0x18) & 0xFF000000) | \
     ((((v) << 8) & 0xFF0000) | \
      ((u8)((v) >> 0x18) | (((v) >> 8) & 0xFF00))))

/* ---- gt2 --------------------------------------------------------------- */

/* Bytes before the payload of every reliable message. */
#define GTI2_HEADER_SIZE 7

/* Types of reliable messages. */
enum {
    GTI2_MSG_CLIENT_RESPONSE = 3,
    GTI2_MSG_ACCEPT = 4,
    GTI2_MSG_REJECT = 5,
    GTI2_MSG_CLOSE = 6,
    GTI2_MSG_KEEP_ALIVE = 7
};
#define GTI2_RESPONSE_SIZE 32 /* answer to the server's challenge */

typedef struct Gt2Socket {
    int socket;               /* 0x00 */
    u8 unused04[8];
    void *connections;        /* 0x0C: hash table by address */
    void *closedConnections;  /* 0x10: array */
    int closePending;         /* 0x14: close when the running callback ends */
    int hasError;             /* 0x18 */
    int callbackLevel;        /* 0x1C: callbacks running right now */
    void *connectAttemptCallback; /* 0x20 */
    u8 unused24[0x44 - 0x24];
    int messageOverhead;      /* 0x44: extra bytes in front of a message */
} Gt2Socket;
NET_FIELD(Gt2Socket, connections, 0x0C);
NET_FIELD(Gt2Socket, callbackLevel, 0x1C);
NET_FIELD(Gt2Socket, messageOverhead, 0x44);

typedef struct Gt2Connection {
    u32 ip;                   /* 0x00 */
    u16 port;                 /* 0x04 */
    u16 unused06;
    Gt2Socket *socket;        /* 0x08 */
    u8 unused0C[0x50 - 0x0C];
    u8 sendBuffer[0x50];      /* 0x50: buffer object; its end is not known */
} Gt2Connection;
NET_FIELD(Gt2Connection, socket, 0x08);
NET_FIELD(Gt2Connection, sendBuffer, 0x50);
NET_SIZE(Gt2Connection, 0xA0);

/* ---- natneg ------------------------------------------------------------ */

enum {
    NN_STATE_FINISHED = 3,    /* the callback has the result */
    NN_STATE_REPORTING = 5    /* sending the report packet */
};

enum {
    NN_RESULT_SUCCESS = 0,
    NN_RESULT_DEAD_PARTNER = 1, /* the other player never appeared */
    NN_RESULT_NO_SERVER = 2
};

#define NN_PACKET_REPORT 13
#define NN_SERVER_PORT 27901

/* One NAT negotiation in progress. */
typedef struct NatNegotiator {
    int socket;               /* 0x00 */
    int gameSocket;           /* 0x04 */
    u32 cookie;               /* 0x08: number both players share */
    u32 clientIndex;          /* 0x0C */
    int state;                /* 0x10 */
    u8 unused14[0x24 - 0x14];
    int retryCount;           /* 0x24 */
    int maxRetryCount;        /* 0x28 */
    int retryTime;            /* 0x2C */
    u8 unused30[0x3C - 0x30];
    void (*completedCallback)(); /* 0x3C: result, socket, address, userData */
    void *userData;           /* 0x40 */
    int result;               /* 0x44: NN_RESULT_* */
    int resultSocket;         /* 0x48 */
    u8 resultAddress[8];      /* 0x4C: sockaddr of the other player */
} NatNegotiator;
NET_FIELD(NatNegotiator, retryCount, 0x24);
NET_FIELD(NatNegotiator, completedCallback, 0x3C);
NET_FIELD(NatNegotiator, resultAddress, 0x4C);

/* ---- qr2 --------------------------------------------------------------- */

#define QR2_IP_VERIFY_COUNT 200

typedef struct Qr2IpVerify {
    int address;              /* 0x0: 0 when the entry is free */
    int port;                 /* 0x4 */
    u32 createTime;           /* 0x8 */
    u32 challenge;            /* 0xC */
} Qr2IpVerify;

typedef struct Qr2Record {
    int heartbeatSocket;      /* 0x00: -1 none */
    char gameName[0x40];      /* 0x04 */
    char secretKey[0x40];     /* 0x44 */
    u8 instanceKey[4];        /* 0x84: random id of this hosted game */
    u8 unused88[0x9C - 0x88];
    void (*addErrorCallback)(); /* 0x9C: error, message, userData */
    void *natNegCallback;     /* 0xA0 */
    void *clientMessageCallback; /* 0xA4 */
    void *publicAddressCallback; /* 0xA8 */
    u32 lastHeartbeat;        /* 0xAC */
    u32 lastKeepAlive;        /* 0xB0 */
    int stateChangeRequested; /* 0xB4 */
    int listedState;          /* 0xB8: > 0 heartbeats without an answer,
                               * 0 listed, -1 refused by the master server */
    int isPublic;             /* 0xBC */
    u8 unusedC0[0xCC - 0xC0];
    u8 masterAddress[8];      /* 0xCC: sockaddr of the master server */
    void *cdkeyProcess;       /* 0xD4: gets packets that start with ';' */
    u8 unusedD8[0x10C - 0xD8];
    void *userData;           /* 0x10C */
    u8 backendOptions;        /* 0x110: 0x80 asks to verify query senders */
    u8 unused111[0x118 - 0x111];
    Qr2IpVerify ipVerify[QR2_IP_VERIFY_COUNT]; /* 0x118 */
} Qr2Record;
NET_FIELD(Qr2Record, instanceKey, 0x84);
NET_FIELD(Qr2Record, addErrorCallback, 0x9C);
NET_FIELD(Qr2Record, masterAddress, 0xCC);
NET_FIELD(Qr2Record, cdkeyProcess, 0xD4);
NET_FIELD(Qr2Record, userData, 0x10C);
NET_FIELD(Qr2Record, ipVerify, 0x118);

/* Packet under construction. */
typedef struct Qr2Buffer {
    u8 data[0x578];
    int length;               /* 0x578 */
} Qr2Buffer;
NET_FIELD(Qr2Buffer, length, 0x578);

/* ---- serverbrowsing ---------------------------------------------------- */

/* SBServer.state bits: what is known and what has been asked. */
#define SB_STATE_PENDING_BASIC_QUERY 0x04
#define SB_STATE_PENDING_FULL_QUERY 0x08
#define SB_STATE_QUERY_FAILED 0x10
#define SB_STATE_PENDING_ICMP_QUERY 0x20

/* SBServer.flags bits, from the master server. */
#define SB_FLAG_HAS_PRIVATE_IP 0x02
#define SB_FLAG_HAS_KEYS 0x40
#define SB_FLAG_HAS_FULL_RULES 0x80

/* Reasons the query engine and the server list call back with. */
enum {
    SB_ENGINE_UPDATE_FAILED = 1,
    SB_ENGINE_IDLE = 2
};
enum {
    SB_LIST_SERVER_DELETED = 2,
    SB_LIST_DISCONNECTED = 4,
    SB_LIST_QUERY_ERROR = 5
};

#define SB_OPTION_LIMIT_RESULT_COUNT 128 /* query option */
#define SB_QUERY_TIMEOUT_MS 2500
#define SB_MAX_QUERY_KEYS 20

/* One game found by the server browser. Addresses and ports are in network
 * byte order. */
typedef struct SBServer {
    u32 publicIp;             /* 0x00 */
    u16 publicPort;           /* 0x04 */
    u16 unused06;
    u32 privateIp;            /* 0x08 */
    u16 privatePort;          /* 0x0C */
    u16 unused0E;
    u32 icmpIp;               /* 0x10 */
    u8 state;                 /* 0x14: SB_STATE_* */
    u8 flags;                 /* 0x15: SB_FLAG_* */
    u16 unused16;
    void *keyValues;          /* 0x18: hash table of SBKeyValuePair */
    u32 updateTime;           /* 0x1C: time of the query, then the ping */
    u32 queryChallenge;       /* 0x20 */
    struct SBServer *next;    /* 0x24 */
} SBServer;
NET_FIELD(SBServer, privateIp, 0x08);
NET_FIELD(SBServer, keyValues, 0x18);
NET_FIELD(SBServer, next, 0x24);

typedef struct SBServerFifo {
    SBServer *first;
    SBServer *last;
    int count;
} SBServerFifo;

typedef struct SBQueryEngine {
    int queryVersion;         /* 0x00 */
    int maxUpdates;           /* 0x04 */
    SBServerFifo queryList;   /* 0x08: asked, waiting for the answer */
    SBServerFifo pendingList; /* 0x14: not asked yet */
    u8 unused20[0x2C - 0x20];
    u8 serverKeys[SB_MAX_QUERY_KEYS]; /* 0x2C */
    int serverKeyCount;       /* 0x40 */
    void (*callback)();       /* 0x44: engine, reason, server, instance */
    void *instance;           /* 0x48 */
} SBQueryEngine;
NET_FIELD(SBQueryEngine, pendingList, 0x14);
NET_FIELD(SBQueryEngine, serverKeys, 0x2C);
NET_FIELD(SBQueryEngine, callback, 0x44);
NET_SIZE(SBQueryEngine, 0x4C);

typedef struct SBServerList {
    int state;                /* 0x000 */
    void *servers;            /* 0x004: array of SBServer * */
    void *keyList;            /* 0x008: array of the keys servers report */
    u8 unused00C[0x7C - 0x0C];
    char *inBuffer;           /* 0x07C */
    int inBufferLength;       /* 0x080 */
    u8 unused084[0x488 - 0x84];
    void (*callback)();       /* 0x488: list, reason, server, instance */
    u8 unused48C[0x494 - 0x48C];
    void *instance;           /* 0x494 */
    u8 unused498[0x6A4 - 0x498];
    u32 myPublicIp;           /* 0x6A4: as the master server sees it */
    u8 unused6A8[0x6B0 - 0x6A8];
    const char *lastError;    /* 0x6B0 */
    u8 unused6B4[0x7D8 - 0x6B4];
    SBServer *deadList;       /* 0x7D8: removed servers, freed later */
} SBServerList;
NET_FIELD(SBServerList, inBuffer, 0x7C);
NET_FIELD(SBServerList, callback, 0x488);
NET_FIELD(SBServerList, instance, 0x494);
NET_FIELD(SBServerList, myPublicIp, 0x6A4);
NET_FIELD(SBServerList, lastError, 0x6B0);
NET_FIELD(SBServerList, deadList, 0x7D8);

typedef struct SBServerBrowser {
    SBQueryEngine engine;     /* 0x00 */
    SBServerList list;        /* 0x4C */
} SBServerBrowser;
NET_FIELD(SBServerBrowser, list, 0x4C);

typedef struct SBKeyValuePair {
    char *key;
    char *value;
} SBKeyValuePair;

/* String shared by reference count. */
typedef struct SBRefString {
    char *text;
    int refCount;
} SBRefString;

typedef struct SBGlobals {
    int unused0;
    void *refStringTable;     /* 0x4: hash table of SBRefString */
    SBServer *nullServer;     /* 0x8: stands for "no server" */
} SBGlobals;

/* ---- sake -------------------------------------------------------------- */

/* Results of the input checks before a request is sent. */
enum {
    SAKE_START_SUCCESS = 0,
    SAKE_START_BAD_TABLE_ID = 4,
    SAKE_START_BAD_FIELDS = 5,
    SAKE_START_BAD_NUM_FIELDS = 6,
    SAKE_START_BAD_OFFSET = 10,
    SAKE_START_BAD_MAX = 11,
    SAKE_START_BAD_RECORD_IDS = 12,
    SAKE_START_BAD_NUM_RECORD_IDS = 13
};

/* Results of a finished request. */
enum {
    SAKE_RESULT_SUCCESS,
    SAKE_RESULT_SECRET_KEY_INVALID,
    SAKE_RESULT_SERVICE_DISABLED,
    SAKE_RESULT_CONNECTION_TIMEOUT,
    SAKE_RESULT_CONNECTION_ERROR,
    SAKE_RESULT_MALFORMED_RESPONSE,
    SAKE_RESULT_OUT_OF_MEMORY,
    SAKE_RESULT_DATABASE_UNAVAILABLE,
    SAKE_RESULT_LOGIN_TICKET_INVALID,
    SAKE_RESULT_LOGIN_TICKET_EXPIRED,
    SAKE_RESULT_TABLE_NOT_FOUND,
    SAKE_RESULT_RECORD_NOT_FOUND,
    SAKE_RESULT_FIELD_NOT_FOUND,
    SAKE_RESULT_FIELD_TYPE_INVALID,
    SAKE_RESULT_NO_PERMISSION,
    SAKE_RESULT_RECORD_LIMIT_REACHED,
    SAKE_RESULT_ALREADY_RATED,
    SAKE_RESULT_NOT_RATEABLE,
    SAKE_RESULT_NOT_OWNED,
    SAKE_RESULT_FILTER_INVALID,
    SAKE_RESULT_SORT_INVALID,
    SAKE_RESULT_TARGET_FILTER_INVALID,
    SAKE_RESULT_UNKNOWN_ERROR
};

enum {
    SAKE_REQUEST_CREATE_RECORD,
    SAKE_REQUEST_UPDATE_RECORD,
    SAKE_REQUEST_DELETE_RECORD,
    SAKE_REQUEST_SEARCH_FOR_RECORDS,
    SAKE_REQUEST_GET_MY_RECORDS,
    SAKE_REQUEST_GET_SPECIFIC_RECORDS
};

#define SAKE_FILE_RESULT_UNKNOWN_ERROR 7
#define SAKE_MAX_URL_SIZE 0x80

typedef struct SakeState {
    int isGameAuthenticated;  /* 0x00 */
    char gameName[0x10];      /* 0x04 */
    int gameId;               /* 0x14 */
    char secretKey[0xC];      /* 0x18 */
    int isProfileAuthenticated; /* 0x24 */
    int profileId;            /* 0x28 */
    u8 unused2C[0x48 - 0x2C];
    int startRequestResult;   /* 0x48: SAKE_START_* */
} SakeState;
NET_FIELD(SakeState, gameId, 0x14);
NET_FIELD(SakeState, isProfileAuthenticated, 0x24);
NET_FIELD(SakeState, startRequestResult, 0x48);

/* SakeField.type; the two kinds whose value is allocated memory. */
enum {
    SAKE_FIELD_UNICODE_STRING = 5,
    SAKE_FIELD_BINARY_DATA = 8
};

/* Named, typed value of a record. */
typedef struct SakeField {
    char *name;               /* 0x0 */
    int type;                 /* 0x4 */
    void *value;              /* 0x8: the number, or a pointer to the data */
    int length;               /* 0xC */
} SakeField;
NET_SIZE(SakeField, 0x10);

typedef struct SakeCreateRecordInput {
    char *tableId;
    SakeField *fields;
    int fieldCount;
} SakeCreateRecordInput;

typedef struct SakeUpdateRecordInput {
    char *tableId;
    int recordId;
    SakeField *fields;
    int fieldCount;
} SakeUpdateRecordInput;

typedef struct SakeDeleteRecordInput {
    char *tableId;
    int recordId;
} SakeDeleteRecordInput;

typedef struct SakeSearchForRecordsInput {
    char *tableId;            /* 0x00 */
    char **fieldNames;        /* 0x04 */
    int fieldCount;           /* 0x08 */
    char *filter;             /* 0x0C */
    char *sort;               /* 0x10 */
    int offset;               /* 0x14 */
    int maxRecords;           /* 0x18 */
    char *targetRecordFilter; /* 0x1C */
    int surroundingRecordCount; /* 0x20 */
    int *ownerIds;            /* 0x24 */
    int ownerIdCount;         /* 0x28 */
    int cacheFlag;            /* 0x2C */
} SakeSearchForRecordsInput;
NET_FIELD(SakeSearchForRecordsInput, cacheFlag, 0x2C);

typedef struct SakeGetMyRecordsInput {
    char *tableId;
    char **fieldNames;
    int fieldCount;
} SakeGetMyRecordsInput;

typedef struct SakeGetSpecificRecordsInput {
    char *tableId;            /* 0x00 */
    int *recordIds;           /* 0x04 */
    int recordIdCount;        /* 0x08 */
    char **fieldNames;        /* 0x0C */
    int fieldCount;           /* 0x10 */
} SakeGetSpecificRecordsInput;

typedef struct SakeGetRandomRecordInput {
    char *tableId;
    char **fieldNames;
    int fieldCount;
    char *filter;
} SakeGetRandomRecordInput;

typedef struct SakeCreateRecordOutput {
    int recordId;
} SakeCreateRecordOutput;

/* Output of the requests that read several records. */
typedef struct SakeRecordsOutput {
    int recordCount;
    SakeField **records;
} SakeRecordsOutput;

typedef struct SakeRandomRecordOutput {
    SakeField *record;
} SakeRandomRecordOutput;

/* What differs between the kinds of request. */
typedef struct SakeRequestInfo {
    int outputSize;           /* 0x00 */
    const char *functionName; /* 0x04: XML tag of the call */
    const char *soapAction;   /* 0x08 */
    const char *responseTag;  /* 0x0C */
    const char *resultTag;    /* 0x10 */
    void *validateInput;      /* 0x14 */
    void *fillSoapRequest;    /* 0x18 */
    void *processSoapResponse; /* 0x1C */
    void *freeData;           /* 0x20 */
} SakeRequestInfo;

typedef struct SakeRequest {
    SakeState *sake;          /* 0x00 */
    int type;                 /* 0x04: SAKE_REQUEST_* */
    void *input;              /* 0x08 */
    void *output;             /* 0x0C */
    void *callback;           /* 0x10 */
    void *userData;           /* 0x14 */
    void *soapRequest;        /* 0x18: XML writer */
    void *soapResponse;       /* 0x1C: XML reader */
    SakeRequestInfo *info;    /* 0x20 */
} SakeRequest;
NET_FIELD(SakeRequest, info, 0x20);

/* ---- CPS --------------------------------------------------------------- */

/* CpsSocket.state: the TCP states, and two for sockets without TCP. */
enum {
    CPS_STATE_CLOSED,
    CPS_STATE_LISTEN,
    CPS_STATE_SYN_SENT,
    CPS_STATE_SYN_RECEIVED,
    CPS_STATE_ESTABLISHED,
    CPS_STATE_CLOSE_WAIT,
    CPS_STATE_LAST_ACK,
    CPS_STATE_FIN_WAIT1,
    CPS_STATE_FIN_WAIT2,
    CPS_STATE_CLOSING,
    CPS_STATE_DATAGRAM,
    CPS_STATE_PING
};

/* TCP header flags. */
#define TCP_FIN 0x01
#define TCP_ACK 0x10

#define DNS_PORT 53
#define DHCP_SERVER_PORT 67
#define DHCP_CLIENT_PORT 68
#define DHCP_TRY_COUNT 4
#define BROADCAST_IP (-1)
#define LOOPBACK_IP 0x7F000001

struct SslConnection;

typedef struct CpsSocket {
    void *thread;             /* 0x00: the thread that uses the socket */
    u32 blockType;            /* 0x04: what it sleeps for, 0 nothing */
    u8 state;                 /* 0x08: CPS_STATE_* */
    u8 useSsl;                /* 0x09 */
    u16 localPort;            /* 0x0A */
    struct SslConnection *ssl; /* 0x0C */
    u8 unused10[0x38 - 0x10];
    void *udpReadCallback;    /* 0x38 */
    u8 unused3C[0x44 - 0x3C];
    int receivedLength;       /* 0x44: bytes waiting in the receive buffer */
    u8 unused48[0x5C - 0x48];
    u8 *outBuffer;            /* 0x5C: bytes kept back for the next write */
    u32 outLength;            /* 0x60 */
} CpsSocket;
NET_FIELD(CpsSocket, state, 0x08);
NET_FIELD(CpsSocket, udpReadCallback, 0x38);
NET_FIELD(CpsSocket, receivedLength, 0x44);
NET_FIELD(CpsSocket, outBuffer, 0x5C);
NET_FIELD(CpsSocket, outLength, 0x60);

/* The parts of OSThread and OSi_ThreadInfo that CPS uses: each thread has
 * one current socket, which the CPS calls work on. */
typedef struct NetThread {
    u8 unused00[0xA4];
    CpsSocket *socket;        /* 0xA4 */
} NetThread;
NET_FIELD(NetThread, socket, 0xA4);

typedef struct NetThreadInfo {
    int unused0;
    NetThread *current;       /* 0x4 */
} NetThreadInfo;

typedef struct CpsConfig {
    u32 mode;                 /* 0x00 */
    u32 alloc;                /* 0x04: function */
    u32 free;                 /* 0x08: function */
    u32 dhcpCallback;         /* 0x0C: function, may be 0 */
    u32 linkIsOn;             /* 0x10: function, may be 0 */
    u32 randomSeedLow;        /* 0x14 */
    u32 randomSeedHigh;       /* 0x18 */
    u32 lanBuffer;            /* 0x1C */
    u32 lanBufferLength;      /* 0x20 */
    u32 maxSegmentSize;       /* 0x24: 0 for the default */
    u32 requestedIp;          /* 0x28 */
    u32 yieldWait;            /* 0x2C */
} CpsConfig;

#define CPS_DEFAULT_SEGMENT_SIZE 0x5B4

typedef struct CpsWork {
    s8 sendFailed;            /* 0x00 */
    u8 ipCollision;           /* 0x01: another device has this address, probably */
    u16 maxSegmentSize;       /* 0x02 */
    u8 unused04[4];
    u16 nextLocalPort;        /* 0x08 */
    u8 unused0A[0x10 - 0x0A];
    u32 mode;                 /* 0x10 */
    u32 alloc;                /* 0x14: function */
    u32 dhcpCallback;         /* 0x18: function */
    int netMask;              /* 0x1C */
    int dhcpServerIp;         /* 0x20 */
    int yieldWait;            /* 0x24: ms to sleep when idle, 0 only yields */
    /* Positions in the ring of received packets at lanBuffer: put_in_buffer
     * writes at one, receive_packet reads at the other. */
    u32 lanWritePosition;     /* 0x28 */
    int gatewayIp;            /* 0x2C */
    u32 lanReadPosition;      /* 0x30 */
    u32 requestedIp;          /* 0x34 */
    u32 leaseRetryTime;       /* 0x38: seconds */
    void *scavengerCallback;  /* 0x3C */
    u32 free;                 /* 0x40: function */
    int stopRequested;        /* 0x44 */
    u32 linkIsOn;             /* 0x48: function */
    u32 leaseTime;            /* 0x4C: seconds */
    int myIp;                 /* 0x50 */
    void *idleThread;         /* 0x54: woken when a packet comes in */
    u32 lanBuffer;            /* 0x58: ring of received packets */
    u32 lanBufferLength;      /* 0x5C */
    int dnsIp[2];             /* 0x60 */
    u32 randomState[2];       /* 0x68: 64-bit linear congruential generator */
    u32 randomFactor[2];      /* 0x70 */
    u32 randomAdd[2];         /* 0x78 */
} CpsWork;
NET_FIELD(CpsWork, mode, 0x10);
NET_FIELD(CpsWork, netMask, 0x1C);
NET_FIELD(CpsWork, gatewayIp, 0x2C);
NET_FIELD(CpsWork, leaseRetryTime, 0x38);
NET_FIELD(CpsWork, stopRequested, 0x44);
NET_FIELD(CpsWork, myIp, 0x50);
NET_FIELD(CpsWork, lanBuffer, 0x58);
NET_FIELD(CpsWork, randomState, 0x68);

/* ---- SSL --------------------------------------------------------------- */

#define SSL_HEADER_SIZE 5
#define SSL_MAX_WRITE 0xB4F           /* application data in one record */
#define SSL_MAX_RECORD 0x4805
#define SSL_SESSION_CACHE_COUNT 4

/* Record types, first byte of a record. */
enum {
    SSL_RECORD_CHANGE_CIPHER_SPEC = 0x14,
    SSL_RECORD_ALERT = 0x15,
    SSL_RECORD_HANDSHAKE = 0x16,
    SSL_RECORD_APPLICATION_DATA = 0x17
};

/* Handshake message types. */
enum {
    SSL_MSG_CLIENT_HELLO = 1,
    SSL_MSG_SERVER_HELLO = 2,
    SSL_MSG_CERTIFICATE = 0xB,
    SSL_MSG_CERTIFICATE_REQUEST = 0xD,
    SSL_MSG_SERVER_HELLO_DONE = 0xE,
    SSL_MSG_CLIENT_KEY_EXCHANGE = 0x10,
    SSL_MSG_FINISHED = 0x14
};

/* SslConnection.state, by what arrived last. */
enum {
    SSL_STATE_START = 0,
    SSL_STATE_SERVER_HELLO = 2,
    SSL_STATE_SERVER_HELLO_DONE = 4,
    SSL_STATE_CLIENT_KEY_EXCHANGE = 5,
    SSL_STATE_FINISHED = 6,
    SSL_STATE_CHANGE_CIPHER_SPEC = 7,
    SSL_STATE_CONNECTED = 8,
    SSL_STATE_ERROR = 9
};

typedef struct Md5Context {
    u32 state[4];             /* 0x00 */
    u32 bitCount[2];          /* 0x10: low word first */
    u8 block[0x40];           /* 0x18 */
} Md5Context;
NET_SIZE(Md5Context, 0x58);

typedef struct Sha1Context {
    u32 state[5];             /* 0x00 */
    u32 bitCount[2];          /* 0x14: high word first */
    u8 block[0x40];           /* 0x1C */
} Sha1Context;
NET_SIZE(Sha1Context, 0x5C);

typedef struct Rc4Context {
    u8 x;
    u8 y;
    u8 table[256];            /* 0x02 */
    u16 unused102;
} Rc4Context;
NET_SIZE(Rc4Context, 0x104);

/* RC4 state of the stand-alone CRYPTO_RC4 functions. */
typedef struct CryptoRc4Context {
    u8 x;
    u8 y;
    u8 unused2[2];
    u8 table[256];            /* 0x04 */
} CryptoRc4Context;

/* Session kept so that a later connection can skip the key exchange. */
typedef struct SslSession {
    u8 sessionId[0x20];       /* 0x00 */
    u8 masterSecret[0x30];    /* 0x20 */
    u32 when;                 /* 0x50 */
    s32 ip;                   /* 0x54: 0 for sessions of the server side */
    u16 port;                 /* 0x58: same */
    u8 valid;                 /* 0x5A */
    u8 unused5B;
} SslSession;
NET_FIELD(SslSession, valid, 0x5A);
NET_SIZE(SslSession, 0x5C);

typedef struct SslConnection {
    u8 masterSecret[0x30];    /* 0x000: first holds the premaster secret */
    u8 sessionCached;         /* 0x030 */
    u8 reuseSession;          /* 0x031 */
    u16 method;               /* 0x032: cipher suite */
    u8 clientRandom[0x20];    /* 0x034 */
    u8 serverRandom[0x20];    /* 0x054 */
    u8 sessionId[0x20];       /* 0x074 */
    u8 unused094[0x1D4 - 0x94];
    void *receiveMac;         /* 0x1D4: NULL until the keys are made */
    u8 unused1D8[0x1E0 - 0x1D8];
    Rc4Context receiveCipher; /* 0x1E0 */
    u8 receiveSequence[8];    /* 0x2E4 */
    Sha1Context sha1;         /* 0x2EC: hash of all handshake messages */
    Sha1Context sha1Copy;     /* 0x348 */
    Md5Context md5;           /* 0x3A4: the same with MD5 */
    Md5Context md5Copy;       /* 0x3FC */
    u8 isServer;              /* 0x454 */
    u8 state;                 /* 0x455: SSL_STATE_* */
    u8 recordReady;           /* 0x456: the record is decrypted */
    u8 unused457[0x494 - 0x457];
    u8 modulus[0x100];        /* 0x494: RSA key of the server */
    s32 modulusLength;        /* 0x594 */
    u8 exponent[8];           /* 0x598 */
    s32 exponentLength;       /* 0x5A0 */
    u8 unused5A4[0x5AC - 0x5A4];
    u8 certificateRequested;  /* 0x5AC: the server wants our certificate */
    u8 unused5AD[0x81C - 0x5AD];
    void *privateKey;         /* 0x81C: server side only, probably */
    u8 unused820[4];
    u8 *record;               /* 0x824: application data not read yet */
    s32 recordEnd;            /* 0x828 */
    s32 recordPosition;       /* 0x82C */
} SslConnection;
NET_FIELD(SslConnection, sessionId, 0x74);
NET_FIELD(SslConnection, receiveMac, 0x1D4);
NET_FIELD(SslConnection, receiveCipher, 0x1E0);
NET_FIELD(SslConnection, receiveSequence, 0x2E4);
NET_FIELD(SslConnection, sha1, 0x2EC);
NET_FIELD(SslConnection, md5, 0x3A4);
NET_FIELD(SslConnection, isServer, 0x454);
NET_FIELD(SslConnection, modulus, 0x494);
NET_FIELD(SslConnection, exponentLength, 0x5A0);
NET_FIELD(SslConnection, certificateRequested, 0x5AC);
NET_FIELD(SslConnection, privateKey, 0x81C);
NET_FIELD(SslConnection, record, 0x824);

typedef struct SslPriorities {
    int unused0;
    u32 handshake;            /* 0x4: thread priority of the key arithmetic */
} SslPriorities;

/* Thread priorities are 0-31; 32 and up mean "leave it alone". */
#define OS_PRIORITY_COUNT 32

/* ---- SOCL / SOC -------------------------------------------------------- */

/* Error codes. */
enum {
    SOC_ERROR_IN_PROGRESS = -26,
    SOC_ERROR_NET_RESET = -39
};

/* SoclSocket.mode */
enum {
    SOCL_MODE_TCP = 0,
    SOCL_MODE_UDP = 1,
    SOCL_MODE_UDP_SEND = 2,
    SOCL_MODE_ICMP = 3,
    SOCL_MODE_SSL = 4
};

/* SoclSocket.state bits */
#define SOCL_STATE_CONNECTING 0x02
#define SOCL_STATE_CONNECTED 0x04
#define SOCL_STATE_WAIT_RELEASE 0x20

struct SoclCommandPipe;

typedef struct SoclSocket {
    CpsSocket cps;            /* 0x00 */
    struct SoclCommandPipe *receivePipe; /* 0x64 */
    struct SoclCommandPipe *sendPipe; /* 0x68 */
    volatile s32 result;      /* 0x6C: of the last command */
    s16 state;                /* 0x70: SOCL_STATE_* */
    s8 isBlocking;            /* 0x72 */
    s8 mode;                  /* 0x73: SOCL_MODE_* */
    u8 unused74[0x7C - 0x74];
    struct SoclSocket *next;  /* 0x7C */
} SoclSocket;
NET_FIELD(SoclSocket, receivePipe, 0x64);
NET_FIELD(SoclSocket, state, 0x70);
NET_FIELD(SoclSocket, mode, 0x73);
NET_FIELD(SoclSocket, next, 0x7C);

/* Size and priority of a command thread. */
typedef struct SoclPipeParam {
    u16 stackSize;            /* 0x0 */
    u8 priority;              /* 0x2 */
    u8 queueLength;           /* 0x3 */
} SoclPipeParam;

/* Thread that runs the commands for one direction of a socket. */
typedef struct SoclCommandPipe {
    u8 queue[0x20];           /* 0x00: OSMessageQueue */
    u8 thread[0xC0];          /* 0x20: OSThread */
    u8 inUse[0x18];           /* 0xE0: OSMutex */
    s32 consumed;             /* 0xF8: bytes read but not given back yet */
} SoclCommandPipe;
NET_FIELD(SoclCommandPipe, thread, 0x20);
NET_FIELD(SoclCommandPipe, inUse, 0xE0);
NET_FIELD(SoclCommandPipe, consumed, 0xF8);

/* Work order for a command pipe. */
typedef struct SoclCommand {
    s32 (*callback)(struct SoclCommand *command); /* 0x00 */
    SoclSocket *socket;       /* 0x04: gets the result, may be NULL */
    void *replyQueue;         /* 0x08: gets it too, may be NULL */
} SoclCommand;

/* Two pieces of data to send, as a write command holds them. */
typedef struct SoclWriteCommand {
    SoclCommand command;      /* 0x00 */
    u8 unused0C[4];
    int data1;                /* 0x10 */
    s32 length1;              /* 0x14 */
    int data2;                /* 0x18 */
    s32 length2;              /* 0x1C */
} SoclWriteCommand;
NET_FIELD(SoclWriteCommand, data1, 0x10);

/* Buffer description: CPSSocBuf. */
typedef struct SoclBuffer {
    u32 size;
    int data;
} SoclBuffer;

typedef struct SoclConfig {
    int useDhcp;              /* 0x00 */
    int hostIp;               /* 0x04 */
    int netMask;              /* 0x08 */
    int gatewayIp;            /* 0x0C */
    int dnsIp[2];             /* 0x10 */
    void *alloc;              /* 0x18 */
    void *free;               /* 0x1C */
    int commandPacketCount;   /* 0x20 */
    u8 unused24[0x30 - 0x24];
    int maxSegmentSize;       /* 0x30 */
    int receiveWindow;        /* 0x34 */
} SoclConfig;
NET_FIELD(SoclConfig, commandPacketCount, 0x20);
NET_FIELD(SoclConfig, maxSegmentSize, 0x30);

/* Bits of the DHCP state. */
#define SOCL_DHCP_STARTED 1
#define SOCL_DHCP_DONE 2

typedef struct SoclGlobals {
    int unused0;
    int hostIp;               /* 0x4 */
    int dhcpState;            /* 0x8: SOCL_DHCP_* */
    int udpSendSocket;        /* 0xC */
} SoclGlobals;

/* Argument of SOC_Startup; addresses in network byte order. */
typedef struct SocConfig {
    u16 vendor;               /* 0x00 */
    u16 version;              /* 0x02 */
    void *alloc;              /* 0x04 */
    void *free;               /* 0x08 */
    int flag;                 /* 0x0C: 1 takes the address from DHCP */
    u32 hostIp;               /* 0x10 */
    u32 netMask;              /* 0x14 */
    u32 gatewayIp;            /* 0x18 */
    u32 dnsIp1;               /* 0x1C */
    u32 dnsIp2;               /* 0x20 */
    u8 unused24[0x2C - 0x24];
    int maxSegmentSize;       /* 0x2C */
    int receiveWindow;        /* 0x30 */
} SocConfig;
NET_FIELD(SocConfig, maxSegmentSize, 0x2C);

typedef struct SocWork {
    u32 unused00;
    void *userFree;           /* 0x04 */
    u32 unused08;
    void *userAlloc;          /* 0x0C */
    u8 unused10[0x40 - 0x10];
    SoclConfig config;        /* 0x40 */
} SocWork;
NET_FIELD(SocWork, config, 0x40);

typedef struct SocAddress {
    u8 length;
    u8 family;
    u16 port;                 /* 0x2 */
    u32 ip;                   /* 0x4 */
} SocAddress;

#define SOC_TYPE_STREAM 1

/* ---- WCM --------------------------------------------------------------- */

enum {
    WCM_PHASE_WAITING = 1,
    WCM_PHASE_CONNECTED = 9
};

enum {
    WCM_RESULT_OK = 0,
    WCM_RESULT_FAILED = 1,
    WCM_RESULT_NO_MEMORY = 6
};

#define WCM_WORK_SIZE 0x2300
#define WCM_DEFAULT_OPTION 0xAAA082

/* An access point found by the scan. */
typedef struct WcmAccessPoint {
    u8 state;                 /* 0x00 */
    u8 unused01;
    u16 linkLevel;            /* 0x02 */
    u32 index;                /* 0x04 */
    struct WcmAccessPoint *previous; /* 0x08 */
    struct WcmAccessPoint *next; /* 0x0C: older ones first */
    u8 description[4];        /* 0x10: WMBssDesc starts here */
    u8 bssid[6];              /* 0x14: part of the description */
} WcmAccessPoint;
NET_FIELD(WcmAccessPoint, next, 0x0C);
NET_FIELD(WcmAccessPoint, bssid, 0x14);

typedef struct WcmAccessPointList {
    u32 count;
    WcmAccessPoint *head;     /* 0x4 */
    WcmAccessPoint *tail;
} WcmAccessPointList;
NET_SIZE(WcmAccessPointList, 0xC);

typedef struct WcmWork {
    u8 unused0000[0xF00];
    u8 sendBuffer[0x2144 - 0xF00]; /* 0x0F00 */
    u8 apMacAddress[0x2260 - 0x2144]; /* 0x2144: the access point in use */
    int phase;                /* 0x2260: WCM_PHASE_* */
    u32 option;               /* 0x2264 */
    s16 maxScanTime;          /* 0x2268 */
    s8 apListLock;            /* 0x226A */
    u8 resetting;             /* 0x226B */
    u8 unused226C[4];
    WcmAccessPointList *apList; /* 0x2270: buffer the caller gave */
    u32 apListSize;           /* 0x2274 */
    u8 unused2278[8];
    s16 notifyId;             /* 0x2280 */
    s16 authId;               /* 0x2282 */
    u8 unused2284[0x22CC - 0x2284];
    u8 keepAliveAlarm[0x2C];  /* 0x22CC: OSAlarm */
    s16 connectFailStatus;    /* 0x22F8 */
} WcmWork;
NET_FIELD(WcmWork, sendBuffer, 0xF00);
NET_FIELD(WcmWork, apMacAddress, 0x2144);
NET_FIELD(WcmWork, phase, 0x2260);
NET_FIELD(WcmWork, option, 0x2264);
NET_FIELD(WcmWork, resetting, 0x226B);
NET_FIELD(WcmWork, apList, 0x2270);
NET_FIELD(WcmWork, notifyId, 0x2280);
NET_FIELD(WcmWork, keepAliveAlarm, 0x22CC);
NET_FIELD(WcmWork, connectFailStatus, 0x22F8);

/* ---- NNS_Fnd ----------------------------------------------------------- */

/* Link placed somewhere inside each object of a list. */
typedef struct FndLink {
    void *previous;
    void *next;
} FndLink;

typedef struct FndList {
    void *head;               /* 0x0 */
    void *tail;               /* 0x4 */
    u16 count;                /* 0x8 */
    u16 linkOffset;           /* 0xA: where FndLink is in an object */
} FndList;
NET_FIELD(FndList, linkOffset, 0xA);

#define FND_LINK(list, object) \
    ((FndLink *)((u32)(object) + (list)->linkOffset))

/* Header in front of each block of an expanded heap. */
typedef struct ExpHeapBlock {
    u16 signature;            /* 0x0 */
    u16 attribute;            /* 0x2 */
    u32 size;                 /* 0x4 */
    struct ExpHeapBlock *previous; /* 0x8 */
    struct ExpHeapBlock *next; /* 0xC */
} ExpHeapBlock;
NET_SIZE(ExpHeapBlock, 0x10);

typedef struct ExpHeapBlockList {
    ExpHeapBlock *head;
    ExpHeapBlock *tail;
} ExpHeapBlockList;

typedef struct ExpHeapRegion {
    ExpHeapBlock *start;
    u32 end;
} ExpHeapRegion;

#define FRAME_HEAP_SIGNATURE 0x46524D48 /* "FRMH" */

typedef struct FrameHeap {
    u8 unused00[0x18];
    u32 heapStart;            /* 0x18 */
    u32 heapEnd;              /* 0x1C */
    u8 unused20[4];
    u32 freeStart;            /* 0x24 */
    u32 freeEnd;              /* 0x28 */
    u32 savedStates;          /* 0x2C */
} FrameHeap;
NET_FIELD(FrameHeap, heapStart, 0x18);
NET_FIELD(FrameHeap, freeStart, 0x24);
NET_SIZE(FrameHeap, 0x30);

#endif
