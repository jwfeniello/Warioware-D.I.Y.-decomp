/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructComposite main_02001c94_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteComposite main_02001cc8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyVectorStorage_02001dd4 target_02001dd4
#define DeleteAllChildren target_02001a88
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
/* The base class IComposite (RTTI name): an object with an update list of
 * children it owns, and a Task as a virtual base (wwdiy/system.h). */
typedef struct Composite {
    void *vtable;
    void *children[3];                 /* 0x04 a PointerVector */
    void *taskVtable;                  /* 0x10 the vtable of the virtual base */
} Composite;

extern int target_020bfcf4;            /* IComposite's vtable */
extern int target_020bfd48;            /* ... for its Task */
void **DestroyVectorStorage_02001dd4(void **);
void DeleteAllChildren(void *);          /* deletes the children and empties the list */
void OperatorDelete_02002878(void *);

/* The destructor: deletes the children and frees the
 * list. */
void *DestructComposite(Composite *object) {
    object->vtable = &target_020bfcf4;
    object->taskVtable = &target_020bfd48;
    DeleteAllChildren(object);
    DestroyVectorStorage_02001dd4(object->children);
    return object;
}

/* The deleting destructor. */
void *DeleteComposite(Composite *object) {
    object->vtable = &target_020bfcf4;
    object->taskVtable = &target_020bfd48;
    DeleteAllChildren(object);
    DestroyVectorStorage_02001dd4(object->children);
    OperatorDelete_02002878(object);
    return object;
}
