/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UploadCrateItem ov005_021ef158_usa_m2c_consensus_sweep_sp2p4_aggregate
#define RequestCrateRecordWrite ov005_021ef1e0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define gCenterCrateTable target_02203b5c
#define GetOpenCrateSlot target_021ed528
#define gCenterFieldEnable target_02203b44
#define gCenterFieldHeader target_02203b50
#define gCenterFieldFileId target_02203b68
#define gCenterFieldType target_02203b20
#define gCenterFieldIndex target_02203b28
#define Transfer_QueueWorkerCommand1 target_02026814
#define Transfer_QueueWorkerCommand2 target_0202682c
#define Transfer_QueueWorkerCommand8 target_0202686c
#define GetSendBuffer target_0220298c
/* NAMES END */
#include "wwdiy/center.h"
int * GetTransferContext_020263b8(void);
extern const char gCenterFieldEnable[]; /* "m_enable" */
extern const char gCenterFieldHeader[]; /* "m_header" */
extern const char gCenterFieldFileId[]; /* "m_file_id" */
extern SceneCallback gCenterSteps[];
extern SceneCallback gCenterSteps2[];
extern int gCenterCrateKind;
extern int gCenterCrateSlot;
extern const char gCenterCrateTable[]; /* "box_us_eu" */
extern const char gCenterFieldType[]; /* "m_type" */
extern const char gCenterFieldIndex[]; /* "m_index" */
extern CenterWork *gCenterWork;
int Transfer_QueueWorkerCommand1(int, const char *, void *, int, int *recordId);
int Transfer_QueueWorkerCommand2(int, const char *, int recordId, void *, int);
int Transfer_QueueWorkerCommand8(int, void *, int, int, int *fileId);
CenterCrateSlot * GetOpenCrateSlot(CenterScene *, int, int);
void * GetSendBuffer(CenterScene *, void **, int *);

/* Request step: uploads the packed product; its file number goes to the
 * slot's record. */
void UploadCrateItem(CenterScene *scene) {
    int *worker;
    int size;
    CenterCrateSlot *record;

    worker = GetTransferContext_020263b8();
    record = GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot);
    size = scene->transferSize;
    record->fileSize = size;
    Transfer_QueueWorkerCommand8((int) worker, scene->transferBuffer, size, 0, &record->fileId);
    scene->deliveryTotal = size;
    scene->requestStep = gCenterSteps2[CENTER_STEP_REQUEST_CRATE_RECORD_WRITE - 512];
}

/* Request step: writes the slot's record (kind, slot, file, header, in use)
 * on the server, over the old one when the slot has one, else as a new
 * record. */
void RequestCrateRecordWrite(CenterScene *scene) {
    int headerSize;
    int *worker;
    void *header;
    CenterCrateSlot *record;

    GetTransferContext_020263b8();
    record = GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot);
    worker = GetTransferContext_020263b8();
    gCenterWork->fields[0].name = gCenterFieldEnable;
    gCenterWork->fields[0].type = CENTER_FIELD_BOOLEAN;
    gCenterWork->fields[0].number = 1;
    gCenterWork->fields[1].name = gCenterFieldType;
    gCenterWork->fields[1].type = CENTER_FIELD_INT;
    gCenterWork->fields[1].number = gCenterCrateKind;
    gCenterWork->fields[2].name = gCenterFieldIndex;
    gCenterWork->fields[2].type = CENTER_FIELD_INT;
    gCenterWork->fields[2].number = gCenterCrateSlot;
    gCenterWork->fields[3].name = gCenterFieldFileId;
    gCenterWork->fields[3].type = CENTER_FIELD_INT;
    gCenterWork->fields[3].number = record->fileId;
    headerSize = 0;
    header = GetSendBuffer(scene, (void **) gCenterCrateKind, &headerSize);
    gCenterWork->fields[4].name = gCenterFieldHeader;
    gCenterWork->fields[4].type = CENTER_FIELD_BINARY;
    gCenterWork->fields[4].data = header;
    gCenterWork->fields[4].size = SAVE_HEADER_SIZE;
    if (record->exists != 0) {
        Transfer_QueueWorkerCommand2((int) worker, gCenterCrateTable, record->recordId, gCenterWork->fields, 5);
    } else {
        Transfer_QueueWorkerCommand1((int) worker, gCenterCrateTable, gCenterWork->fields, 5, &record->recordId);
    }
    scene->requestStep = gCenterSteps[CENTER_STEP_REQUEST_CRATE_ITEM_TIME];
}
