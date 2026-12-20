#ifndef THAAT_SCALES_H
#define THAAT_SCALES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    THAAT_OFF = 0,
    THAAT_BILAVAL,   // Majeur (Sa Re Ga Ma Pa Dha Ni)
    THAAT_KHAMMAJ,   // Mixolydien (Sa Re Ga Ma Pa Dha ni)
    THAAT_KAFI,      // Dorien (Sa Re ga Ma Pa Dha ni)
    THAAT_ASAVARI,   // Mineur naturel (Sa Re ga Ma Pa dha ni)
    THAAT_BHAIRAVI,  // Phrygien (Sa re ga Ma Pa dha ni)
    THAAT_BHAIRAV,   // Double harmonique (Sa re Ga Ma Pa dha Ni)
    THAAT_KALYAN,    // Lydien (Sa Re Ga ma Pa Dha Ni)
    THAAT_MARWA,     // STRICT : PAS DE QUINTE / Pa (Sa re Ga ma Dha Ni)
    THAAT_PURVI,     // (Sa re Ga ma Pa dha Ni)
    THAAT_TODI,      // 10e Thaat (Sa re ga ma Pa dha Ni)
    THAAT_COUNT
} thaat_id_t;

typedef struct {
    const char *name;
    uint16_t    mask;       // Bit 0 = Sa (Do), Bit 7 = Pa (Quinte), Bit 11 = Ni (Si)
    uint8_t     note_count; // 7 pour les Thaats standards, 6 pour Marwa
} thaat_def_t;

/**
 * Retourne le nom court (pour l'écran OLED / interface FM-1) du Thaat.
 */
const char *thaat_get_name(thaat_id_t id);

/**
 * Vérifie si une note MIDI appartient au Thaat sélectionné (selon la tonique root 0..11).
 */
uint8_t thaat_is_note_allowed(uint8_t midi_note, uint8_t root, thaat_id_t id);

/**
 * Quantifie une note MIDI vers la note autorisée la plus proche dans le Thaat.
 * Pour THAAT_MARWA, le degré 7 (quinte / Pa) est strictement exclu et rabattu.
 */
uint8_t thaat_quantize_note(uint8_t midi_note, uint8_t root, thaat_id_t id);

#ifdef __cplusplus
}
#endif

#endif // THAAT_SCALES_H
