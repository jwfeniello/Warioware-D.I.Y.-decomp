/* Work structures of the core of Nintendo's Wi-Fi library (DWC) in ov030,
 * 0x0220c300-0x02229cf4: auto-connect, access point scan, authentication,
 * HTTP client, friends and matchmaking, AOSS / AtermStation setup.
 *
 * Only the fields that the decompiled code uses are listed; the names
 * follow the library's published function names and what the code does with
 * each field. C and C++ compatible. */
#ifndef WWDIY_DWC_CORE_H
#define WWDIY_DWC_CORE_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;

#ifndef NULL
#define NULL 0
#endif

#define DWC_CORE_CAT2(a, b) a##b
#define DWC_CORE_CAT(a, b) DWC_CORE_CAT2(a, b)
#define DWC_CORE_SIZE(type, size) \
    typedef char DWC_CORE_CAT(dwc_core_size_check_, __LINE__)[sizeof(type) == (size) ? 1 : -1]
#define DWC_CORE_FIELD(type, field, offset) \
    typedef char DWC_CORE_CAT(dwc_core_field_check_, __LINE__)[ \
        (u32)&((type *)0)->field == (offset) ? 1 : -1]

/* OS_GetTick counts a 64th of the 33.5 MHz bus clock. */
#define DWC_TICKS_PER_MS 0x82ea      /* bus clock / 1000; used as (ticks << 6) / this */
#define DWC_TICKS_PER_SEC 0x1ff6210  /* bus clock */

/* ---- Errors (dwc_error) ---- */

enum {                         /* DwcError.error */
    DWC_ERROR_NONE = 0,
    DWC_ERROR_DS_MEMORY_ANY = 1,
    DWC_ERROR_AUTH_ANY = 2,
    DWC_ERROR_AUTH_OUT_OF_SERVICE = 3,
    DWC_ERROR_AUTH_STOP_SERVICE = 4,
    DWC_ERROR_AC_ANY = 5,
    DWC_ERROR_NETWORK = 6,
    DWC_ERROR_GHTTP_ANY = 7,
    DWC_ERROR_DISCONNECTED = 8,
    DWC_ERROR_FATAL = 9,
    DWC_ERROR_FRIENDS_SHORTAGE = 10,
    DWC_ERROR_NOT_FRIEND_SERVER = 11,
    DWC_ERROR_MO_SC_CONNECT_BLOCK = 12,
    DWC_ERROR_SERVER_FULL = 13,
    DWC_ERROR_ND_ANY = 14,
    DWC_ERROR_ND_HTTP = 15,
    DWC_ERROR_SVL_ANY = 16,
    DWC_ERROR_SVL_HTTP = 17,
    DWC_ERROR_PROF_ANY = 18,
    DWC_ERROR_PROF_HTTP = 19
};

typedef struct DwcError {
    s32 error;
    s32 code;                  /* the negative number shown to the player */
} DwcError;

/* ---- Auto-connect (AC): finds an access point and joins it ---- */

/* The blocks of memory of auto-connect, as DWCi_AC_GetMemPtr takes them. */
enum {
    AC_MEM_CONTROL = 0x01,
    AC_MEM_WCM = 0x02,         /* the wireless manager's work */
    AC_MEM_SOC_CONFIG = 0x04,
    AC_MEM_NETCHECK = 0x08,    /* parameters of the connection test */
    AC_MEM_SEARCH = 0x10
};

/* AcControl.phase */
enum {
    AC_PHASE_NULL = 0,
    AC_PHASE_START = 1,
    AC_PHASE_SEARCH_START = 2,
    AC_PHASE_SEARCH_AROUND = 3,         /* any access point, channel by channel */
    AC_PHASE_SEARCH_DIFFER_CHANNEL = 4, /* those heard on another channel than their own */
    AC_PHASE_SEARCH_STEALTH = 5,        /* those that hide their SSID, by name */
    AC_PHASE_SEARCH_END = 6,
    AC_PHASE_CONNECT_START = 7,
    AC_PHASE_CONNECT = 8,
    AC_PHASE_CONNECT_RETRY = 9,
    AC_PHASE_TEST_START = 10,
    AC_PHASE_TEST_RETRY = 11,
    AC_PHASE_TEST_ADDRESS = 12,
    AC_PHASE_TEST_CREATE = 13,
    AC_PHASE_TEST_PROCESS = 14,
    AC_PHASE_TEST_END = 15,
    AC_PHASE_COMPLETE = 16,
    AC_PHASE_ERROR = 17,
    AC_PHASE_FAILED = 18
};

/* AcControl.error */
enum {
    AC_ERROR_WCM = 0,
    AC_ERROR_WCM_START = 1,
    AC_ERROR_SOC_START = 2,
    AC_ERROR_NETCHECK_CREATE = 3,
    AC_ERROR_IRREGULAR = 4,
    AC_ERROR_NO_AP = 5,
    AC_ERROR_NO_INET = 6
};

/* Which access point a target or candidate is (AcTarget.type). */
enum {
    AC_TARGET_USER1 = 0,       /* the three settings of the DS */
    AC_TARGET_USER2 = 1,
    AC_TARGET_USER3 = 2,
    AC_TARGET_USER1_AOSS = 3,  /* their second SSID, stored by AOSS */
    AC_TARGET_USER2_AOSS = 4,
    AC_TARGET_USER3_AOSS = 5,
    AC_TARGET_NWCUSBAP = 6,    /* the Nintendo Wi-Fi USB Connector */
    AC_TARGET_NDWCSHAP = 7,    /* a shop's access point */
    AC_TARGET_FREESPOT = 8,
    AC_TARGET_WAYPORT = 9,
    AC_TARGET_NINTENDOWFC = 10
};

