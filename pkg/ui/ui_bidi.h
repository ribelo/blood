// UAX #9 bidirectional text for the native hosts that lay out their own lines (linux/text_linux.c
// draws them, linux/wgpu_linux.c measures them). The C twin of pkg/ui/tokens/bidi.blood: the same
// character classes and the same implicit rules (P2/P3, W1-W7, N1-N2, I1-I2), so a line is drawn in
// the order pkg/ui/field/offsets.blood places its carets. Explicit embeddings, overrides and
// isolates are not applied, as there. L1 and L2 belong to a line, not to a paragraph: the host
// applies them once it knows where its lines break.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "ui_ime.h"

// UAX #9 bidirectional classes, numbered as in ui.tokens.
enum {
    UI_BIDI_L   = 0,  // Strong left-to-right.
    UI_BIDI_R   = 1,  // Strong right-to-left.
    UI_BIDI_AL  = 2,  // Strong Arabic letter.
    UI_BIDI_EN  = 3,  // European number.
    UI_BIDI_AN  = 4,  // Arabic number.
    UI_BIDI_ES  = 5,  // European number separator.
    UI_BIDI_ET  = 6,  // European number terminator.
    UI_BIDI_CS  = 7,  // Common number separator.
    UI_BIDI_NSM = 8,  // Non-spacing mark.
    UI_BIDI_WS  = 9,  // Whitespace.
    UI_BIDI_ON  = 10, // Other neutral.
    UI_BIDI_BN  = 11, // Boundary neutral.
};

// The Arabic number signs that come before their digits.
static inline bool ui_bidi_is_an_prepend(uint32_t cp) {
    return (cp >= 0x0600u && cp <= 0x0605u) || cp == 0x06DDu || cp == 0x0890u || cp == 0x0891u || cp == 0x08E2u;
}

