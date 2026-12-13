/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTutorialCommand main_02034ca8_usa_CopyRecord
/* NAMES END */
// A TutorialCommand (wwdiy/microgame_engine.h) as the copy reads it: the
// opcode, then the other 16 words as one block.
struct CommandBody {
  int words[16];
};
struct Command {
  int opcode;
  CommandBody body;
};

// Copies a tutorial command (TutorialCommand, 0x44 bytes): the opcode, then
// the rest as one 64-byte block. Returns `dest`.
extern "C" Command *CopyTutorialCommand(Command *dest, const Command *src) {
  dest->opcode = src->opcode;
  dest->body = src->body;
  return dest;
}