/* AcSearchWork.mode: search for everything or for one kind only. */
enum {
    AC_MODE_ALL = 0,
    AC_MODE_USER1 = 1,         /* 1-3: one of the DS's settings */
    AC_MODE_NWCUSBAP = 4,
    AC_MODE_NDWCSHAP = 5,
    AC_MODE_FREESPOT = 6,
    AC_MODE_WAYPORT = 7,
    AC_MODE_NINTENDOWFC = 8
};

typedef void *(*AcAlloc)(u32 block, s32 size);
typedef void (*AcFree)(u32 block, void *memory, s32 size);

typedef struct AcConfig {      /* argument of DWC_AC_Create */
    AcAlloc alloc;
    AcFree release;
    u8 dmaNo;
    u8 powerMode;
    u8 mode;
    u8 skipConnectionTest;
} AcConfig;

typedef struct AcControl {     /* AC_MEM_CONTROL */
    AcAlloc alloc;
    AcFree release;
    u8 allocated;              /* 0x08 AC_MEM_* bits */
    u8 phase;
    u8 phaseAtError;
    u8 foundAny;               /* 0x0B a beacon was received */
    s32 error;                 /* 0x0C */
    s32 testError;             /* 0x10 return code of the connection test */
    u8 endState;               /* 0x14 how the last connection try ended */
    u8 endType;                /* 0x15 */
    u8 endPhase;               /* 0x16 the furthest phase reached */
    u8 apType;                 /* 0x17 */
    u8 spotInfo[10];           /* 0x18 printable id of a hotspot */
    u8 fixedApType;            /* 0x22 set by DWC_AC_SetSpecifyApEx */
    u8 unused_23;
} AcControl;
DWC_CORE_SIZE(AcControl, 0x24);

typedef struct AcUserSetting { /* one of the DS's three stored settings */
    u8 unused_00[0x40];
    u8 ssid[0x20];             /* 0x40 */
    u8 aossSsid[0x20];         /* 0x60 */
    u8 wepKey[0x40];           /* 0x80 */
    u8 address[4];             /* 0xC0 0.0.0.0: DHCP */
    u8 gateway[4];             /* 0xC4 */
    u8 dns1[4];                /* 0xC8 */
    u8 dns2[4];                /* 0xCC */
    u8 maskBits;               /* 0xD0 */
    u8 aossWepKey[0x15];       /* 0xD1 */
    u8 wepMode : 2;            /* 0xE6 */
    u8 unused_E6 : 6;
    u8 kind;                   /* 0xE7 1: made by AOSS, 0xFF: not in use */
    u8 unused_E8[0x18];
} AcUserSetting;
DWC_CORE_SIZE(AcUserSetting, 0x100);

typedef struct AcTarget {      /* an SSID to look for */
    u8 found : 4;
    u8 duplicate : 4;
    u8 type;                   /* AC_TARGET_* */
    u8 unused_02;
    u8 length;
    u8 ssid[0x20];
} AcTarget;
DWC_CORE_SIZE(AcTarget, 0x24);

typedef struct AcCandidate {   /* what is known about an access point found */
    u8 state;                  /* how a connection to it ended, AC_RESULT_* */
    u8 type;                   /* AC_TARGET_* */
    u8 rssi;
    u8 channel : 7;            /* it was heard on */
    u8 found : 1;
} AcCandidate;

enum {                         /* AcCandidate.state */
    AC_RESULT_NONE = 0,
    AC_RESULT_GAVE_UP = 1,
    AC_RESULT_LOST = 2,
    AC_RESULT_WRONG_KEY = 3,
    AC_RESULT_FULL = 4
};

typedef struct AcBeacon {      /* an access point's description (WMBssDesc) */
    u16 length;
    u16 rssi;
    u8 bssid[6];               /* 0x04 */
    u16 ssidLength;            /* 0x0A */
    u8 ssid[0x20];             /* 0x0C */
    u16 capability;            /* 0x2C 0x10: needs a WEP key */
    u8 unused_2E[8];
    u16 channel;               /* 0x36 */
    u8 unused_38[0x88];
} AcBeacon;
DWC_CORE_SIZE(AcBeacon, 0xc0);

typedef struct AcWepKey {
    u8 mode;                   /* 0: no key */
    u8 unused_01;
    u8 key[0x50];
} AcWepKey;

#define AC_TARGET_MAX 9
#define AC_CANDIDATE_MAX 10

typedef struct AcSearchWork {  /* AC_MEM_SEARCH */
    AcUserSetting settings[3];
    AcTarget targets[AC_TARGET_MAX];              /* 0x300 */
    AcCandidate candidates[AC_CANDIDATE_MAX + 1]; /* 0x444 best signal first */
    AcBeacon beacons[AC_CANDIDATE_MAX + 1];       /* 0x470 of the candidates */
    u64 startTick;             /* 0xCB0 of the running search or connection */
    AcWepKey wepKey;           /* 0xCB8 */
    u8 dmaNo;                  /* 0xD0A */
    u8 powerMode : 2;          /* 0xD0B */
    u8 sharedKey : 2;
    u8 round : 4;              /* searches begun again */
    u8 mode : 4;               /* 0xD0C AC_MODE_* */
    u8 skipConnectionTest : 2;
    u8 sameSsid : 2;           /* several targets have the candidate's SSID */
    u8 connectType;            /* 0xD0D AC_TARGET_* */
    u8 resumePhase;            /* 0xD0E the search to go on with */
    u8 targetNo;               /* 0xD0F */
    u8 targetCount;            /* 0xD10 */
    s8 channel;                /* 0xD11 from 0 */
    u8 candidateCount;         /* 0xD12 */
    u8 candidateNo;            /* 0xD13 being connected to */
    u8 failureReason;          /* 0xD14 AC_FAILURE_* */
    u8 attempts;               /* 0xD15 */
    u16 stealthChannels;       /* 0xD16 bit n: a nameless beacon on channel n + 1 */
} AcSearchWork;
DWC_CORE_FIELD(AcSearchWork, candidates, 0x444);
DWC_CORE_FIELD(AcSearchWork, wepKey, 0xcb8);
DWC_CORE_FIELD(AcSearchWork, stealthChannels, 0xd16);
DWC_CORE_SIZE(AcSearchWork, 0xd18);