// The class of cp: ui.tokens.bidi_class, range for range.
static inline uint8_t ui_bidi_class(uint32_t cp) {
    if (cp < 0x80u) {
        if ((cp >= 0x41u && cp <= 0x5Au) || (cp >= 0x61u && cp <= 0x7Au)) return UI_BIDI_L;
        if (cp >= 0x30u && cp <= 0x39u) return UI_BIDI_EN;
        if (cp == 0x20u || cp == 0x09u || cp == 0x0Cu) return UI_BIDI_WS;
        if (cp == 0x2Bu || cp == 0x2Du) return UI_BIDI_ES;
        if (cp == 0x23u || cp == 0x24u || cp == 0x25u) return UI_BIDI_ET;
        if (cp == 0x2Cu || cp == 0x2Eu || cp == 0x2Fu || cp == 0x3Au) return UI_BIDI_CS;
        if (cp <= 0x08u || (cp >= 0x0Eu && cp <= 0x1Bu) || cp == 0x7Fu) return UI_BIDI_BN;
        return UI_BIDI_ON;
    }
    // Latin-1 Supplement.
    if (cp <= 0x00FFu) {
        if (cp == 0x00A0u) return UI_BIDI_CS;
        if (cp == 0x00ADu || cp <= 0x0084u || (cp >= 0x0086u && cp <= 0x009Fu)) return UI_BIDI_BN;
        if (cp >= 0x00A2u && cp <= 0x00A5u) return UI_BIDI_ET;
        if (cp == 0x00B0u || cp == 0x00B1u) return UI_BIDI_ET;
        if (cp == 0x00B2u || cp == 0x00B3u || cp == 0x00B9u) return UI_BIDI_EN;
        if (cp == 0x00AAu || cp == 0x00B5u || cp == 0x00BAu || (cp >= 0x00C0u && cp != 0x00D7u && cp != 0x00F7u)) {
            return UI_BIDI_L;
        }
        return UI_BIDI_ON;
    }
    // Combining Diacritical Marks.
    if (cp >= 0x0300u && cp <= 0x036Fu) return UI_BIDI_NSM;
    // Hebrew.
    if (cp >= 0x0590u && cp <= 0x05FFu) {
        if ((cp >= 0x0591u && cp <= 0x05BDu) || cp == 0x05BFu || cp == 0x05C1u || cp == 0x05C2u || cp == 0x05C4u ||
            cp == 0x05C5u || cp == 0x05C7u) {
            return UI_BIDI_NSM;
        }
        return UI_BIDI_R;
    }
    // Arabic.
    if (cp >= 0x0600u && cp <= 0x06FFu) {
        if (ui_bidi_is_an_prepend(cp) || (cp >= 0x0660u && cp <= 0x0669u) || cp == 0x066Bu || cp == 0x066Cu) {
            return UI_BIDI_AN;
        }
        if (cp >= 0x06F0u && cp <= 0x06F9u) return UI_BIDI_EN;
        if (cp == 0x0609u || cp == 0x060Au || cp == 0x066Au) return UI_BIDI_ET;
        if (cp == 0x060Cu) return UI_BIDI_CS;
        if ((cp >= 0x0610u && cp <= 0x061Au) || (cp >= 0x064Bu && cp <= 0x065Fu) || cp == 0x0670u ||
            (cp >= 0x06D6u && cp <= 0x06DCu) || (cp >= 0x06DFu && cp <= 0x06E4u) || cp == 0x06E7u ||
            cp == 0x06E8u || (cp >= 0x06EAu && cp <= 0x06EDu)) {
            return UI_BIDI_NSM;
        }
        if (cp == 0x0606u || cp == 0x0607u || cp == 0x060Eu || cp == 0x060Fu || cp == 0x06DEu || cp == 0x06E9u) {
            return UI_BIDI_ON;
        }
        return UI_BIDI_AL;
    }
    // Syriac, Arabic Supplement, Thaana, NKo, Samaritan, Mandaic, Arabic Extended-A/B.
    if (cp >= 0x0700u && cp <= 0x08FFu) {
        if (cp == 0x0711u || (cp >= 0x0730u && cp <= 0x074Au) || (cp >= 0x07A6u && cp <= 0x07B0u) ||
            (cp >= 0x07EBu && cp <= 0x07F3u) || cp == 0x07FDu || (cp >= 0x0816u && cp <= 0x0819u) ||
            (cp >= 0x081Bu && cp <= 0x0823u) || (cp >= 0x0825u && cp <= 0x0827u) ||
            (cp >= 0x0829u && cp <= 0x082Du) || (cp >= 0x0859u && cp <= 0x085Bu) ||
            (cp >= 0x0898u && cp <= 0x089Fu) || (cp >= 0x08CAu && cp <= 0x08E1u) || cp >= 0x08E3u) {
            return UI_BIDI_NSM;
        }
        if (cp >= 0x07F6u && cp <= 0x07F9u) return UI_BIDI_ON;
        if (ui_bidi_is_an_prepend(cp)) return UI_BIDI_AN;
        if (cp <= 0x07BFu || cp >= 0x0860u) return UI_BIDI_AL;
        return UI_BIDI_R;
    }
    // Mongolian free variation selectors (U+180E is BN in Unicode and excluded here) and
    // Combining Diacritical Marks Supplement.
    if ((cp >= 0x180Bu && cp <= 0x180Du) || cp == 0x180Fu || (cp >= 0x1DC0u && cp <= 0x1DFFu)) {
        return UI_BIDI_NSM;
    }
    // General Punctuation, spaces, bidi marks, super/subscripts, currency.
    if (cp >= 0x2000u && cp <= 0x20CFu) {
        if (cp <= 0x200Au || cp == 0x2028u || cp == 0x205Fu) return UI_BIDI_WS;
        if (cp == 0x200Bu || cp == 0x200Cu || cp == 0x200Du || cp == 0x2060u || (cp >= 0x202Au && cp <= 0x202Eu)) {
            return UI_BIDI_BN;
        }
        if (cp == 0x200Eu) return UI_BIDI_L;
        if (cp == 0x200Fu) return UI_BIDI_R;
        if (cp >= 0x2066u && cp <= 0x2069u) return UI_BIDI_ON;
        if (cp == 0x202Fu || cp == 0x2044u) return UI_BIDI_CS;
        if (cp == 0x2030u || cp == 0x2031u || (cp >= 0x20A0u && cp <= 0x20CFu)) return UI_BIDI_ET;
        if (cp == 0x207Au || cp == 0x207Bu || cp == 0x208Au || cp == 0x208Bu) return UI_BIDI_ES;
        if (cp == 0x2070u || (cp >= 0x2074u && cp <= 0x2079u) || (cp >= 0x2080u && cp <= 0x2089u)) return UI_BIDI_EN;
        return UI_BIDI_ON;
    }
    if (cp == 0x2212u) return UI_BIDI_ES;
    if (cp == 0x3000u) return UI_BIDI_WS;
    if (cp >= 0x20D0u && cp <= 0x20FFu) return UI_BIDI_NSM;
    // Hebrew and Arabic presentation forms.
    if (cp >= 0xFB1Du && cp <= 0xFDFFu) {
        if (cp == 0xFB1Eu) return UI_BIDI_NSM;
        if (cp == 0xFB29u) return UI_BIDI_ES;
        if (cp == 0xFD3Eu || cp == 0xFD3Fu || (cp >= 0xFBC0u && cp <= 0xFBC2u)) return UI_BIDI_ON;
        if (cp <= 0xFB4Fu) return UI_BIDI_R;
        return UI_BIDI_AL;
    }
    if (cp >= 0xFE70u && cp <= 0xFEFEu) return UI_BIDI_AL;
    if (cp == 0xFEFFu) return UI_BIDI_BN;
    // Variation Selectors and Combining Half Marks (before the 0xFE10..=0xFE6F ON range below).
    if ((cp >= 0xFE00u && cp <= 0xFE0Fu) || (cp >= 0xFE20u && cp <= 0xFE2Fu)) return UI_BIDI_NSM;
    // Supplementary right-to-left scripts.
    if ((cp >= 0x10800u && cp <= 0x10FFFu) || (cp >= 0x1E800u && cp <= 0x1EFFFu)) {
        if (cp >= 0x1EE00u && cp <= 0x1EEFFu) return UI_BIDI_AL;
        return UI_BIDI_R;
    }
    // Common neutral punctuation, symbols and emoji.
    if ((cp >= 0x2100u && cp <= 0x2BFFu) || (cp >= 0x3001u && cp <= 0x303Fu) || (cp >= 0xFE10u && cp <= 0xFE6Fu) ||
        (cp >= 0xFF01u && cp <= 0xFF0Fu) || (cp >= 0xFF1Au && cp <= 0xFF20u) || (cp >= 0xFF3Bu && cp <= 0xFF40u) ||
        (cp >= 0xFF5Bu && cp <= 0xFF65u) || cp == 0xFFFDu || (cp >= 0x1F000u && cp <= 0x1FAFFu)) {
        return UI_BIDI_ON;
    }
    // Tags (U+E0001, U+E0020..=U+E007F) are default-ignorable format scalars (`BN`).
    if (cp == 0xE0001u || (cp >= 0xE0020u && cp <= 0xE007Fu)) return UI_BIDI_BN;
    // Variation Selectors Supplement.
    if (cp >= 0xE0100u && cp <= 0xE01EFu) return UI_BIDI_NSM;
    return UI_BIDI_L;
}

