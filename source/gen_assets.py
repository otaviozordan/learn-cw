#!/usr/bin/env python3
# Learn CW read-only assets (served by api->asset_read) and their index header.
#   offset 0        : 63 signs x 6 bytes = label[4] (NUL padded), code u16 LE
#   offset STR_OFS  : strings, 32-byte records, NUL padded
# Code: a leading 1 bit, then one bit per element, first element first (1 = dash).
# For letters, the code is also the node number of the Morse tree (E=2, T=3...).
import os

HERE = os.path.dirname(os.path.abspath(__file__))

SIGNS = [
    ("A", ".-"), ("B", "-..."), ("C", "-.-."), ("D", "-.."), ("E", "."), ("F", "..-."),
    ("G", "--."), ("H", "...."), ("I", ".."), ("J", ".---"), ("K", "-.-"), ("L", ".-.."),
    ("M", "--"), ("N", "-."), ("O", "---"), ("P", ".--."), ("Q", "--.-"), ("R", ".-."),
    ("S", "..."), ("T", "-"), ("U", "..-"), ("V", "...-"), ("W", ".--"), ("X", "-..-"),
    ("Y", "-.--"), ("Z", "--.."),
    ("0", "-----"), ("1", ".----"), ("2", "..---"), ("3", "...--"), ("4", "....-"),
    ("5", "....."), ("6", "-...."), ("7", "--..."), ("8", "---.."), ("9", "----."),
    (".", ".-.-.-"), (",", "--..--"), ("?", "..--.."), ("'", ".----."), ("!", "-.-.--"),
    ("/", "-..-."), ("(", "-.--."), (")", "-.--.-"), ("&", ".-..."), (":", "---..."),
    (";", "-.-.-."), ("=", "-...-"), ("+", ".-.-."), ("-", "-....-"), ("_", "..--.-"),
    ('"', ".-..-."), ("$", "...-..-"), ("@", ".--.-."),
    # Prosigns. AR, AS, BT and KN share their code with + & = ( which come
    # first, so the decoder shows the character.
    ("AR", ".-.-."), ("AS", ".-..."), ("BT", "-...-"), ("KA", "-.-.-"), ("KN", "-.--."),
    ("SK", "...-.-"), ("VE", "...-."), ("HH", "........"), ("SOS", "...---..."),
]

# (name of the first record, list of strings). Order = asset order.
GROUPS = [
    # Home: 2 pages, a title then 6 lines each (small font, 18 characters)
    ("HOME", [
        "HOW TO USE",
        "1 / 3  next screen", "UP/DN  page, speed", "2468   pick a sign",
        "PTT    key or play", "*      help", "EXIT   back / quit",
        "THE SCREENS",
        "TABLE  all signs", "TREE   letter tree", "TRAIN  key, decode",
        "QUIZ   send a sign", "0     clear/answer", "HH (8 dots) delete",
    ]),
    # Table: 4 page titles
    ("TTITLE", ["LETTERS A-R", "S-Z  NUMBERS", "PUNCTUATION", "PROSIGNS"]),
    # Status titles of the practice screens: TREE, TRAIN, QUIZ
    ("STITLE", ["TREE  .=LEFT  -=RIGHT", "TRAIN", "QUIZ  LEVEL:"]),
    # Footer of each screen: HOME, TABLE, TREE, TRAIN, QUIZ (tiny font, 32 chars)
    ("LEGEND", [
        "1/3:SCREEN UP/DN:PAGE EXIT:QUIT",
        "UP/DN:PAGE 2468 PTT:PLAY *:HELP",
        "PTT:KEY 0:CLEAR UP/DN:WPM *:HELP",
        "PTT:KEY 0:CLEAR UP/DN:WPM *:HELP",
        "0:ANS 8:LEVEL UP/DN:WPM *:HELP",
    ]),
    ("MSG", ["SEND:", "CORRECT!", "WRONG! ANSWER:", "ANSWER:", "NEW SIGN:", "ANY KEY: BACK"]),
    # Help (* key): a title, then 6 lines, for TABLE, TREE, TRAIN, QUIZ
    ("HELP", [
        "TABLE HELP",
        "UP/DN  change page", "2468   pick a sign", "PTT    hear it",
        "Dot  = short beep", "Dash = long beep", "1 / 3  next screen",
        "TREE HELP",
        "Start at the top", "Dot  goes left", "Dash goes right",
        "Hold PTT to see", "the next branch", "0 clears the text",
        "TRAIN HELP",
        "PTT is your key", "Tap=dot hold=dash", "Bar tick = dash",
        "Pause: next letter", "Long pause = space", "8 dots deletes",
        "QUIZ HELP",
        "Key the sign shown", "Misses come back", "Known: next sign",
        "High/low = ok/bad", "0 shows the answer", "8 next level",
    ]),
]

REC = 32


def code_of(p):
    c = 1
    for e in p:
        c = (c << 1) | (e == "-")
    return c


def main():
    assert len(SIGNS) == 63
    out = bytearray()
    for label, pattern in SIGNS:
        assert 1 <= len(label) <= 3 and 1 <= len(pattern) <= 10
        out += label.encode("ascii").ljust(4, b"\0")
        out += code_of(pattern).to_bytes(2, "little")

    # The QUIZ signs again, in learning order (records 63 to 98): the tree,
    # level by level, then the digits. The quiz starts with the first two and
    # adds one at a time.
    codes = dict(SIGNS)
    for ch in "ETIANMSURWDKGOHVFLPJBXCYZQ1234567890":
        out += ch.encode("ascii").ljust(4, bytes(1)) + code_of(codes[ch]).to_bytes(2, "little")

    defs = ["#define STR_OFS %du" % len(out), "#define STR_REC %du" % REC]
    idx = 0
    for name, strings in GROUPS:
        defs.append("#define S_%s %du" % (name, idx))
        for s in strings:
            limit = 32 if name in ("LEGEND", "STITLE") else 18
            if name == "LEGEND":
                assert len(s) * 4 <= 128, s       # tiny font, 4 px per character
            else:
                assert len(s) <= limit, s
            out += s.encode("ascii").ljust(REC, b"\0")
            idx += 1
    assert len(out) <= 3840, len(out)

    with open(os.path.join(HERE, "learncw_assets.bin"), "wb") as f:
        f.write(out)
    with open(os.path.join(HERE, "learncw_assets.h"), "w", newline="\n") as f:
        f.write("/* Generated by gen_assets.py: do not edit. */\n")
        f.write("\n".join(defs) + "\n")


if __name__ == "__main__":
    main()