enum {                         /* AcSearchWork.failureReason */
    AC_FAILURE_AUTH_ALG = 1,
    AC_FAILURE_CHALLENGE = 2,
    AC_FAILURE_FULL = 3,
    AC_FAILURE_OTHER = 4
};

typedef struct AcSocConfig {   /* start of the socket library's SOCConfig */
    u32 vendor;
    AcAlloc alloc;
    AcFree release;
    u32 useDhcp;               /* 0x0C */
    u32 address;
    u32 netmask;
    u32 gateway;
    u32 dns1;
    u32 dns2;
    u8 unused_24[0x34];
} AcSocConfig;
DWC_CORE_SIZE(AcSocConfig, 0x58);

typedef struct AcNetcheckParam { /* argument of DWC_Netcheck_Create */
    void *alloc;
    void *release;
    void *backupWork;
} AcNetcheckParam;

typedef struct AcBlocks {
    void *wcm;
    AcSocConfig *socConfig;
    AcNetcheckParam *netcheck;
    AcControl *control;
    AcSearchWork *search;
} AcBlocks;

/* ---- Hotspot data in beacons (WDS) ---- */

typedef struct WdsRecord {     /* what a hotspot's beacon carries, decrypted */
    u8 data[0x6e];
    u16 crc;                   /* 0x6E of `data`; 0: not checked */
} WdsRecord;
DWC_CORE_SIZE(WdsRecord, 0x70);

typedef struct WdsWork {       /* work area of WDS_Initialize, 0x1DA0 bytes */
    u8 wmWork[0xf00];
    u8 scanBuffer[0x444];      /* 0xF00 */
    void *callback;            /* 0x1344 of WDS_StartScan or WDS_EndScan */
    WdsRecord info[16];        /* 0x1348 */
    u16 rssi[16];              /* 0x1A48 */
    u16 ids[16];               /* 0x1A68 */
    s32 count;                 /* 0x1A88 */
    s32 next;                  /* 0x1A8C ring index */
    s32 state;                 /* 0x1A90 */
    u16 crc;                   /* 0x1A94 */
    u8 crcTable[0x200];        /* 0x1A96 */
    u8 rc4[0x10a];             /* 0x1C96 */
} WdsWork;
DWC_CORE_FIELD(WdsWork, count, 0x1a88);
DWC_CORE_FIELD(WdsWork, rc4, 0x1c96);
DWC_CORE_SIZE(WdsWork, 0x1da0);

typedef struct WdsApInfo {     /* result of WDS_GetApInfoAll, one of 16 */
    s32 valid;
    u16 rssi;
    u8 ssid[0x20];             /* 0x06 */
    u8 spotInfo[0x24];         /* 0x26 the hotspot's id, 10 characters */
    u8 wepKey[0x21];           /* 0x4A */
    u8 wepMode;                /* 0x6B */
    u8 flags;                  /* 0x6C 2: for Nintendo's service */
    u8 unused_6D[0xb];
} WdsApInfo;
DWC_CORE_FIELD(WdsApInfo, flags, 0x6c);
DWC_CORE_SIZE(WdsApInfo, 0x78);

typedef struct WdsFoundAp {    /* what DWC_AC_ProcessGetWDSInfo gives */
    u8 ssid[0x20];
    u8 wepKey[0x20];
    s32 wepMode;
    u8 spotInfo[10];
} WdsFoundAp;

typedef struct WdsScanWork {   /* of DWC_AC_StartupGetWDSInfo, 0x794 bytes */
    WdsFoundAp *out;
    u64 startTick;             /* 0x04 */
    WdsApInfo info[16];        /* 0x0C */
    s32 best;                  /* 0x78C the strongest, -1: none */
    s32 dmaNo;                 /* 0x790 */
} WdsScanWork;
DWC_CORE_SIZE(WdsScanWork, 0x794);

typedef struct WdsScan {
    WdsScanWork *work;
    WdsWork *wds;
    s32 step;                  /* WDS_SCAN_* */
} WdsScan;

enum {                         /* WdsScan.step; the odd ones wait for a callback */
    WDS_SCAN_INITIALIZE = 0,
    WDS_SCAN_START = 2,
    WDS_SCAN_CHECK = 4,
    WDS_SCAN_END_SCAN = 5,
    WDS_SCAN_READ = 7,
    WDS_SCAN_ENDING = 8,
    WDS_SCAN_DONE = 9,
    WDS_SCAN_ABORT = 10,
    WDS_SCAN_FAILED = 11
};

/* ---- HTTP client (dwc_http_client) ---- */

typedef void *(*DwcAlloc)(const char *name, s32 size);
typedef void (*DwcFree)(const char *name, void *memory, s32 size);

typedef struct HttpBuffer {    /* text that grows */
    char *base;
    char *pos;                 /* where the next text goes */
    char *end;
    s32 capacity;
} HttpBuffer;

typedef struct HttpEntry {     /* a header or form field of the answer */
    char *name;
    char *value;
} HttpEntry;

typedef struct HttpParam {     /* argument of DWC_Http_Create */
    const char *url;
    s32 isGet;                 /* 0: POST */
    s32 responseSize;
    DwcAlloc alloc;
    DwcFree release;
    s32 unused_14;
    s32 timeout;               /* ms, 0: one minute */
} HttpParam;

#define HTTP_LOW_RECV_SIZE 0xb68   /* the socket's buffers */
#define HTTP_LOW_SEND_SIZE 0x5ea

