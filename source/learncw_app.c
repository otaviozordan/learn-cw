/* Learn CW: Morse table, Morse tree, straight-key trainer and quiz.
 * Licensed under the Apache License, Version 2.0.
 * https://www.apache.org/licenses/LICENSE-2.0
 *
 * Screens, 1/3 cycle them:       HOME > TABLE > TREE > TRAIN > QUIZ
 *   HOME  : how to use the app (UP/DOWN: page). EXIT here quits.
 *   TABLE : every sign, Q codes, abbreviations, timing. UP/DOWN page,
 *           2/4/6/8 pick a sign, PTT plays it.
 *   TREE  : the letter tree (dot left, dash right). The path lights up as
 *           you key; holding the PTT shows the branch the press will take.
 *   TRAIN : the PTT is a straight key, signs are decoded into text.
 *   QUIZ  : key the letter or number shown.
 *   * shows the help of the screen, EXIT goes back to HOME, 0 clears the text
 *   (TREE, TRAIN) or shows the answer (QUIZ), UP/DOWN set the speed, SIDE1 sends
 *   a dot and SIDE2 a dash, HH (8 dots) deletes a character.
 *
 * RECEIVE ONLY. This app never transmits: it calls no TX service, the PTT is
 * read as a plain input (PB10, read only) and the beep is the resident local
 * tone (PA gain off, alarm route to the speaker), as CW Trainer uses it.
 */
#include <stdbool.h>
#include <stdint.h>
#include "../app_api.h"
#include "learncw_assets.h"

#define PTT_DOWN() (!((*(volatile const uint32_t *)0x50000410u) & (1u << 10)))

#define N_SYM    63
#define N_ALNUM  36       /* A-Z, 0-9: the quiz pool */
#define SYM_SIZE 6
#define HH_CODE  0x100u
#define MAX_EL   10
#define BAR_W    112      /* the press bar spans 4 units; a dash starts at 2 */
#define CFG_MAGIC 0xC7u

/* BK4819 REG_71 tone word, as CW Trainer computes it */
#define TONE(hz) ((uint16_t)(((hz) * 1353245u + 65536u) >> 17))
#define T_KEY  TONE(650u)
#define T_OK   TONE(1000u)
#define T_BAD  TONE(300u)

enum { SC_HOME, SC_TABLE, SC_TREE, SC_TRAIN, SC_QUIZ, N_SCREENS };
enum { Q_NONE, Q_OK, Q_BAD, Q_SHOWN };

typedef struct {
    char     l[4];    /* label, NUL padded */
    uint16_t c;       /* code */
} sym_t;

typedef struct {
    uint8_t first;    /* first sign, or text page when cols == 0 */
    uint8_t count;
    uint8_t cols;     /* 0 = text page */
} page_t;

static const page_t PAGES[] = {
    { 0, 18, 3}, {18, 18, 3}, {36, 18, 3}, {54, 9, 2},
    { 0,  0, 0}, { 1,  0, 0}, { 2,  0, 0}, { 3, 0, 0},
};
#define N_PAGES (sizeof(PAGES) / sizeof(PAGES[0]))

/* Morse tree: node n is the letter whose code is n (E = 2, T = 3, ...) */
static const char TREE[32] = "  ETIANMSURWDKGOHVF L PJBXCYZQ  ";

static const app_api_t *gA;
/* A local copy in each function stays in a register across the API calls,
 * instead of reloading the global before every call: smaller code. */
#define USE_A const app_api_t *const A = gA
static struct { uint8_t magic, wpm; } cfg;
static uint8_t  screen, hpage, page, sel, qres, hits, tries, tlen, barLen, target;
static bool     help, down, spaced, dirty, playPending;
static uint16_t code, lastCode, preview;
static uint32_t t0, tUp;
static sym_t    last;          /* last decoded sign */
static char     text[37];
static char     sb[STR_REC];   /* one asset string */

/* ---------------------------------------------------------------- helpers */

static uint32_t udiv(uint32_t n, uint32_t d) { return (uint32_t)gA->uidivmod(n, d); }
static uint32_t unitMs(void) { return udiv(1200u, cfg.wpm); }

static void getSym(uint8_t i, sym_t *s) { gA->asset_read(i * SYM_SIZE, s, SYM_SIZE); }

