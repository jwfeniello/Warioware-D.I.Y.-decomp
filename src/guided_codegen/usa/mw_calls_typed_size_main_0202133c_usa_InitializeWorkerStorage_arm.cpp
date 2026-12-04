typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
extern "C" {
struct Worker {
  u8 initialized;
  u8 manualUpdates;
  u8 field_2;
  u8 field_3;
  u8 padding_4[12];
  u32 priority;
  u8 padding_14[4];
  s32 configuredCount;
  u32 entrySize;
  u8 padding_20[88];
  u32 header;
  u32 records;
  u32 *indices;
  u32 field_84;
  u32 field_88;
  u32 capacity;
  u32 field_90;
  u32 field_94;
  u32 field_98;
  u32 field_9c;
  u32 field_a0;
  u8 field_a4;
  u8 padding_a5[12571];
  u32 workerHeader;
  u8 padding_31c4[8];
  u32 workerRecords;
  u32 *workerIndices;
  u32 field_31d4;
  u32 field_31d8;
  u8 padding_31dc[28];
  u8 field_31f8;
};
struct Data_func_02022510_arg0;
struct Data_func_02022510_arg1;
struct Data_func_020225b4_arg0;
struct Data_func_02022f34_arg0;
struct Data_func_02023c3c_arg0;
struct Data_func_02024728_arg0;
struct Data_func_02026130_arg0;
struct Data_func_020261ac_arg0;
struct Data_func_0202621c_arg0;
struct Data_func_02093140_arg0;
s32 target_020261ac(struct Data_func_020261ac_arg0 *, s32);
s32 target_02093140(struct Data_func_02093140_arg0 *, M2C_UNK *, s32, void *,
                    s32, s32);
s32 target_02215bb4(M2C_UNK *, M2C_UNK *);
s32 target_02244cb0(void *);
void target_02020b8c(s32);
void target_02022510(struct Data_func_02022510_arg0 *,
                     struct Data_func_02022510_arg1 *);
void target_020225b4(struct Data_func_020225b4_arg0 *);
void target_02022f34(struct Data_func_02022f34_arg0 *);
void target_02023c3c(struct Data_func_02023c3c_arg0 *);
void target_02023d6c(u8 *, s32, s32);
void target_02024728(struct Data_func_02024728_arg0 *);
void target_02026130(struct Data_func_02026130_arg0 *);
void target_0202621c(struct Data_func_0202621c_arg0 *, s32);
void target_02026270(s32, s32);
void target_020262b0(void);
void target_0209561c(u32, s32, u32);
void target_020956d8(u16 *, u32, u32);
}

typedef Data_func_020261ac_arg0 Allocator;
inline unsigned allocateRecord(Worker *w) {
  return target_020261ac((Allocator *)w, 12);
}
inline void clearRecord(unsigned addr) { target_0209561c(addr, 0, 12); }
inline void allocateInto(Worker *w, unsigned &dst) {
  dst = allocateRecord(w);
  clearRecord(dst);
}

