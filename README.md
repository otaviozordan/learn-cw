# Learn CW 1.0

Morse code reference and practice for the **UV-K1 / UV-K5 V3**, F4HWN Fusion
overlay **ABI 1 / API 2 or later**, built against F4HWN v7.0.0.

Learn CW **never transmits**. Every sound is the local beep from the speaker,
made the same way as the official CW Trainer (BK4829 tone generator on the
receive audio path). The app calls no TX or PA service, and the PTT is read only
as a contact, like a straight key.

**User guide (PDF):** [LearnCW-User-Guide.pdf](LearnCW-User-Guide.pdf), every
screen explained, with a learning path and troubleshooting.

## On the radio

<img src="docs/demo.gif" alt="Learn CW running on the radio" width="260" align="right">

The animation shows Learn CW running on a real radio with F4HWN v7.0.0. It goes
through each screen in turn:

1. **HOME**, then **TABLE**. The highlighted A plays when the PTT is pressed, and
   the green LED lights with the beep.
2. **TREE**: keying A lights the path E → A.
3. **TRAIN**: "A A" is decoded.
4. **QUIZ**: a wrong answer for Y brings up `WRONG! ANSWER:` with the right
   pattern, then W gets `CORRECT!` (1 of 2).

[Watch the video with sound](docs/learncw-demo.mp4) (28 s, MP4). The sound you
hear is the app's local beep only: 650 Hz while keying, 300 Hz for a wrong
answer and 1000 Hz for a right one.

<br clear="right">

![HOME, TABLE, TREE, TRAIN and QUIZ on the radio](docs/on-the-radio.jpg)

The sharp screenshots in the rest of this page were made with the firmware's
screenshot tool (`app_screenshot.py`), which runs the app with the radio's own fonts and
drawing code.

![Home screen](docs/home.png)

## Screens

The app opens on **HOME**. Keys `1` and `3` move through the five screens in a
loop: HOME, TABLE, TREE, TRAIN, QUIZ. Every screen shows its keys on the
bottom line, and `*` opens a help page for the screen.

### HOME

Two pages that teach the app: the keys (*How to use*) and the screens
(*The screens*). `UP` / `DOWN` switch between them.

| How to use | The screens |
|---|---|
| ![How to use](docs/home.png) | ![The screens](docs/home-screens.png) |

### TABLE

A reference of all 63 signs, on eight pages:

1. Letters A–R
2. Letters S–Z and numbers
3. Punctuation: `. , ? ' ! / ( ) & : ; = + - _ " $ @`
4. Prosigns: AR, AS, BT, KA, KN, SK, VE, HH, SOS
5. Q codes 1/2: QRA, QRK, QRM, QRN, QRO, QRP
6. Q codes 2/2: QRT, QRZ, QSB, QSL, QSO, QTH
7. Abbreviations: CQ, DE, K, R, TU, 73
8. Timing: dot, dash and the three gaps in units; 1 unit = 1200 / WPM ms

`UP` / `DOWN` turn the page. On the sign pages, `2` `4` `6` `8` move the
highlight and `PTT` plays the highlighted sign at the current speed.

| Letters | Prosigns | Q codes |
|---|---|---|
| ![Letters A-R](docs/table.png) | ![Prosigns](docs/table-prosigns.png) | ![Q codes](docs/table-qcodes.png) |

### TREE

The Morse tree of the letters, read from the top: a dot goes left, a dash goes
right. While you key with `PTT`, the path lights up one branch at a time. As
long as the PTT stays down, the tree shows where the element will land: past
two units the dot turns into a dash and the highlight moves to the right
branch. When the letter is complete, it is shown big in the top left corner and
its path stays lit.

The first three levels use the bold font; the fourth level (H V F L P J B X C Y
Z Q) uses the small font, as its letters are 8 pixels apart.

| At rest | PTT held after `.` | `.-.` keyed: R |
|---|---|---|
| ![Tree](docs/tree.png) | ![Tree while keying](docs/tree-keying.png) | ![Tree showing R](docs/tree-path.png) |

### TRAIN

Key freely with `PTT` and read what you sent. The top shows the last letter and
its pattern; the bar grows while the PTT is down, and the tick in its middle
marks the dot/dash threshold. The decoded text runs below, on two lines.

- A pause of 3 units ends the letter; a pause of 7 units adds a word space.
- HH (8 dots) deletes the last character.
- A pattern that matches no sign shows as `*`.
- `0` clears the text. TREE and TRAIN share the same text.

![Train](docs/train.png)

### QUIZ