// L1: whether cp takes the paragraph's level at the end of a line.
static inline bool ui_bidi_resets_at_line_end(uint32_t cp) {
    uint8_t c = ui_bidi_class(cp);
    return c == UI_BIDI_WS || c == UI_BIDI_BN || (cp >= 0x2066u && cp <= 0x2069u);
}

// Whether s holds a scalar that can take a right-to-left or numeric level (R, AL or AN). False for
// every ASCII, Latin, Greek, Cyrillic, Indic or CJK text, which needs none of the rest.
static inline bool ui_bidi_needed(const uint8_t *s, size_t len) {
    for (size_t i = 0u; i < len; i++) {
        uint8_t b = s[i];
        // The first UTF-8 byte of every such scalar: U+0590..U+0FFF, U+200F, U+FB1D..U+FEFE, U+10800 on.
        if (b < 0xD6u || (b > 0xE0u && b != 0xE2u && b != 0xEFu && b != 0xF0u)) continue;
        uint8_t c = ui_bidi_class(ui_utf8_scalar_at(s, len, i));
        if (c == UI_BIDI_R || c == UI_BIDI_AL || c == UI_BIDI_AN) return true;
    }
    return false;
}

// The end of the run of one level that starts at byte at. All of s is one run when levels is NULL.
static inline uint32_t ui_bidi_run_end(const uint8_t *levels, uint32_t at, uint32_t len) {
    if (!levels) return len;
    uint32_t end = at + 1u;
    while (end < len && levels[end] == levels[at]) end++;
    return end;
}