typedef struct HttpWork {
    u8 stack[0x1000];
    u8 ready;                  /* 0x1000 0xFF once created */
    u8 unused_1001[3];
    HttpParam param;           /* 0x1004 */
    s32 error;                 /* 0x1020 HTTP_ERROR_* */
    u8 unused_1024[0x100];
    char *host;                /* 0x1124 */
    char *path;                /* 0x1128 */
    u32 address;               /* 0x112C */
    s32 isHttps;               /* 0x1130 */
    u16 port;                  /* 0x1134 */
    u8 unused_1136[2];
    u8 socket[0x64];           /* 0x1138 CPSSoc */
    u8 ssl[0x830];             /* 0x119C CPSSslConnection */
    char *lowRecvBuffer;       /* 0x19CC */
    char *lowSendBuffer;       /* 0x19D0 */
    u8 unused_19D4[0x20];
    s32 postItems;             /* 0x19F4 */
    HttpBuffer request;        /* 0x19F8 */
    HttpBuffer response;       /* 0x1A08 */
    u8 countMutex[0x18];       /* 0x1A18 */
    s32 contentLength;         /* 0x1A30 -1: not known */
    s32 received;              /* 0x1A34 of the body */
    HttpEntry results[0x20];   /* 0x1A38 */
    u8 thread[0xc0];           /* 0x1B38 OSThread */
    u8 abortMutex[0x18];       /* 0x1BF8 */
    s32 aborted;               /* 0x1C10 */
} HttpWork;
DWC_CORE_FIELD(HttpWork, lowRecvBuffer, 0x19cc);
DWC_CORE_FIELD(HttpWork, thread, 0x1b38);
DWC_CORE_SIZE(HttpWork, 0x1c14);

#define THREAD_ID(thread) (*(s32 *)((thread) + 0x6c))  /* 0: not started */

enum {                         /* HttpWork.error */
    HTTP_ERROR_NONE = 0,
    HTTP_ERROR_MEMORY = 1,
    HTTP_ERROR_RESOLVE = 2,
    HTTP_ERROR_CONNECT = 3,
    HTTP_ERROR_SOCKET = 5,     /* not sent, or closed by the other side */
    HTTP_ERROR_TIMEOUT = 6,
    HTTP_ERROR_ABORTED = 7,
    HTTP_FINISHED = 8
};

/* ---- Authentication (dwc_auth) ---- */

typedef struct DwcWifiInfo {   /* the DS's Wi-Fi user id */
    u64 userId;                /* 0: not registered yet */
    u64 newUserId;             /* 0x08 */
    u16 password;              /* 0x10 */
} DwcWifiInfo;

typedef struct DwcCalInfo {    /* what the authentication server is told, as text */
    char userId[14];
    char password[7];          /* 0x0E */
    char gameCode[5];          /* 0x15 */
    char makerCode[3];         /* 0x1A */
    char unitCode[2];          /* 0x1D */
    char macAddress[13];       /* 0x1F */
    char language[3];          /* 0x2C */
    char birthday[5];          /* 0x2F */
    char time[13];             /* 0x34 */
    char bssid[13];            /* 0x41 */
    char ssid[33];             /* 0x4E */
    char apInfo[3];            /* 0x6F the kind of access point, then ":" and ... */
    char spotInfo[12];         /* 0x72 ... the hotspot's id */
    u16 nickname[11];          /* 0x7E */
} DwcCalInfo;
DWC_CORE_SIZE(DwcCalInfo, 0x94);

typedef struct AuthResult {
    s32 code;                  /* the server's: 20100 and up are errors */
    u8 unused_04[0x1c0];
} AuthResult;
DWC_CORE_SIZE(AuthResult, 0x1c4);

typedef struct AuthParam {     /* argument of DWC_Auth_Create */
    u8 unused_00[0x32];
    u16 inGameNameEnd;         /* 0x32 last character of the UTF-16 name before it */
    u8 unused_34[0xb];
    u8 lastByte_3F;
    DwcAlloc alloc;            /* 0x40 */
    DwcFree release;           /* 0x44 */
} AuthParam;
DWC_CORE_SIZE(AuthParam, 0x48);

typedef struct AuthWork {
    u8 stack[0x1000];
    s32 unused_1000;
    s32 error;                 /* 0x1004 AUTH_* */
    AuthResult result;         /* 0x1008 */
    AuthParam param;           /* 0x11CC */
    u8 unused_1214[0x100];
    HttpWork *http;            /* 0x1314 */
    u8 thread[0xc0];           /* 0x1318 */
    u8 mutex[0x18];            /* 0x13D8 */
    s32 unused_13F0;
} AuthWork;
DWC_CORE_FIELD(AuthWork, http, 0x1314);
DWC_CORE_SIZE(AuthWork, 0x13f4);

typedef struct DwcAuth {
    s32 state;
    s32 isWfc;                 /* 1: the request says iswfc=Y */
    AuthWork *work;
} DwcAuth;

/* ---- Connection test (dwc_conntest) ---- */

typedef struct NetcheckParam {
    DwcAlloc alloc;
    DwcFree release;
    void *backupWork;
} NetcheckParam;

typedef struct NetcheckWork {
    u8 stack[0x1000];
    s32 error;                 /* 0x1000 0 while it runs, 11: connected */
    s32 returnCode;            /* 0x1004 */
    u8 unused_1008[0x100];
    NetcheckParam param;       /* 0x1108 */
    void *redirectBody;        /* 0x1114 */
    void *wayportBody;         /* 0x1118 */
    u8 thread[0xc0];           /* 0x111C */
    u8 mutex[0x18];            /* 0x11DC */
} NetcheckWork;
DWC_CORE_SIZE(NetcheckWork, 0x11f4);

typedef struct Netcheck {
    NetcheckWork *work;
    s32 sendSsid;              /* sent to the authentication server as well */
    u32 unused_08[3];
    HttpWork *http;            /* 0x14 */
} Netcheck;