static const char *S(uint8_t id)
{
    USE_A;
    A->asset_read(STR_OFS + id * STR_REC, sb, STR_REC);
    return sb;
}

static uint8_t findSym(uint16_t c, sym_t *s)
{
    for (uint8_t i = 0; i < N_SYM; i++) {
        getSym(i, s);
        if (s->c == c)
            return i;
    }
    return 0xFF;
}

static uint8_t len(const char *s)
{
    uint8_t n = 0;
    while (s[n])
        n++;
    return n;
}

static char *u8s(char *p, uint8_t v)
{
    char d[3];
    uint8_t n = 0;
    do {
        uint8_t q = 0;
        while (v >= 10) { v -= 10; q++; }
        d[n++] = (char)('0' + v);
        v = q;
    } while (v);
    while (n)
        *p++ = d[--n];
    *p = 0;
    return p;
}

static uint8_t nEl(uint16_t c)
{
    uint8_t n = 0;
    while (c > 1) { c >>= 1; n++; }
    return n;
}

/* ------------------------------------------------------------------ sound */

/* Local beep only: keys the resident tone generator, never the PA. */
static void tone(bool on, uint16_t word)
{
    USE_A;
    A->bk_write(0x71u, on ? word : 0u);
    A->led(on);
}

static void playEl(uint32_t ms, uint16_t word)
{
    USE_A;
    tone(true, word);
    A->delay_ms(ms);
    tone(false, 0);
}

static void playCode(uint16_t c)
{
    USE_A;
    const uint32_t u = unitMs();
    for (int8_t i = nEl(c) - 1; i >= 0; i--) {
        playEl(((c >> i) & 1u) ? 3u * u : u, T_KEY);
        A->delay_ms(u);
    }
}

/* ---------------------------------------------------------------- drawing */

static void fill(uint8_t x, uint8_t y, uint8_t w, uint8_t h, bool inv)
{
    USE_A;
    for (uint8_t i = 0; i < w; i++)
        for (uint8_t j = 0; j < h; j++) {
            const uint8_t xx = x + i, yy = y + j;
            if (xx < 128 && yy < 56) {
                uint8_t *b = &A->fb[yy >> 3][xx];
                const uint8_t m = (uint8_t)(1u << (yy & 7));
                *b = inv ? (uint8_t)(*b ^ m) : (uint8_t)(*b | m);
            }
        }
}

/* small: dot 2, dash 5, gap 1, 3 px high. big: dot 3, dash 9, gap 2, 4 px. */
static void drawCode(uint16_t c, uint8_t x, uint8_t y, bool big)
{
    for (int8_t i = nEl(c) - 1; i >= 0; i--) {
        const uint8_t w = ((c >> i) & 1u) ? (big ? 9 : 5) : (big ? 3 : 2);
        fill(x, y, w, big ? 4 : 3, false);
        x += w + 1 + big;
    }
}

static void printN(const char *s, uint8_t n, uint8_t line)
{
    USE_A;
    char b[19];
    uint8_t i;
    for (i = 0; i < n && i < 18; i++)
        b[i] = s[i];
    b[i] = 0;
    A->print_normal(b, 0, 0, line);
}

/* "p/n" at the right of the status line */
static void frac(uint8_t p, uint8_t n, uint8_t x)
{
    USE_A;
    char s[8];
    char *e = u8s(s, p);
    *e++ = '/';
    u8s(e, n);
    A->print_tiny(s, x, 1, true, true);
}

/* A title and 6 lines of small text */
static void textPage(uint8_t id)
{
    USE_A;
    A->print_tiny(S(id), 0, 1, true, true);
    for (uint8_t r = 0; r < 6; r++)
        A->print_normal(S(id + 1 + r), 0, 0, r);
}

static uint8_t nodeX(uint8_t n, uint8_t lvl)
{
    return (uint8_t)(((2u * (n - (1u << lvl)) + 1u) * 64u) >> lvl);
}

/* Levels 1-3 in the bold font on text lines 0, 2 and 4; level 4, 8 px apart,
 * in the tiny font at the bottom. The path keyed so far is drawn thick and
 * its letters inverted. */