extern "C" void main_0202133c_usa_InitializeWorkerStorage(
    struct Worker *worker, s32 config, void *initialHeader,
    void *initialRecords, u32 initialCount, u8 manualUpdates) {
  u32 recordIndex;
  u32 copyBytes;
  u32 bytesPerEntry;
  u32 capacity;
  u32 recordsToCopy;
  u32 available;

  u32 scratchRecord;
  u32 activeRecord;
  u32 header;
  u32 *countLimit;
  s32 workspace;
  s32 bufferSize;
  s32 entryCount;
  s32 result;
  u32 availableCount;
  s32 stackSize;
  s32 threadPriority;

  if (worker->initialized == 0) {
    target_02022f34((struct Data_func_02022f34_arg0 *)worker);
    worker->initialized = 1;
    worker->manualUpdates = manualUpdates;
    target_02022510((struct Data_func_02022510_arg0 *)&worker->padding_4[4],
                    (struct Data_func_02022510_arg1 *)config);
    target_02023c3c((struct Data_func_02023c3c_arg0 *)worker);
    worker->field_2 = 0;
    worker->field_3 = 0;
    worker->field_31f8 = 0;
    workspace =
        target_020261ac((struct Data_func_020261ac_arg0 *)worker, 0x700);
    do {
      result = target_02244cb0((void *)workspace);
      if ((result != 2) && (result == 3)) {
        target_02023d6c(&worker->initialized, 1, 1);
      }
    } while (result != 0);
    if (workspace != 0) {
      target_0202621c((struct Data_func_0202621c_arg0 *)worker, workspace);
    }
    target_02215bb4((s32 *)target_02026270, (s32 *)target_020262b0);
    if (worker->header != 0) {
      target_02020b8c(0x4E1);
    }
    header =
        (u32)target_020261ac((struct Data_func_020261ac_arg0 *)worker, 0x40);
    worker->header = header;
    target_0209561c(header, 0, 0x40U);
    if (initialHeader != 0) {
      target_020956d8((u16 *)initialHeader, worker->header, 0x40U);
    }
    if (worker->workerHeader != 0) {
      target_02020b8c(0x4EC);
    }
    worker->workerHeader =
        (u32)target_020261ac((struct Data_func_020261ac_arg0 *)worker, 0x40);
    target_020956d8((u16 *)worker->header, worker->workerHeader, 0x40U);
    if (worker->records != 0) {
      target_02020b8c(0x4F3);
    }
    if (worker->workerRecords != 0) {
      target_02020b8c(0x4F4);
    }
    if (worker->field_98 != 0) {
      target_02020b8c(0x4F5);
    }
    if ((s32)worker->configuredCount <= 0) {
      target_02020b8c(0x4F6);
    }
    entryCount = worker->configuredCount;
    worker->capacity = (u32)entryCount;
    worker->records = (u32)target_020261ac(
        (struct Data_func_020261ac_arg0 *)worker, entryCount * 0xC);
    worker->workerRecords = (u32)target_020261ac(
        (struct Data_func_020261ac_arg0 *)worker, worker->capacity * 0xC);
    target_0209561c(worker->records, 0, worker->capacity * 0xC);
    target_0209561c(worker->workerRecords, 0, worker->capacity * 0xC);
    scratchRecord =
        (u32)target_020261ac((struct Data_func_020261ac_arg0 *)worker, 0xC);
    worker->field_98 = scratchRecord;
    target_0209561c(scratchRecord, 0, 0xCU);
    worker->field_a4 = 0;
    worker->indices = (u32 *)target_020261ac(
        (struct Data_func_020261ac_arg0 *)worker, worker->capacity * 4);
    worker->workerIndices = (u32 *)target_020261ac(
        (struct Data_func_020261ac_arg0 *)worker, worker->capacity * 4);
    for (recordIndex = 0; recordIndex < worker->capacity; ++recordIndex) {
      worker->indices[recordIndex] = recordIndex;
      worker->workerIndices[recordIndex] = recordIndex;
    }
    capacity = worker->capacity;
    if (initialCount > capacity) {
      target_02020b8c(0x50E);
    }
    if (initialRecords != 0) {
      available = worker->capacity;
      availableCount = available;
      if (initialCount < available) {
        countLimit = &initialCount;
      } else {
        countLimit = &availableCount;
      }
      recordsToCopy = *countLimit;
      if (recordsToCopy != 0) {
        copyBytes = recordsToCopy * 0xC;
        target_020956d8((u16 *)initialRecords, worker->records, copyBytes);
        target_020956d8((u16 *)initialRecords, worker->workerRecords,
                        copyBytes);
      }
    }
    worker->field_84 = (u32)target_020261ac(
        (struct Data_func_020261ac_arg0 *)worker, (s32)worker->capacity);
    worker->field_31d4 = (u32)target_020261ac(
        (struct Data_func_020261ac_arg0 *)worker, (s32)worker->capacity);
    target_0209561c(worker->field_84, 0, worker->capacity);
    target_0209561c(worker->field_31d4, 0, worker->capacity);
    bytesPerEntry = worker->entrySize;
    if (bytesPerEntry != 0) {
      bufferSize = worker->capacity * bytesPerEntry;
      worker->field_88 = (u32)target_020261ac(
          (struct Data_func_020261ac_arg0 *)worker, bufferSize);
      worker->field_31d8 = (u32)target_020261ac(
          (struct Data_func_020261ac_arg0 *)worker, bufferSize);
      target_0209561c(worker->field_88, 0, (u32)bufferSize);
      target_0209561c(worker->field_31d8, 0, (u32)bufferSize);
    }
    activeRecord =
        (u32)target_020261ac((struct Data_func_020261ac_arg0 *)worker, 0xC);
    worker->field_90 = activeRecord;
    target_0209561c(activeRecord, 0, 0xCU);
    worker->field_9c = 0;
    worker->field_a0 = 0;
    allocateInto(worker, worker->field_94);
    target_02024728((struct Data_func_02024728_arg0 *)worker);
    target_020225b4((struct Data_func_020225b4_arg0 *)worker);
    if (worker->manualUpdates == 0) {
      stackSize = 0x2000;
      threadPriority = worker->priority;
      target_02093140(
          (struct Data_func_02093140_arg0 *)(&worker->padding_20[0x30] +
                                             0x1000),
          (s32 *)target_02026130, (s32)worker,
          &worker->padding_a5[0x6B] + 0x3000, stackSize, threadPriority);
    }
  }
}