/* ---- Service locator (dwc_svcloc): gets a token for another server ---- */

typedef struct SvlResult {
    s32 available;
    char host[0x41];           /* 0x04 */
    char token[0x12f];         /* 0x45 */
} SvlResult;

typedef struct SvlWork {
    DwcAlloc alloc;
    DwcFree release;
    HttpWork http;             /* 0x08 */
    SvlResult *result;         /* 0x1C1C */
} SvlWork;
DWC_CORE_SIZE(SvlWork, 0x1c20);

enum {                         /* result of DWC_Svl_Process */
    SVL_STATE_NONE = 0,
    SVL_STATE_IDLE = 1,
    SVL_STATE_RUNNING = 2,
    SVL_STATE_DONE = 3,
    SVL_STATE_ERROR = 4,
    SVL_STATE_ABORTED = 5
};

/* ---- Connecting to the internet (dwc_connectinet) ---- */

enum {                         /* InetControl.state, also DWC_GetInetStatus's result */
    INET_STATE_NONE = 0,
    INET_STATE_IDLE = 1,
    INET_STATE_OPERATING = 2,
    INET_STATE_OPERATED = 3,
    INET_STATE_CONNECTED = 4,
    INET_STATE_DISCONNECTING = 5,
    INET_STATE_DISCONNECTED = 6,
    INET_STATE_ERROR = 7,
    INET_STATE_FATAL_ERROR = 8
};

enum {                         /* InetControl.hotspotSearch */
    INET_HOTSPOT_NONE = 0,
    INET_HOTSPOT_SEARCHING = 1,
    INET_HOTSPOT_FOUND = 2,
    INET_HOTSPOT_FAILED = 3,
    INET_HOTSPOT_ENDED = 4,
    INET_HOTSPOT_STOPPING = 5
};

typedef struct InetControl {   /* the game's, given to DWC_InitInetEx */
    s32 acResult;              /* of DWC_AC_Process */
    u16 state;                 /* 0x04 */
    u16 online;                /* 0x06 */
    u16 dmaNo;                 /* 0x08 */
    u16 powerMode;             /* 0x0A */
    u8 hotspotTried;           /* 0x0C the beacons were already searched for one */
    u8 unused_0D[3];
    s32 hotspotSearch;         /* 0x10 */
    WdsFoundAp hotspot;        /* 0x14 */
} InetControl;
DWC_CORE_FIELD(InetControl, hotspot, 0x14);

typedef struct InetState {
    s32 firstError;            /* of the try without a hotspot */
    InetControl *control;
} InetState;

/* ---- Friends and matchmaking (dwc_main, dwc_login, dwc_friend, dwc_match) ---- */

#define DWC_CONNECTION_MAX 32

typedef struct DwcUserData {   /* 64 bytes in the game's save */
    u8 unused_00[0x24];
    u32 gameCode;              /* 0x24 */
    u8 unused_28[0x18];
} DwcUserData;

typedef struct DwcFriendData { /* DWCFriendData */
    u32 data[3];
} DwcFriendData;

enum {                         /* what a DwcFriendData holds */
    FRIEND_DATA_LOGIN_ID = 1,
    FRIEND_DATA_FRIEND_KEY = 2,
    FRIEND_DATA_PROFILE_ID = 3
};

enum {                         /* DwcControl.state */
    DWC_STATE_INIT = 0,
    DWC_STATE_AVAILABLE_CHECK = 1,
    DWC_STATE_LOGIN = 2,
    DWC_STATE_ONLINE = 3,
    DWC_STATE_UPDATE_SERVERS = 4,
    DWC_STATE_MATCHING = 5,
    DWC_STATE_CONNECTED = 6
};

typedef struct LoginControl {  /* of dwc_login, 0x280 bytes */
    void **gpConnection;
    s32 state;                 /* 0x04 1 once begun */
    s32 productId;             /* 0x08 */
    u32 gameCode;
    const u16 *playerName;     /* 0x10 */
    void (*callback)(s32 error, s32 profileId, void *param);
    void *param;               /* 0x18 */
    DwcUserData *userData;     /* 0x1C */
    u8 unused_20[0x10];
    s32 connectFlag;           /* 0x30 */
    u8 unused_34[0x24c];
} LoginControl;
DWC_CORE_SIZE(LoginControl, 0x280);

typedef void (*UpdateServersCallback)(s32 error, s32 changed, void *param);
typedef void (*FriendStatusCallback)(s32 index, u8 status, const char *statusString, void *param);
typedef void (*DeleteFriendCallback)(s32 deletedIndex, s32 index, void *param);
typedef void (*BuddyFriendCallback)(s32 index, void *param);

typedef struct FriendControl { /* of dwc_friend, 0x60 bytes */
    s32 state;                 /* FRIEND_STATE_* */
    void **gpConnection;       /* 0x04 */
    u32 gpProcessCount;        /* 0x08 */
    u32 lastGpProcess[2];      /* 0x0C */
    s32 friendCount;           /* 0x14 */
    DwcFriendData *friends;    /* 0x18 */
    u8 updateIndex;            /* 0x1C */
    u8 changed;                /* 0x1D the friend list must be saved */
    u8 updateState;            /* 0x1E 3: all requests were sent */
    u8 updatesDone;            /* 0x1F 2: the update is over */
    s32 persCallbackLevel;     /* 0x20 */
    s32 profileId;             /* 0x24 */
    const u16 *playerName;     /* 0x28 */
    UpdateServersCallback updateCallback;  /* 0x2C */
    void *updateParam;
    FriendStatusCallback statusCallback;   /* 0x34 */
    void *statusParam;
    DeleteFriendCallback deleteCallback;   /* 0x3C */
    void *deleteParam;
    BuddyFriendCallback buddyCallback;     /* 0x44 */
    void *buddyParam;
    u8 unused_4C[0x10];
    s32 *profileIds;           /* 0x5C asked for in the reverse buddy search */
} FriendControl;
DWC_CORE_SIZE(FriendControl, 0x60);