static void drawTree(void)
{
    USE_A;
    uint16_t hl = down ? preview : (code > 1 ? code : lastCode);
    while (nEl(hl) > 4)
        hl >>= 1;                       /* only letters are in the tree */
    const uint8_t hlv = nEl(hl);

    for (uint8_t n = 2; n < 32; n++) {
        const uint8_t lvl = nEl(n);
        const uint8_t x   = nodeX(n, lvl);
        const uint8_t top = lvl < 4 ? (lvl - 1u) * 16u : 48u;
        const bool on = lvl <= hlv && (hl >> (hlv - lvl)) == n;
        const char s[2] = {TREE[n], 0};

        if (lvl > 1) {                  /* edge from the parent's row */
            const uint8_t x0 = nodeX(n >> 1, lvl - 1);
            A->draw_line(A->fb, x0, top - 8, x, top - 2, true);
            if (on)
                A->draw_line(A->fb, x0 + 1, top - 8, x + 1, top - 2, true);
        }
        if (lvl < 4) {
            A->print_bold(s, x - 3, 0, top >> 3);
            if (on)
                fill(x - 3, top, 8, 8, true);
        } else {
            A->print_tiny(s, x - 1, top + 1, false, true);
            if (on)
                fill(x - 2, top, 5, 8, true);
        }
    }
    if (last.l[0])
        A->print_string(last.l, 0, 0, 0, 8);
}

static void render(void)
{
    USE_A;
    char s[8];

    A->display_clear();
    A->status_clear();

    if (help) {
        textPage(S_HELP + (screen - SC_TABLE) * 7u);
        A->draw_line(A->fb, 0, 48, 127, 48, true);
        A->print_tiny(S(S_MSG + 4), 0, 50, false, true);
        goto out;
    }

    if (screen != SC_TREE) {    /* footer: a rule, then the keys */
        A->draw_line(A->fb, 0, 48, 127, 48, true);
        A->print_tiny(S(S_LEGEND + screen), 0, 50, false, true);
    }

    if (screen == SC_HOME) {
        textPage(S_HOME + hpage * 7u);
        frac(hpage + 1, 2, 116);
    } else if (screen == SC_TABLE) {
        const page_t *p = &PAGES[page];
        A->print_tiny(S(S_TTITLE + page), 0, 1, true, true);
        frac(page + 1, N_PAGES, 116);

        if (!p->cols) {
            for (uint8_t r = 0; r < 6; r++)
                A->print_normal(S(S_TTEXT + p->first * 6u + r), 0, 0, r);
        } else {
            const uint8_t w = p->cols == 3 ? 42 : 64;
            uint8_t i = 0;
            for (uint8_t r = 0; i < p->count; r++) {
                for (uint8_t col = 0, x = 0; col < p->cols && i < p->count; col++, i++, x += w) {
                    sym_t sy;
                    getSym(p->first + i, &sy);
                    A->print_bold(sy.l, x, 0, r);
                    drawCode(sy.c, x + len(sy.l) * 7 + 3, r * 8 + 2, false);
                    if (i == sel)
                        fill(x, r * 8, w - 1, 8, true);
                }
            }
        }
    } else {
        A->print_tiny(S(S_STITLE + screen - SC_TREE), 0, 1, true, true);
        char *e = u8s(s, cfg.wpm);
        e[0] = 'W'; e[1] = 'P'; e[2] = 'M'; e[3] = 0;
        A->print_tiny(s, 104, 1, true, true);

        if (screen == SC_TREE) {
            drawTree();
            goto out;
        }

        /* press bar; the tick is where a press becomes a dash */
        if (barLen) {
            fill(8 + BAR_W / 2, 16, 1, 8, false);
            fill(8, 18, barLen, 4, false);
        }

        if (screen == SC_TRAIN) {
            if (last.l[0])
                A->print_string(last.l, 0, 30, 0, 8);
            drawCode(code > 1 ? code : lastCode, 34, 5, true);
            A->draw_line(A->fb, 0, 29, 127, 29, true);
            printN(text, tlen, 4);
            if (tlen > 18)
                printN(text + 18, tlen - 18, 5);
        } else {
            sym_t t;
            getSym(target, &t);
            frac(hits, tries, 60);
            A->print_normal(S(S_MSG), 0, 0, 0);
            A->print_string(t.l, 44, 84, 0, 8);
            fill(40, 0, 48, 16, true);
            drawCode(code > 1 ? code : (qres == Q_BAD ? lastCode : 1), 4, 28, true);
            if (qres != Q_NONE)
                A->print_bold(S(S_MSG + qres), 0, 127, 4);
            if (qres >= Q_BAD)
                drawCode(t.c, 4, 44, true);
        }
    }
out:
    for (uint8_t i = 0; i < 128; i++)   /* white on black title bar, last row blank */
        A->status_line[i] ^= 0x7F;
    A->blit_status();
    A->blit_full();
}

