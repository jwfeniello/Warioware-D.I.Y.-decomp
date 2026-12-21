#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define std_terminate_call target_020b646c

extern void abort(void);
extern void DebugBreakSemihost(void);
extern int strcmp(const char *first, const char *second);

typedef void (*Function)(void);

/* What std::terminate and std::unexpected do. */
typedef struct ExceptionHandlers {
    Function terminate;            /* 0x00 DefaultTerminate */
    Function unexpected;           /* 0x04 DefaultUnexpected */
} ExceptionHandlers;
extern ExceptionHandlers gExceptionHandlers;

/* An object to destroy at the end of the program. */
typedef struct GlobalObject {
    struct GlobalObject *next;     /* 0x00 */
    void *destructor;              /* 0x04 */
    void *object;                  /* 0x08 */
} GlobalObject;
extern GlobalObject *gGlobalObjects;

void std_terminate_call(void);

void DefaultUnexpected(void) {
    std_terminate_call();
}

void DefaultTerminate(void) {
    abort();
}

typedef struct TypeInfo {
    void *vtable;                  /* 0x00 */
    const char *name;              /* 0x04 */
} TypeInfo;

/* The same type can have more than one record, so the names count. */
BOOL IsTypeInfoEqual(const TypeInfo *first, const TypeInfo *second) {
    if (first == second || strcmp(first->name, second->name) == 0) {
        return TRUE;
    }
    return FALSE;
}

/* Ends the program because an exception cannot be handled. */
void std_terminate(void) {
    gExceptionHandlers.terminate();
}

/* Has an object destroyed at the end of the program, before those that were
 * registered earlier. `entry` is the space for the list entry. */
void __register_global_object(void *object, void *destructor, GlobalObject *entry) {
    entry->next = gGlobalObjects;
    entry->destructor = destructor;
    entry->object = object;
    gGlobalObjects = entry;
}

/* Stops at the debugger: the program has nothing to return to. */
void _ExitProcess(void) {
    DebugBreakSemihost();
}

void std_unexpected(void) {
    gExceptionHandlers.unexpected();
}
