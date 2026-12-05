import struct

# 0x020011ec returns the byte length of the next character (0 ends the text).
# Keep it realistic so buf[n] = 0 stays inside the 16-byte character buffer.
returns = {0x020011EC: lambda rng: rng.choice([0, 1, 1, 1, 2, 2, 3])}

SP0 = 0x0F800000 - 0x400


def setup(run, rng, put):
    # Stack arguments 13 and 14 are the horizontal and vertical alignment modes.
    run.u.mem_write(SP0 + 0x24, struct.pack("<II", rng.choice([0, 1, 2, 3]), rng.choice([0, 1, 2, 3])))
