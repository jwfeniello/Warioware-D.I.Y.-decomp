"""The C library's strtold.c as the DS compiler shipped it.

The pinned source (pokebw2) is of the DSi compiler's release. The cartridge has
an older one, and these edits are all that differs in __strtold.
"""
import re
from gamespy_revision import stage
from modules import ROOT

SOURCE = "tools/pokebw2/lib/msl/src/strtold.c"

# (text, replacement, number of places)
EDITS = (
    # The name of a NaN, "NAN(name)", is stored with one statement.
    ("nan_arg[j] = c;\n                        j++;", "nan_arg[j++] = c;", 1),
    # An exponent is too long from 32,768 on, and only after the digits moved it;
    # a number that is 0 gets no exception.
    ("            if (exp > MAX_EXP) {", "            if (exp > 0x7FFF) {", 1),
    ("""        if (exp < -MAX_EXP || exp > MAX_EXP) {
            if (!*overflow && d.sig.text[0] == '0' && d.sig.text[1] == 0) {
                return 0.0;
            }
            *overflow = 1;
        }
        exp += dec_exp;
""", """        exp += dec_exp;
        if (exp < -0x8000 || exp > 0x7FFF) {
            *overflow = 1;
        }
""", 1),
    # Hexadecimal numbers: the leading 1 is taken off the exponent with its bias.
    ("            hex_exp--;\n        }\n        hex_exp--;\n", "            hex_exp--;\n        }\n", 1),
    ("hex_exp += exp + 0x3FF;", "hex_exp += 0x3FE;", 1),
    ("byte |= digit << 4;", "byte |= (unsigned char)(digit << 4);", 2),
    ("        for (j = 0, k = 12; j < 52; j += 8, k += 8) {\n            int byte = mant[j / 8];\n",
     "        for (j = 0, k = 12; j < 52; j += 8) {\n            unsigned char byte = mant[j / 8];\n"
     "            unsigned bit;\n", 1),
    ("byte &= (0xFF << (52 - j)) & 0xFF;", "byte &= 0xFF << (52 - j);", 1),
    ("            dbl[k / 8] |= byte >> (k % 8);\n            dbl[(k + 8) / 8] |= byte << (8 - k % 8);\n",
     "            bit = k % 8;\n            dbl[k / 8] |= (unsigned char)(byte >> bit);\n            k += 8;\n"
     "            dbl[k / 8] |= (unsigned char)(byte << (8 - bit));\n", 1),
)

# `if (c != 'x') { state = A; break; } [state = B;] c = fetch(); break;` tests for the character instead.
EXPECTED = re.compile(r"^( +)if \(((?:c|toupper\(c\)) )!=( '[^']')\) \{\n +(\w+_state = \w+;)\n +break;\n +\}\n"
                      r"((?: +\w+_state = \w+;\n)?) +c = fetch\(\);\n +break;\n", re.M)
EXPECTED_COUNT = 10


def ds_source(path):
    if path != ROOT / SOURCE:
        raise ValueError(path)
    text = path.read_text(encoding="utf-8")
    for old, new, count in EDITS:
        if text.count(old) != count:
            raise ValueError(f"{path}: expected {count} of {old!r}")
        text = text.replace(old, new)

    def expected(m):
        indent, value, character, other, state = m.groups()
        state = f"    {state}" if state else ""
        return (f"{indent}if ({value}=={character}) {{\n{state}{indent}    c = fetch();\n{indent}    break;\n"
                f"{indent}}}\n{indent}{other}\n{indent}break;\n")

    text, count = EXPECTED.subn(expected, text)
    if count != EXPECTED_COUNT:
        raise ValueError(f"{path}: expected {EXPECTED_COUNT} character tests, found {count}")
    return stage(ROOT / "build/sdk-variants/dsmsl" / path.name, text, encoding="utf-8")