typedef struct FriendState {   /* statics of dwc_friend */
    s32 persCloseRequested;    /* to be done after the statistics connection's callbacks */
    s32 persThinking;
    u32 unused_08;
    FriendControl *control;    /* 0x0C */
    s32 persClosing;           /* 0x10 */
} FriendState;

typedef struct NatNegInfo {    /* a NAT negotiation, DWCNNInfo */
    u8 clientIndex;            /* 0: this DS asked for it */
    u8 retryCount;
    u16 port;
    u32 ip;
    s32 cookie;
} NatNegInfo;

typedef struct MatchCommand {  /* the command that is sent again until answered */
    u8 command;
    u8 count;
    u16 port;
    u32 ip;
    u32 data[32];
    s32 profileId;
    s32 length;
    u32 sendTime[2];
} MatchCommand;
DWC_CORE_SIZE(MatchCommand, 0x98);

enum {                         /* MatchControl.matchType */
    MATCH_TYPE_ANYBODY = 0,
    MATCH_TYPE_FRIEND = 1,
    MATCH_TYPE_SC_SERVER = 2,  /* "server client": one DS lets others join */
    MATCH_TYPE_SC_CLIENT = 3
};

typedef void (*MatchedCallback)(s32 error, s32 cancel, s32 self, s32 isServer, s32 index, void *param);

typedef struct MatchControl {  /* of dwc_match */
    void **gpConnection;
    void **gt2Socket;          /* 0x04 */
    void *gt2Callbacks;
    u8 gt2ConnectCount;        /* 0x0C */
    u8 connectionCount;        /* 0x0D others that this DS is connected to */
    u8 validConnectionCount;   /* 0x0E those that take part */
    u8 unused_0F;
    void *qr2;                 /* 0x10 the server entry that this DS publishes */
    u8 natNegFinishCount;      /* 0x14 */
    u8 matchType;              /* 0x15 MATCH_TYPE_* */
    u8 wantedCount;            /* 0x16 players wanted besides this DS */
    u8 isReserved;             /* 0x17 */
    u8 qr2ShutdownFlag;        /* 0x18 */
    u8 unused_19;
    u16 publicPort;            /* 0x1A */
    u32 publicIp;              /* 0x1C */
    s32 reservedProfileId;     /* 0x20 */
    u32 serverIps[32];         /* 0x24 */
    u16 serverPorts[32];       /* 0xA4 */
    void *serverBrowser;       /* 0xE4 */
    s32 serverUpdateFlag;      /* 0xE8 */
    u32 serverUpdateTick[2];
    s32 serverProfileIds[32];  /* 0xF4 */
    u32 serverRequestTick[2];  /* 0x174 */
    u8 natNegRecvCount;        /* 0x17C */
    u8 natNegFailureCount;     /* 0x17D */
    u16 natNegCookieRandom;    /* 0x17E */
    s32 natNegLastCookie;      /* 0x180 */
    u32 natNegFailedTime[2];   /* 0x184 */
    u32 natNegFinishTime[2];   /* 0x18C */
    NatNegInfo natNeg;         /* 0x194 */
    s32 state;                 /* 0x1A0 */
    u8 clientLinkProgress;     /* 0x1A4 */
    u8 friendNo;               /* 0x1A5 place in friendIndexes of the one to ask */
    u8 distantFriend;          /* 0x1A6 */
    u8 reserveWaitCount;       /* 0x1A7 */
    u8 closeState;             /* 0x1A8 */
    u8 cancelState;            /* 0x1A9 */
    u8 scReserveRetryCount;    /* 0x1AA */
    u8 synResendCount;         /* 0x1AB */
    u8 cancelSynResendCount;   /* 0x1AC */
    u8 clientWaitTimeouts;     /* 0x1AD */
    u8 stopScFlag;             /* 0x1AE */
    u8 unused_1AF;
    u16 baseLatency;           /* 0x1B0 */
    u16 cancelBaseLatency;     /* 0x1B2 */
    u16 searchPort;            /* 0x1B4 */
    u8 unused_1B6[2];
    u32 searchIp;              /* 0x1B8 */
    s32 commandResendFlag;     /* 0x1BC */
    u32 commandResendTick[2];  /* 0x1C0 */
    u32 commandTimeout;        /* 0x1C8 */
    u32 commandTimeoutStart[2]; /* 0x1CC */
    u32 synAckBits;            /* 0x1D4 */
    u32 cancelSynAckBits;      /* 0x1D8 */
    u32 friendAcceptBits;      /* 0x1DC */
    u32 lastSynSent[2];        /* 0x1E0 */
    u32 lastCancelSynSent[2];  /* 0x1E8 */
    u32 closedTime[2];         /* 0x1F0 */
    u32 clientWaitTime[2];     /* 0x1F8 */
    s32 profileId;             /* 0x200 this DS's */
    s32 requestProfileId;      /* 0x204 */
    s32 priorProfileId;        /* 0x208 */
    s32 eventProfileId;        /* 0x20C whom the next callback is about */
    u32 ips[32];               /* 0x210 */
    u16 ports[32];             /* 0x290 */
    u8 aids[32];               /* 0x2D0 */
    u32 validAidBits;          /* 0x2F0 */
    const char *gameName;      /* 0x2F4 */
    const char *secretKey;     /* 0x2F8 */
    const DwcFriendData *friends;  /* 0x2FC */
    s32 friendListCount;       /* 0x300 */
    u8 friendIndexes[0x40];    /* 0x304 the friends to play with */
    s32 friendIndexCount;      /* 0x344 */
    u32 serverDataBackup[33];  /* 0x348 */
    MatchCommand command;      /* 0x3CC */
    MatchedCallback matchedCallback;   /* 0x464 */
    void *matchedParam;        /* 0x468 */
    void *newClientCallback;   /* 0x46C */
    void *newClientParam;      /* 0x470 */
} MatchControl;
DWC_CORE_FIELD(MatchControl, serverBrowser, 0xe4);
DWC_CORE_FIELD(MatchControl, state, 0x1a0);
DWC_CORE_FIELD(MatchControl, synAckBits, 0x1d4);
DWC_CORE_FIELD(MatchControl, serverDataBackup, 0x348);
DWC_CORE_FIELD(MatchControl, matchedCallback, 0x464);

