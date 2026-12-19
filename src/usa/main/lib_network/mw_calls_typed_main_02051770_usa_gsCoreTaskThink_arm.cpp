/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsCoreTaskThink main_02051770_usa_gsCoreTaskThink
#define gsiCoreTaskDispatchCallback target_02051740
#define current_time target_02050664
#define gsiCoreCancelTask target_02051a64
#define gsifree target_0205122c
/* NAMES END */
struct CoreTask {
  unsigned reserved, timeout, startTime, pad[2];
  int running, canceled, padding;
  void *data;
  unsigned reserved2[3];
  int (*cleanup)(void *);
  int (*think)(void *);
};
struct CoreManager {
  unsigned pad[4];
  unsigned char queueLock[24];
  CoreTask *tasks[40];
};
extern "C" {
CoreManager *target_02051608();
unsigned current_time();
void gsiCoreCancelTask(CoreTask *), gsiCoreTaskDispatchCallback(CoreTask *, int),
    target_0205052c(void *), target_02050538(void *),
    gsifree(CoreTask *);
}

extern "C" int gsCoreTaskThink(CoreTask *task) {
  CoreManager *core = target_02051608();
  int result = 0;
  if (!task)
    return 4;
  if (task->running && task->think)
    result = task->think(task->data);
  if (!task->canceled && result == 1) {
    if (task->timeout && current_time() - task->startTime > task->timeout) {
      gsiCoreCancelTask(task);
      gsiCoreTaskDispatchCallback(task, 3);
    }
  } else if (result != 1) {
    int cleanup = 1;
    if (task->running) {
      gsiCoreTaskDispatchCallback(task, result);
      task->running = 0;
    }
    if (task->cleanup)
      cleanup = task->cleanup(task->data);
    if (cleanup) {
      target_0205052c(core->queueLock);
      for (int i = 0; i < 40; i++) {
        if (core->tasks[i] == task) {
          core->tasks[i] = 0;
          gsifree(task);
          break;
        }
      }
      target_02050538(core->queueLock);
      return 4;
    }
  }
  return 1;
}
