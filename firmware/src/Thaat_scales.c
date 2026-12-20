#include "thaat_scales.h"

/*
 * Encodage des 12 demi-tons par rapport à Sa (bit 0) :
 *  0: Sa  (C)  -> (1U << 0)
 *  1: re  (Db) -> (1U << 1)
 *  2: Re  (D)  -> (1U << 2)
 *  3: ga  (Eb) -> (1U << 3)
 *  4: Ga  (E)  -> (1U << 4)
 *  5: Ma  (F)  -> (1U << 5)
 *  6: ma  (F#) -> (1U << 6)
 *  7: Pa  (G)  -> (1U << 7)   <-- QUINTE (strictement 0 dans THAAT_MARWA)
 *  8: dha (Ab) -> (1U << 8)
 *  9: Dha (A)  -> (1U << 9)
 * 10: ni  (Bb) -> (1U << 10)
 * 11: Ni  (B)  -> (1U << 11)
 */
#define N(semi) (1U << (semi))

static const thaat_def_t s_thaats[THAAT_COUNT] = {
    [THAAT_OFF]      = { "OFF",      0x0FFF, 12 },
    [THAAT_BILAVAL]  = { "BILAVAL",  N(0)|N(2)|N(4)|N(5)|N(7)|N(9)|N(11), 7 },
    [THAAT_KHAMMAJ]  = { "KHAMMAJ",  N(0)|N(2)|N(4)|N(5)|N(7)|N(9)|N(10), 7 },
    [THAAT_KAFI]     = { "KAFI",     N(0)|N(2)|N(3)|N(5)|N(7)|N(9)|N(10), 7 },
    [THAAT_ASAVARI]  = { "ASAVARI",  N(0)|N(2)|N(3)|N(5)|N(7)|N(8)|N(10), 7 },
    [THAAT_BHAIRAVI] = { "BHAIRAVI", N(0)|N(1)|N(3)|N(5)|N(7)|N(8)|N(10), 7 },
    [THAAT_BHAIRAV]  = { "BHAIRAV",  N(0)|N(1)|N(4)|N(5)|N(7)|N(8)|N(11), 7 },
    [THAAT_KALYAN]   = { "KALYAN",   N(0)|N(2)|N(4)|N(6)|N(7)|N(9)|N(11), 7 },
    /* Règle stricte Marwa : bit 7 (Pa / quinte) volontairement absent */
    [THAAT_MARWA]    = { "MARWA",    N(0)|N(1)|N(4)|N(6)|     N(9)|N(11), 6 },
    [THAAT_PURVI]    = { "PURVI",    N(0)|N(1)|N(4)|N(6)|N(7)|N(8)|N(11), 7 },
    [THAAT_TODI]     = { "TODI",     N(0)|N(1)|N(3)|N(6)|N(7)|N(8)|N(11), 7 },
};

const char *thaat_get_name(thaat_id_t id) {
    if (id >= THAAT_COUNT) return "OFF";
    return s_thaats[id].name;
}

uint8_t thaat_is_note_allowed(uint8_t midi_note, uint8_t root, thaat_id_t id) {
    if (id == THAAT_OFF || id >= THAAT_COUNT) return 1;
    uint8_t deg = (uint8_t)((midi_note - (root % 12) + 12) % 12);
    return (s_thaats[id].mask & (1U << deg)) ? 1 : 0;
}

uint8_t thaat_quantize_note(uint8_t midi_note, uint8_t root, thaat_id_t id) {
    if (id == THAAT_OFF || id >= THAAT_COUNT) return midi_note;

    uint16_t mask = s_thaats[id].mask;
    uint8_t  r    = root % 12;
    uint8_t  deg  = (uint8_t)((midi_note - r + 12) % 12);

    // Déjà dans la gamme
    if (mask & (1U << deg)) {
        return midi_note;
    }

    // Recherche du degré autorisé le plus proche (±1, ±2, ... ±6 demi-tons)
    // En cas d'égalité (ex. Pa=7 entre ma=6 et Dha=9 dans Marwa -> distance 1 vs 2),
    // ma (F#) gagne automatiquement car on est à -1 demi-ton de Pa.
    for (int offset = 1; offset <= 6; offset++) {
        uint8_t down = (uint8_t)((deg - offset + 12) % 12);
        if (mask & (1U << down)) {
            return (midi_note >= offset) ? (uint8_t)(midi_note - offset) : midi_note;
        }
        uint8_t up = (uint8_t)((deg + offset) % 12);
        if (mask & (1U << up)) {
            return (midi_note + offset <= 127) ? (uint8_t)(midi_note + offset) : midi_note;
        }
    }

    return midi_note;
}