typedef struct MatchState {    /* statics of dwc_match */
    void *minComplete;         /* the matching option "begin with fewer players" */
    MatchControl *control;     /* 0x04 */
    void *memory_08;           /* DWC_Alloc */
    s32 freeNegotiators;       /* 0x0C to be done after its callbacks */
    s32 inNegotiator;          /* 0x10 NAT negotiation's code is running */
    u8 unused_14[8];
    u8 scConnectBlock;         /* 0x1C the matching option "no more clients" is in use */
    u8 scConnectBlocked;       /* 0x1D and set */
} MatchState;

typedef struct DwcControl {    /* the game's, given to DWC_InitFriendsMatch */
    void *gt2Socket;
    void *gt2Callbacks[4];     /* 0x04 */
    s32 sendBufferSize;        /* 0x14 */
    s32 recvBufferSize;        /* 0x18 */
    void *gpConnection;        /* 0x1C */
    DwcUserData *userData;     /* 0x20 */
    s32 state;                 /* 0x24 DWC_STATE_* */
    s32 lastState;             /* 0x28 */
    u8 aid;                    /* 0x2C this DS's number among the players */
    u8 closedByUs;             /* 0x2D */
    u16 playerName[26];        /* 0x2E */
    s32 profileId;             /* 0x64 */
    const char *gameName;      /* 0x68 */
    const char *secretKey;     /* 0x6C */
    void *loginCallback;       /* 0x70 */
    void *loginParam;
    UpdateServersCallback updateCallback;  /* 0x78 */
    void *updateParam;
    void *matchedCallback;     /* 0x80 */
    void *matchedParam;
    void *matchedScCallback;   /* 0x88 */
    void *matchedScParam;
    void *closedCallback;      /* 0x90 */
    void *closedParam;
    LoginControl login;        /* 0x98 */
    FriendControl friends;     /* 0x318 */
    MatchControl match;        /* 0x378 */
} DwcControl;
DWC_CORE_FIELD(DwcControl, state, 0x24);
DWC_CORE_FIELD(DwcControl, login, 0x98);
DWC_CORE_FIELD(DwcControl, match, 0x378);

typedef struct DwcMainState {  /* statics of dwc_main */
    DwcControl *control;
    s32 lastSocketError;       /* 0x04 */
} DwcMainState;

typedef struct ConnectionInfo { /* the user data of a GT2 connection */
    u8 index;                  /* in the lists */
    u8 aid;
    u16 unused_02;
    void *param;
} ConnectionInfo;

enum {                         /* what a friend is doing */
    FRIEND_STATUS_OFFLINE = 0,
    FRIEND_STATUS_ONLINE = 1,
    FRIEND_STATUS_PLAYING = 2,
    FRIEND_STATUS_MATCH_ANYBODY = 3,   /* looking for players */
    FRIEND_STATUS_MATCH_FRIEND = 4,
    FRIEND_STATUS_MATCH_SC_CLIENT = 5,
    FRIEND_STATUS_MATCH_SC_SERVER = 6  /* in a game that others can join */
};

typedef struct GpBuddyStatus { /* GameSpy's GPBuddyStatus */
    s32 profileId;
    s32 status;                /* FRIEND_STATUS_* */
    char statusString[256];    /* 0x008 */
    char locationString[256];  /* 0x108 */
    u32 ip;
    s32 port;
    s32 quietModeFlags;
} GpBuddyStatus;
DWC_CORE_SIZE(GpBuddyStatus, 0x214);

enum {                         /* MatchControl.state */
    MATCH_STATE_INIT = 0,
    MATCH_STATE_CL_WAITING = 1,        /* CL: as a client, SV: as the host */
    MATCH_STATE_CL_SEARCH_OWN = 2,
    MATCH_STATE_CL_SEARCH_HOST = 3,
    MATCH_STATE_CL_WAIT_RESV = 4,
    MATCH_STATE_CL_SEARCH_NN_HOST = 5,
    MATCH_STATE_CL_NN = 6,
    MATCH_STATE_CL_GT2 = 7,
    MATCH_STATE_CL_CANCEL_SYN = 8,
    MATCH_STATE_CL_SYN = 9,
    MATCH_STATE_SV_WAITING = 10,
    MATCH_STATE_SV_OWN_NN = 11,
    MATCH_STATE_SV_OWN_GT2 = 12,
    MATCH_STATE_SV_WAIT_CL_LINK = 13,
    MATCH_STATE_SV_CANCEL_SYN = 14,
    MATCH_STATE_SV_CANCEL_SYN_WAIT = 15,
    MATCH_STATE_SV_SYN = 16,
    MATCH_STATE_SV_SYN_WAIT = 17,
    MATCH_STATE_WAIT_CLOSE = 18,
    MATCH_STATE_SV_POLL_TIMEOUT = 19
};

typedef struct GpInfo {        /* start of GameSpy's GPGetInfoResponseArg */
    s32 result;
    s32 profileId;
    u8 unused_08[0x86];
    char userName[21];         /* 0x8E DWC's unique name: player id, then game code */
} GpInfo;