The app shows a random letter or number (A–Z, 0–9); key it with `PTT`, or with
`SIDE1` (dot) and `SIDE2` (dash). A right answer gives a high beep (1000 Hz),
`CORRECT!` and a new sign; a wrong one gives a low beep (300 Hz), shows the
right pattern and plays it. `0` shows and plays the answer. The title bar
counts right answers and attempts.

| Asking | Right answer | Answer shown |
|---|---|---|
| ![Quiz](docs/quiz.png) | ![Correct](docs/quiz-correct.png) | ![Answer](docs/quiz-answer.png) |

### Help

`*` opens the help page of the current screen (TABLE, TREE, TRAIN or QUIZ).
Any key closes it.

![Quiz help](docs/help.png)

## Controls

| Key | HOME | TABLE | TREE / TRAIN | QUIZ |
|---|---|---|---|---|
| `1` / `3` | Previous / next screen | Same | Same | Same |
| `UP` / `DOWN` | Switch page | Turn the page | Speed (WPM) | Speed (WPM) |
| `2` `4` `6` `8` | — | Move the highlight | — | — |
| `PTT` | — | Play the highlighted sign | Straight key | Straight key |
| `SIDE1` / `SIDE2` | — | — | Dot / dash | Dot / dash |
| `0` | — | — | Clear the text | Show and play the answer |
| `*` | — | Help | Help | Help |
| `EXIT` | Leave the app | Back to HOME | Back to HOME | Back to HOME |

`UP` and `DOWN` follow the radio's navigation direction setting (`SET_NAV`), so
on some radios they work the other way round.

## Settings

| Setting | Range | Default |
|---|---|---|
| Speed | 5 to 30 WPM, steps of 1 | 10 WPM |
| Key tone | fixed | 650 Hz |
| Quiz tones | fixed | 1000 Hz right, 300 Hz wrong |

The speed is shown in the title bar and saved in the app's settings area
(2 bytes), so it is kept after leaving the app or switching off the radio.
The green LED lights with each beep.

The keyer measures elements against the current speed: a press shorter than
2 units is a dot, longer is a dash. A press under 30 ms is taken as contact
bounce and ignored. A sign holds up to 10 elements, enough for SOS (9).

## Install

**From the UV Studio catalog (easiest):** Learn CW is listed in the
**Community** tab of the [UV Studio](https://armel.github.io/uvstudio/) Apps
view, in the Tools category. Pick it there and install it in a free slot.

**By hand:** download [`LearnCW.app`](LearnCW.app) from this repository, or `LearnCW.zip`
from the [latest release](https://github.com/otaviozordan/learn-cw/releases/latest)
and unzip it (GitHub does not accept `.app` files as release attachments).

1. Use an F4HWN Fusion firmware with the app API (v7.0.0 or later) on a
   UV-K1 or UV-K5 V3.
2. In [UV Studio](https://armel.github.io/uvstudio/), open **Apps**, choose
   **Install a .app** and select `LearnCW.app` (the complete file, with its
   assets).
3. On the radio, open the Apps menu (`F` + `7`) and start **Learn CW**.

## Build

The source is in [`source/`](source/). It builds like the official apps, from
the folder `App/apps/learncw` of the
[firmware](https://github.com/armel/uv-k1-k5v3-firmware-custom), with Python 3
and `arm-none-eabi-gcc` in `PATH`:

```sh
cd App/apps/learncw
./build.sh
# Output: LearnCW.app
```

`gen_assets.py` writes the sign table and every text of the app into
`learncw_assets.bin` (external flash) and `learncw_assets.h`; `build.sh`
compiles, links with `app.ld` and packs the app with `../pack_app.py`. It stops
if the code is over 4 KiB.

| Resource | Size |
|---|---:|
| Code, including BSS | **4,092 / 4,096 bytes** |
| Assets (signs and texts) | **3,162 / 3,840 bytes** |
| Saved settings | **2 bytes** |
| Complete `.app`, including the 64-byte header | **7,318 bytes** |

Built with xPack GNU Arm Embedded GCC 14.2.1, `-Os`. Another compiler version
may change the code size: there are only 4 bytes left.

## Tested

Tested on the author's Quansheng radio with F4HWN v7.0.0. The
[video](docs/learncw-demo.mp4) shows the test:

- the five screens and the keys `1` / `3`;
- the TABLE playback, with the LED lit during the beep;
- the TREE path lighting up;
- TRAIN decoding the PTT keying;
- the QUIZ right/wrong feedback, with its tones.

## Limits

- The quiz asks only letters and numbers; punctuation and prosigns are in the
  table and are decoded in TREE and TRAIN.
- The speed is the same for keying and playing; there is no Farnsworth spacing.
- The tone is fixed at 650 Hz.
- TRAIN keeps the last 36 characters, on two lines.
- USB keys and paddles are not supported: the key is the PTT, or SIDE1 / SIDE2.
