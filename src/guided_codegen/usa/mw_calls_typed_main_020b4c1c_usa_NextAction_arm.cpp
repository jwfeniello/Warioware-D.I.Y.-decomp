typedef unsigned char u8;
struct Iterator {
  u8 *start, *record, *action;
  void *fields[3];
  u8 state[112];
};
extern "C" void *target_020b666c(void *, Iterator *);
extern "C" void target_020b4af8(void *, Iterator *),
    target_020b66c8(void *, Iterator *);
extern "C" u8 *target_020b497c(u8 *, int *), *target_020b4a08(u8 *, unsigned *);
extern "C" int main_020b4c1c_usa_NextAction(Iterator *it) {
  struct {
    int relative;
    struct {
      int value0;
    } case19;
    struct {
      int value0;
      int value1;
      unsigned value2;
    } case18;
    struct {
      int value0;
      int value1;
      int value2;
      int value3;
    } case17;
    struct {
      int value0;
      int value1;
      int value2;
      unsigned address;
    } case16;
    struct {
      unsigned value0;
      unsigned value1;
      int value2;
    } case15;
    struct {
      int value0;
    } case13;
    struct {
      unsigned value0;
      int value1;
    } case12;
    struct {
      int value0;
      int value1;
    } case11;
    struct {
      int value0;
    } case10;
    struct {
      int value0;
      int value1;
      unsigned value2;
      unsigned value3;
    } case9;
    struct {
      int value0;
      int value1;
      int value2;
    } case8;
    struct {
      int value0;
      int value1;
    } case7;
    struct {
      int value0;
      int value1;
    } case6;
    struct {
      int value0;
      unsigned value1;
      unsigned value2;
    } case5;
    struct {
      int value0;
    } case4;
    struct {
      int value0;
      int value1;
    } case3;
    struct {
      int value0;
    } case2;
  } fields;
retry:
  u8 *current = ((volatile Iterator *)it)->action;
  if (!current || (*current & 0x80)) {
    {
      void *pc = target_020b666c(it->state, it);
      target_020b4af8(pc, it);
      if (!it->record)
        return 255;
      target_020b66c8(it->state, it);
    }
    if (it->action)
      goto finish;
    goto retry;
  } else {
    switch (*current & 31) {
    case 2: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case2.value0);
      it->action = cursor + 4;
      break;
    }
    case 3: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case3.value0);
      cursor = target_020b497c(cursor, &fields.case3.value1);
      it->action = cursor + 4;
      break;
    }
    case 4: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case4.value0);
      it->action = cursor + 4;
      break;
    }
    case 5: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case5.value0);
      cursor = target_020b4a08(cursor, &fields.case5.value1);
      cursor = target_020b4a08(cursor, &fields.case5.value2);
      it->action = cursor + 4;
      break;
    }
    case 6: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case6.value0);
      cursor = target_020b497c(cursor, &fields.case6.value1);
      it->action = cursor + 4;
      break;
    }
    case 7: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case7.value0);
      cursor = target_020b497c(cursor, &fields.case7.value1);
      it->action = cursor + 4;
      break;
    }
    case 8: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case8.value0);
      cursor = target_020b497c(cursor, &fields.case8.value1);
      cursor = target_020b497c(cursor, &fields.case8.value2);
      it->action = cursor + 4;
      break;
    }
    case 9: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case9.value0);
      cursor = target_020b497c(cursor, &fields.case9.value1);
      cursor = target_020b4a08(cursor, &fields.case9.value2);
      cursor = target_020b4a08(cursor, &fields.case9.value3);
      it->action = cursor + 4;
      break;
    }
    case 10: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case10.value0);
      it->action = cursor + 4;
      break;
    }
    case 11: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case11.value0);
      cursor = target_020b497c(cursor, &fields.case11.value1);
      it->action = cursor + 4;
      break;
    }
    case 12: {
      u8 *cursor = current + 5;
      cursor = target_020b4a08(cursor, &fields.case12.value0);
      cursor = target_020b497c(cursor, &fields.case12.value1);
      it->action = cursor;
      break;
    }
    case 13: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case13.value0);
      it->action = cursor;
      break;
    }
    case 15: {
      u8 *cursor = current + 1;
      cursor = target_020b4a08(cursor, &fields.case15.value0);
      cursor = target_020b4a08(cursor, &fields.case15.value1);
      cursor = target_020b497c(cursor, &fields.case15.value2);
      it->action = cursor + fields.case15.value0 * 4;
      break;
    }
    case 16: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case16.value0);
      cursor = target_020b497c(cursor, &fields.case16.value1);
      fields.case16.address = (unsigned)cursor[0] | ((unsigned)cursor[1] << 8) |
                              ((unsigned)cursor[2] << 16) |
                              ((unsigned)cursor[3] << 24);
      cursor += 4;
      cursor = target_020b497c(cursor, &fields.case16.value2);
      it->action = cursor + 4;
      break;
    }
    case 17: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case17.value0);
      cursor = target_020b497c(cursor, &fields.case17.value2);
      ++cursor;
      cursor = target_020b497c(cursor, &fields.case17.value1);
      cursor = target_020b497c(cursor, &fields.case17.value3);
      it->action = cursor + 4;
      break;
    }
    case 18: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case18.value0);
      ++cursor;
      cursor = target_020b497c(cursor, &fields.case18.value1);
      cursor = target_020b4a08(cursor, &fields.case18.value2);
      it->action = cursor + 4;
      break;
    }
    case 19: {
      u8 *cursor = current + 1;
      cursor = target_020b497c(cursor, &fields.case19.value0);
      it->action = cursor;
      break;
    }
    default:
      return 255;
    }
  }
finish:
  int op;
  while ((op = (*it->action & 31)) == 1) {
    target_020b497c(it->action + 1, &fields.relative);
    it->action += fields.relative;
  }
  return op;
}