enum {                         /* GameSpy's results of the gp functions */
    GP_NO_ERROR = 0,
    GP_MEMORY_ERROR = 1,
    GP_PARAMETER_ERROR = 2,
    GP_NETWORK_ERROR = 3,
    GP_SERVER_ERROR = 4
};

enum {                         /* the callbacks of gpSetCallback */
    GP_CALLBACK_ERROR = 0,
    GP_CALLBACK_BUDDY_REQUEST = 1,
    GP_CALLBACK_BUDDY_STATUS = 2,
    GP_CALLBACK_BUDDY_MESSAGE = 3,
    GP_CALLBACK_BUDDY_AUTH = 7
};

enum {                         /* MatchCommand.command, some of them */
    MATCH_COMMAND_RESERVATION = 1,     /* asks for a connection */
    MATCH_COMMAND_RESV_OK = 2,
    MATCH_COMMAND_RESV_DENY = 3,
    MATCH_COMMAND_RESV_WAIT = 4,
    MATCH_COMMAND_RESV_CANCEL = 5,
    MATCH_COMMAND_RESV_PRIOR = 11,
    MATCH_COMMAND_SC_CONN_BLOCK = 0x13
};

/* ---- Sending data between the players (dwc_transport) ---- */

typedef struct TransportConnection {
    const u8 *sendBuffer;
    u8 *recvBuffer;
    s32 recvBufferSize;
    s32 sentSize;              /* 0x0C */
    s32 receivedSize;          /* 0x10 */
    s32 sendSize;              /* 0x14 */
    s32 recvSize;              /* 0x18 */
    u8 sendState;              /* 0x1C 1: a message is being sent */
    u8 recvState;              /* 0x1D */
    u8 lastRecvState;          /* 0x1E */
    u8 unused_1F[3];
    u16 lastRecvType;          /* 0x22 */
    u64 lastRecvTick;          /* 0x24 */
    u32 recvTimeout;           /* 0x2C ms, 0: none */
} TransportConnection;
DWC_CORE_SIZE(TransportConnection, 0x30);

typedef struct Transport {
    TransportConnection connections[DWC_CONNECTION_MAX];
    void (*sendCallback)(s32 size, s32 aid);               /* 0x600 */
    void (*recvCallback)(s32 aid, u8 *buffer, s32 size);
    void (*timeoutCallback)(s32 aid);                      /* 0x608 */
    void (*pingCallback)(s32 latency, s32 aid);
    u16 sendSplitMax;                                      /* 0x610 */
} Transport;
DWC_CORE_SIZE(Transport, 0x614);

typedef struct TransportHeader {       /* before each message */
    s32 size;
    u16 type;                  /* 1: the game's */
    char magic[2];             /* "DT" */
} TransportHeader;

typedef struct PooledMessage { /* waits until GT2 has room for it */
    void *connection;
    void *data;
    s32 size;
    struct PooledMessage *next;
} PooledMessage;

typedef struct SendPool {
    PooledMessage *first;
    s32 size;                  /* bytes in all messages */
} SendPool;

/* ---- AOSS and AtermStation setup: one-button settings ---- */

enum {                         /* state of the two wrappers of the wireless manager */
    WCM_WRAPPER_NONE = 0,
    WCM_WRAPPER_INITIALIZED = 1,
    WCM_WRAPPER_ENDING = 2,
    WCM_WRAPPER_IDLE = 3,
    WCM_WRAPPER_BUSY = 4,
    WCM_WRAPPER_CONNECTED = 7,
    WCM_WRAPPER_CONNECTING = 8
};

typedef struct WcmWrapperConfig {
    s32 dmaNo;
    s32 apList;                /* address */
    s32 apListSize;
    s32 option_0C;
} WcmWrapperConfig;

typedef void (*WcmWrapperCallback)(s32 event);

typedef struct WcmWrapper {    /* statics of apc.c */
    void *wcmWork;
    u32 searchOption;
    WcmWrapperConfig *config;  /* 0x08 */
    u32 connectOption;
    const u8 *bssid;
    const u8 *essid;
    s32 state;                 /* 0x18 WCM_WRAPPER_* */
    WcmWrapperCallback callback;
    void *beacon;              /* 0x20 */
    void *wepKey;              /* 0x24 */
} WcmWrapper;

typedef struct AtermState {    /* statics of atermset.c */
    u32 unused_00;
    s32 (*alloc)(s32 size);    /* 0x04 */
    WcmWrapperConfig *config;  /* 0x08 */
    void (*release)(s32 memory);   /* 0x0C */
    u8 unused_10[0x10];
    s32 connected;             /* 0x20 */
    s32 socketsStarted;        /* 0x24 */
    void *wepKey;              /* 0x28 */
    s32 state;                 /* 0x2C WCM_WRAPPER_* */
    u8 unused_30[0xc];
    void *wcmWork;             /* 0x3C */
    u8 unused_40[0xc];
    void *beacon;              /* 0x4C */
    u8 unused_50[8];
    s32 connectOption;         /* 0x58 */
    u8 unused_5C[0xc];
    s32 eventWrite;            /* 0x68 */
    s32 eventRead;             /* 0x6C */
} AtermState;
DWC_CORE_FIELD(AtermState, eventRead, 0x6c);

/* ---- Wi-Fi settings screens (dwcutilui), only what this range has ---- */

typedef struct DwcUtilButton { /* work of button.c */
    void *cells[3];
    void *task;                /* 0x0C */
    s32 releasing;             /* 0x10 */
    u16 frames;                /* 0x14 */
    s8 pushed;                 /* 0x16 -1: none */
    u8 layout;                 /* 0x17 */
    u8 disabled;               /* 0x18 */
    u8 ending;                 /* 0x19 */
} DwcUtilButton;
DWC_CORE_FIELD(DwcUtilButton, ending, 0x19);

#endif
