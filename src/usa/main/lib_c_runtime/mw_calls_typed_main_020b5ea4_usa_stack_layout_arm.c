/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __call_static_initializers main_020b5ea4_usa_stack_layout
/* NAMES END */
typedef void (*Function)(void);

extern Function target_020bfc08[]; /* ends with NULL */

/* Makes the program's global objects before main runs. */
void __call_static_initializers(void) {
    Function *position = target_020bfc08;
    Function function;

    while (position && (function = *position) != 0) {
        function();
        position++;
    }
}