/* ------------------------------------------------------------------ logic */

static void addText(const char *s)
{
    while (*s) {
        if (tlen == 36) {
            for (uint8_t i = 0; i < 18; i++)
                text[i] = text[i + 18];
            tlen = 18;
        }
        text[tlen++] = *s++;
    }
    text[tlen] = 0;
}

static void newTarget(void)
{
    USE_A;
    uint8_t t;
    do {
        t = (uint8_t)(A->uidivmod(A->rand32(), N_ALNUM) >> 32);
    } while (t == target);
    target = t;
}

static void finishLetter(void)
{
    lastCode = code;

    if (screen != SC_QUIZ) {
        sym_t s;
        if (findSym(code, &s) == 0xFF) {
            s.l[0] = '*';
            s.l[1] = 0;
        }
        if (code == HH_CODE) {
            if (tlen)
                text[--tlen] = 0;
        } else {
            addText(s.l);
        }
        for (uint8_t i = 0; i < 4; i++)   /* no struct copy: there is no memcpy */
            last.l[i] = s.l[i];
        spaced = false;
    } else {
        sym_t t;
        getSym(target, &t);
        tries++;
        if (code == t.c) {
            hits++;
            qres = Q_OK;
            playEl(80, T_OK);
            newTarget();
        } else {
            qres = Q_BAD;
            playEl(250, T_BAD);
            playPending = true;
        }
    }

    code  = 1;
    dirty = true;
}

static bool keyer(void) { return screen >= SC_TREE; }

static bool onKey(uint8_t k)
{
    USE_A;
    const page_t *p = &PAGES[page];
    const int8_t dir = A->nav_dir(k);

    dirty = true;

    if (help) {                 /* any key closes the help */
        help = false;
        return true;
    }

    if (dir) {                  /* UP/DOWN scroll the content of the screen */
        if (screen == SC_HOME) {
            hpage ^= 1u;
        } else if (screen == SC_TABLE) {
            if (dir < 0)        /* DOWN: next page */
                page = (page + 1u == N_PAGES) ? 0 : page + 1u;
            else
                page = page ? page - 1u : N_PAGES - 1u;
            sel = 0;
        } else if (dir > 0 ? cfg.wpm < 30 : cfg.wpm > 5) {
            cfg.wpm += dir;     /* UP: faster */
        }
        return true;
    }

    switch (k) {
    case APP_KEY_EXIT:
        if (screen == SC_HOME)
            return false;
        screen = SC_HOME;
        break;
    case APP_KEY_STAR:
        if (screen != SC_HOME)
            help = true;
        break;
    case APP_KEY_1:             /* 1: previous screen, 3: next screen */
    case APP_KEY_3:
        if (k == APP_KEY_3)
            screen = (screen + 1u == N_SCREENS) ? 0 : screen + 1u;
        else
            screen = screen ? screen - 1u : N_SCREENS - 1u;
        tone(false, 0);
        down   = false;
        code   = 1;
        barLen = 0;
        qres   = Q_NONE;
        if (screen == SC_QUIZ)
            newTarget();
        break;
    case APP_KEY_2: if (sel >= p->cols) sel -= p->cols; break;
    case APP_KEY_8: if (sel + p->cols < p->count) sel += p->cols; break;
    case APP_KEY_4: if (sel) sel--; break;
    case APP_KEY_6: if (sel + 1 < p->count) sel++; break;
    case APP_KEY_0:
        if (screen == SC_QUIZ) {
            qres = Q_SHOWN;
            playPending = true;
        } else if (keyer()) {
            tlen = 0;
            text[0] = 0;
            last.l[0] = 0;
            lastCode = 1;
            spaced = true;
        }
        break;
    case APP_KEY_SIDE1:
    case APP_KEY_SIDE2:
        if (keyer() && !down) {
            const bool dash = (k == APP_KEY_SIDE2);
            const uint32_t u = unitMs();
            qres    = Q_NONE;
            barLen  = dash ? BAR_W * 3 / 4 : BAR_W / 4;
            preview = 1;
            render();
            playEl(dash ? 3u * u : u, T_KEY);
            if (nEl(code) < MAX_EL)
                code = (uint16_t)((code << 1) | dash);
            tUp = A->ticks_ms();
        }
        break;
    default:
        break;
    }
    return true;
}