// Resolves the paragraph s[0..len] into levels[0..len], one embedding level (0, 1 or 2) a byte, and
// answers whether the paragraph is right-to-left. Every byte of a scalar holds the same level.
static inline bool ui_bidi_resolve(const uint8_t *s, size_t len, uint8_t *levels) {
    // P2/P3: the first strong scalar gives the paragraph its direction. A continuation byte is BN,
    // which every rule below steps over (X9), so it ends at the level of its scalar.
    bool rtl = false, strong = false;
    for (size_t i = 0u; i < len; i++) {
        uint8_t c = (s[i] & 0xC0u) == 0x80u ? (uint8_t)UI_BIDI_BN : ui_bidi_class(ui_utf8_scalar_at(s, len, i));
        levels[i] = c;
        if (!strong && (c == UI_BIDI_L || c == UI_BIDI_R || c == UI_BIDI_AL)) {
            strong = true;
            rtl = c != UI_BIDI_L;
        }
    }
    uint8_t sos = rtl ? UI_BIDI_R : UI_BIDI_L;

    // W1: a mark takes the class before it. W2: EN after an Arabic letter is AN. W3: AL is R.
    uint8_t prev = sos, last_strong = sos;
    for (size_t i = 0u; i < len; i++) {
        uint8_t c = levels[i];
        if (c == UI_BIDI_BN) continue;
        if (c == UI_BIDI_NSM) c = prev;
        prev = c;
        if (c == UI_BIDI_L || c == UI_BIDI_R || c == UI_BIDI_AL) last_strong = c;
        else if (c == UI_BIDI_EN && last_strong == UI_BIDI_AL) c = UI_BIDI_AN;
        levels[i] = c == UI_BIDI_AL ? (uint8_t)UI_BIDI_R : c;
    }

    // W4: one separator between two numbers of a kind joins them.
    prev = UI_BIDI_ON;
    for (size_t i = 0u; i < len; i++) {
        uint8_t c = levels[i];
        if (c == UI_BIDI_BN) continue;
        if ((c == UI_BIDI_ES && prev == UI_BIDI_EN) || (c == UI_BIDI_CS && (prev == UI_BIDI_EN || prev == UI_BIDI_AN))) {
            size_t j = i + 1u;
            while (j < len && levels[j] == UI_BIDI_BN) j++;
            if (j < len && levels[j] == prev) levels[i] = c = prev;
        }
        prev = c;
    }

    // W5: terminators on either side of EN are EN.
    bool by_en = false;
    for (size_t i = 0u; i < len; i++) {
        if (levels[i] == UI_BIDI_BN) continue;
        if (levels[i] == UI_BIDI_ET && by_en) levels[i] = UI_BIDI_EN;
        by_en = levels[i] == UI_BIDI_EN;
    }
    by_en = false;
    for (size_t i = len; i-- > 0u;) {
        if (levels[i] == UI_BIDI_BN) continue;
        if (levels[i] == UI_BIDI_ET && by_en) levels[i] = UI_BIDI_EN;
        by_en = levels[i] == UI_BIDI_EN;
    }

    // W6 needs no pass: the ES, ET and CS left over are neutral below. W7: EN after L is L.
    last_strong = sos;
    for (size_t i = 0u; i < len; i++) {
        if (levels[i] == UI_BIDI_L || levels[i] == UI_BIDI_R) last_strong = levels[i];
        else if (levels[i] == UI_BIDI_EN && last_strong == UI_BIDI_L) levels[i] = UI_BIDI_L;
    }

    // N1/N2: neutrals between two of one direction take it (a number counts as R), others take the
    // paragraph's. I1/I2: the class gives the level. BN takes the level before it.
    uint8_t base = rtl ? 1u : 0u, level = base, before = sos;
    for (size_t i = 0u; i < len;) {
        uint8_t c = levels[i];
        if (c == UI_BIDI_BN) {
            levels[i++] = level;
        } else if (c <= UI_BIDI_AN) {
            before = c == UI_BIDI_L ? UI_BIDI_L : UI_BIDI_R;
            level = c == UI_BIDI_R ? 1u : (c == UI_BIDI_L && !rtl ? 0u : 2u);
            levels[i++] = level;
        } else {
            size_t j = i + 1u;
            while (j < len && levels[j] > UI_BIDI_AN) j++;
            uint8_t after = j >= len ? sos : (levels[j] == UI_BIDI_L ? UI_BIDI_L : UI_BIDI_R);
            uint8_t dir = before == after ? before : sos;
            level = dir == UI_BIDI_R ? 1u : (rtl ? 2u : 0u);
            while (i < j) levels[i++] = level;
        }
    }
    return rtl;
}
