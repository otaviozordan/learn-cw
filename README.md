# Learn CW 1.1

Learn Morse code on the radio: a table of the signs, a Morse tree that lights
up as you key, free keying practice with decoding, and a quiz that takes you
through the letters and digits level by level.

For the **UV-K1 / UV-K5 V3** with the F4HWN Fusion firmware (overlay **ABI 1 /
API 3 or later**, built against F4HWN v7.0.0).

Learn CW **never transmits**. Every sound is the local beep from the speaker,
made the same way as the official CW Trainer (BK4829 tone generator on the
receive audio path). The app calls no TX or PA service, and the PTT is read only
as a contact, like a straight key.

**User guide (PDF):** [LearnCW-User-Guide.pdf](LearnCW-User-Guide.pdf), every
screen explained, with a learning path and troubleshooting. It describes
version 1.0; the QUIZ levels of 1.1 are described [below](#quiz).

![Learn CW QUIZ, level 3](docs/screens/quiz-new.png)

## What's new in 1.1

- **A QUIZ that teaches.** The letters and digits come in **10 levels**, in
  the order of the tree, starting with E and T. Each new sign is shown and
  played before it is asked, and the next one comes only once it is known.
  The signs you miss come back more often until you get them right, and the
  ones you keep getting right come up less.
- **`8` is the progression key** in the QUIZ: it completes the level, or adds
  the next one, at once. The title bar shows the level (`LEVEL:3`). Each
  run of the app starts again at level 1.
- **A clearer QUIZ screen**: what you key appears right under the sign, and
  on a miss the right pattern appears under `WRONG! ANSWER:`.
- **A cleaner tree**: only the branches that lead to a letter are drawn.
- **The TABLE has the 63 signs only**: the text pages of 1.0 (Q codes,
  abbreviations, timing) were taken out to make room for the QUIZ.
- **The PTT is the only key.** `SIDE1` / `SIDE2` (dot / dash in 1.0) no
  longer key.
- Needs the app **API level 3** (F4HWN v7.0.0 has it).

## Screens

The app opens on **HOME**. Keys `1` and `3` move through the five screens in a
loop: HOME, TABLE, TREE, TRAIN, QUIZ. Every screen shows its keys on the
bottom line, and `*` opens a help page for the screen.

The screenshots come from the firmware's emulator, which runs the app with the
radio's own fonts and drawing code (see [Screenshots](#screenshots)).

### HOME

Two pages that teach the app: the keys (*How to use*) and the screens
(*The screens*). `UP` / `DOWN` switch between them.

| How to use | The screens |
|---|---|
| ![How to use](docs/screens/home.png) | ![The screens](docs/screens/home-screens.png) |

### TABLE

A reference of all 63 signs, on four pages:

1. Letters A–R
2. Letters S–Z and numbers
3. Punctuation: `. , ? ' ! / ( ) & : ; = + - _ " $ @`
4. Prosigns: AR, AS, BT, KA, KN, SK, VE, HH, SOS

`UP` / `DOWN` turn the page, `2` `4` `6` `8` move the highlight and `PTT`
plays the highlighted sign at the current speed.

| Letters | Prosigns |
|---|---|
| ![Letters A-R](docs/screens/table.png) | ![Prosigns](docs/screens/table-prosigns.png) |

### TREE

The Morse tree of the letters, read from the top: a dot goes left, a dash goes
right. Only the branches that lead to a letter are drawn.

While you key with `PTT`, the path lights up one branch at a time, drawn
thick, with its letters inverted. As long as the PTT stays down, the tree shows
where the element will land: past two units the dot turns into a dash and the
highlight moves to the right branch. When the letter is complete, it is shown
big in the top left corner and its path stays lit.

| At rest | PTT held after `.` | `.-.` keyed: R |
|---|---|---|
| ![Tree](docs/screens/tree.png) | ![Tree while keying](docs/screens/tree-keying.png) | ![Tree showing R](docs/screens/tree-path.png) |

### TRAIN

Key freely with `PTT` and read what you sent. The top shows the last letter and
its pattern. The bar grows while the PTT is down, and the tick across it marks
the dot/dash threshold. The decoded text runs below, on two lines.

- A pause of 3 units ends the letter; a pause of 7 units adds a word space.
- HH (8 dots) deletes the last character.
- A pattern that matches no sign shows as `*`.
- `0` clears the text. TREE and TRAIN share the same text.

![Train](docs/screens/train.png)

### QUIZ

The app shows a letter or number; key it with `PTT`.

- **Right**: a high beep (1000 Hz), `CORRECT!`, and the next sign.
- **Wrong**: a low beep (300 Hz) and `WRONG! ANSWER:`. What you sent stays
  under the sign; the right pattern, which is also played, is under the
  message. The same sign is asked again.

While you key, the dots and dashes appear under the sign, with the bar that
shows the length of the press.
- **`0`**: shows and plays the answer, and counts as a miss.

The title bar shows the level, the right answers and attempts of this run
(`1/1`), and the speed.

| Asking | Right answer | Wrong answer (`.` for T) |
|---|---|---|
| ![Quiz](docs/screens/quiz.png) | ![Correct](docs/screens/quiz-correct.png) | ![Wrong](docs/screens/quiz-wrong.png) |

| Answer shown (`0`) | A new sign |
|---|---|
| ![Answer](docs/screens/quiz-answer.png) | ![New sign](docs/screens/quiz-new.png) |

#### Levels

The signs are learnt a few at a time, in the order of the tree (the shortest
codes first), then the digits:

| Level | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|
| New signs | E T | I A | N M | S U R W | D K G O | H V F L | P J B X | C Y Z Q | 1 2 3 4 5 | 6 7 8 9 0 |
| Signs in play | 2 | 4 | 6 | 10 | 14 | 18 | 22 | 26 | 31 | 36 |

The QUIZ starts at level 1, with E and T only, each time the app is opened:
the level is not saved. Press `8` to jump to the level you want.

#### How the signs are chosen

- **A new sign is introduced first.** It comes up as `NEW SIGN:` with its
  pattern, played once, and is then asked often.
- **The next sign comes when the last one is known.** Each sign has a need.
  A new sign starts at 4, and each right answer halves it, so about three
  right answers make it known. Then the next sign of the order joins by
  itself, and the levels follow one another. When you come back to the QUIZ,
  the newest sign has to be shown known again before the next one comes.
- **Misses come back.** A miss, or `0`, raises the sign's need to 6.
- **What you know well comes up less.** After 5 right answers in a row in
  this run, a sign is known well. A miss starts the count again.
- The next sign is drawn by weight: its need plus 3, or plus 1 once it is
  known well. So the signs you miss come back often, the new ones next, and
  the ones you keep getting right about three times less than the others.
  The same sign is never asked twice in a row.
- **`8` moves you on.** If you already know the signs, `8` completes the
  current level, or adds the next one, at once. The last sign added is shown
  as `NEW SIGN:`; the others come often at first. After level 10, `8` starts
  again at level 1.

While the signs of a level are still coming one by one, the title bar shows
the level being completed.

### Help

`*` opens the help page of the current screen (TABLE, TREE, TRAIN or QUIZ).
Any key closes it.

![Quiz help](docs/screens/help.png)

## Controls

| Key | HOME | TABLE | TREE / TRAIN | QUIZ |
|---|---|---|---|---|
| `1` / `3` | Previous / next screen | Same | Same | Same |
| `UP` / `DOWN` | Switch page | Turn the page | Speed (WPM) | Speed (WPM) |
| `2` `4` `6` `8` | — | Move the highlight | — | `8`: next level |
| `PTT` | — | Play the highlighted sign | Straight key | Straight key |
| `0` | — | — | Clear the text | Show and play the answer |
| `*` | — | Help | Help | Help |
| `EXIT` | Leave the app | Back to HOME | Back to HOME | Back to HOME |

`UP` and `DOWN` follow the radio's navigation direction setting (`SET_NAV`), so
on some radios they work the other way round.

## Settings

| Setting | Range | Default |
|---|---|---|
| Speed | 5 to 30 WPM, steps of 1 | 10 WPM |
| QUIZ level | 1 to 10 (`8` in the QUIZ) | 1 |
| Key tone | fixed | 650 Hz |
| Quiz tones | fixed | 1000 Hz right, 300 Hz wrong |

The speed is saved in the app's settings area (2 bytes), so it is kept after
leaving the app or switching off the radio. The QUIZ is not saved: each run
starts again at level 1, and what it learns of each sign (its need, the right
answers in a row) starts again too. The green LED lights
with each beep.

The keyer measures elements against the current speed: a press shorter than
2 units is a dot, longer is a dash. A press under 30 ms is taken as contact
bounce and ignored. A sign holds up to 10 elements, enough for SOS (9).

## On the radio

<img src="docs/demo.gif" alt="Learn CW running on the radio" width="260" align="right">

Version **1.0** on a real radio with F4HWN v7.0.0, through each screen in turn:

1. **HOME**, then **TABLE**. The highlighted A plays when the PTT is pressed, and
   the green LED lights with the beep.
2. **TREE**: keying A lights the path E → A.
3. **TRAIN**: "A A" is decoded.
4. **QUIZ**: a wrong answer for Y brings up `WRONG! ANSWER:` with the right
   pattern, then W gets `CORRECT!`. (In 1.1 the QUIZ starts with E and T.)

[Watch the video with sound](docs/learncw-demo.mp4) (28 s, MP4). The sound you
hear is the app's local beep only: 650 Hz while keying, 300 Hz for a wrong
answer and 1000 Hz for a right one.

<br clear="right">

![HOME, TABLE, TREE, TRAIN and QUIZ on the radio](docs/on-the-radio.jpg)

## Install

**From the UV Studio catalog (easiest):** Learn CW is listed in the
**Community** tab of the [UV Studio](https://armel.github.io/uvstudio/) Apps
view, in the Tools category. Pick it there and install it in a free slot.

**By hand:** download [`LearnCW.app`](LearnCW.app) from this repository, or
`LearnCW.zip` from the
[latest release](https://github.com/otaviozordan/learn-cw/releases/latest) and
unzip it (GitHub does not accept `.app` files as release attachments).

1. Use an F4HWN Fusion firmware with the app API level 3 or later (v7.0.0) on a
   UV-K1 or UV-K5 V3.
2. In [UV Studio](https://armel.github.io/uvstudio/), open **Apps**, choose
   **Install a .app** and select `LearnCW.app` (the complete file, with its
   assets).
3. On the radio, open the Apps menu (`F` + `7`) and start **Learn CW**.

## Project layout

| Path | What it is |
|---|---|
| [`LearnCW.app`](LearnCW.app) | The app, ready to install (code and assets) |
| [`LearnCW-User-Guide.pdf`](LearnCW-User-Guide.pdf) | The user guide (version 1.0) |
| [`source/`](source/) | The app's source: `learncw_app.c`, `gen_assets.py` (signs and texts), `build.sh`, `app.ld` |
| [`tools/screens.py`](tools/screens.py) | Makes the screenshots of `docs/screens/` with the firmware's emulator |
| [`docs/screens/`](docs/screens/) | The screenshots of this page |
| [`docs/`](docs/) | The demo on a real radio: GIF, video and photo |

## Build

The app builds like the official apps, from the folder `App/apps/learncw` of
the [firmware](https://github.com/armel/uv-k1-k5v3-firmware-custom), with
Python 3 and `arm-none-eabi-gcc` in `PATH`. Copy `source/` there, then:

```sh
cd App/apps/learncw
./build.sh
# Output: LearnCW.app
```

`gen_assets.py` writes the sign table, the QUIZ signs in learning order and
every text of the app into `learncw_assets.bin` (external flash) and
`learncw_assets.h`; `build.sh` compiles, links with `app.ld` and packs the app
with `../pack_app.py`. It stops if the code is over 4 KiB.

| Resource | Size |
|---|---:|
| Code, including BSS | **4,088 / 4,096 bytes** |
| Assets (signs, the QUIZ order and texts) | **2,514 / 3,840 bytes** |
| Saved settings | **2 bytes** |
| Complete `.app`, including the 64-byte header | **6,666 bytes** |

Built with xPack GNU Arm Embedded GCC 14.2.1, `-Os
-fno-inline-functions-called-once -fipa-pta`. Another compiler version may
change the code size: there are only 8 bytes left. The TABLE text pages of 1.0
were taken out to make room; the QUIZ keeps a byte a sign (its need and its
right answers in a row) to stay inside the 4 KiB.

### Screenshots

With the app built in the firmware tree, and the firmware built too
(`build/Fusion/f4hwn.fusion.elf`), `tools/screens.py` remakes every screenshot
of `docs/screens/` from a fixed key scenario. It runs the firmware's
`app_screenshot.py` and adds the PTT, which the app reads from its GPIO pin:

```sh
python3 -m venv venv && venv/bin/pip install unicorn pyelftools
venv/bin/python tools/screens.py <firmware>/App/apps
```

## Tested

Version 1.0 was tested on the author's Quansheng radio with F4HWN v7.0.0
([video](docs/learncw-demo.mp4)):

- the five screens and the keys `1` / `3`;
- the TABLE playback, with the LED lit during the beep;
- the TREE path lighting up;
- TRAIN decoding the PTT keying;
- the QUIZ right/wrong feedback, with its tones.

Version 1.1 was tested in the firmware's emulator only:

- every screen, in the screenshots above;
- the QUIZ, keyed by a script that reads the sign asked: answering 1 in 7
  wrong, it went from level 1 to level 4 (9 signs) in 91 questions, each miss
  asked again and then more often;
- the same with S always missed once: over 120 questions S came up about 30
  times, the signs answered right 5 times in a row 1 to 3 times each, and
  the newer signs in between;
- `8` stepping through the 10 levels and back to level 1.

## Limits

- The QUIZ asks only letters and numbers; punctuation and prosigns are in the
  table and are decoded in TREE and TRAIN.
- The QUIZ starts again at level 1 with each run; neither the level nor what
  it learns of each sign is saved.
- The TABLE has no Q codes, abbreviations or timing page (1.0 had them).
- The speed is the same for keying and playing; there is no Farnsworth spacing.
- The tone is fixed at 650 Hz.
- TRAIN keeps the last 36 characters, on two lines.
- USB keys and paddles are not supported: the key is the PTT.