/* ------------------------------------------------------------------- main */

__attribute__((section(".text.entry"), used))
void app_main(const app_api_t *api)
{
    if (!api || api->abi_major != APP_ABI_MAJOR || api->api_level < 2)
        return;
    gA = api;
    USE_A;

    A->cfg_load((uint8_t *)&cfg, sizeof(cfg));
    if (cfg.magic != CFG_MAGIC || (uint8_t)(cfg.wpm - 5) > 25) {
        cfg.magic = CFG_MAGIC;
        cfg.wpm   = 10;
    }

    /* Local tone setup, as CW Trainer: PA gain off, alarm route to speaker. */
    A->audio_path(false);
    A->prepare_tone();
    A->bk_write(0x70u, 0x9C00u);
    tone(false, 0);
    A->set_af(2u);
    A->delay_ms(20);
    A->audio_path(true);
    A->backlight_on();

    uint8_t kLast = APP_KEY_INVALID, kStable = APP_KEY_INVALID;
    bool pLast = false, ptt = false;
    uint32_t lastDraw = 0, lastService = 0;

    code   = 1;
    spaced = true;
    dirty  = true;

    for (;;) {
        const uint32_t now = A->ticks_ms();
        const uint32_t u   = unitMs();

        /* keypad: act once per press, after two equal reads */
        uint8_t k = A->get_key();
        if (k == APP_KEY_PTT)
            k = APP_KEY_INVALID;            /* the PTT is read below */
        if (k == kLast && k != kStable) {
            kStable = k;
            if (k != APP_KEY_INVALID) {
                A->backlight_on();
                if (!onKey(k))
                    break;
            }
        }
        kLast = k;

        /* PTT as a plain button, two equal reads */
        const bool pr = PTT_DOWN();
        if (pr == pLast)
            ptt = pr;
        pLast = pr;

        if (help || !keyer()) {
            if (ptt && !down) {
                down = true;
                A->backlight_on();
                if (!help && screen == SC_TABLE && PAGES[page].cols) {
                    sym_t s;
                    getSym(PAGES[page].first + sel, &s);
                    playCode(s.c);
                }
            } else if (!ptt) {
                down = false;
            }
        } else {
            if (ptt && !down) {
                down  = true;
                t0    = now;
                qres  = Q_NONE;
                tone(true, T_KEY);
                A->backlight_on();
                dirty = true;
            } else if (!ptt && down) {
                down = false;
                tone(false, 0);
                /* under 30 ms is contact bounce, not a dot */
                if (now - t0 >= 30u && nEl(code) < MAX_EL)
                    code = (uint16_t)((code << 1) | (now - t0 >= 2u * u));
                tUp   = now;
                dirty = true;
            }

            if (down) {
                const uint32_t b = udiv((now - t0) * (BAR_W / 4), u);
                barLen  = (uint8_t)(b > BAR_W ? BAR_W : b);
                preview = nEl(code) < MAX_EL
                        ? (uint16_t)((code << 1) | (now - t0 >= 2u * u)) : code;
                if (now - lastDraw >= 40u)
                    dirty = true;
            } else if (code > 1 && now - tUp >= 3u * u) {
                finishLetter();
            } else if (screen != SC_QUIZ && !spaced && tlen && now - tUp >= 7u * u) {
                addText(" ");
                spaced = true;
                dirty  = true;
            }
        }

        if (dirty) {
            dirty    = false;
            lastDraw = now;
            render();
            if (playPending) {
                sym_t t;
                playPending = false;
                getSym(target, &t);
                A->delay_ms(400);
                playCode(t.c);
            }
        }

        if (now - lastService >= 100u) {
            lastService = now;
            A->backlight_update();
        }

        A->cfg_save((const uint8_t *)&cfg, sizeof(cfg));   /* free when unchanged */
        A->delay_ms(5);
    }

    /* Restore RX audio, as CW Trainer does. The loader then waits for every
     * key and the PTT to be released before it returns to the radio. */
    tone(false, 0);
    A->audio_path(false);
    A->bk_write(0x70u, 0);
    A->set_af(APP_AF_MUTE);
    A->tones_off_rx();
}
