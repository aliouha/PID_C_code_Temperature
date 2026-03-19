#ifndef CONFIG_HPP
#define CONFIG_HPP

// --- Paramètres de Régulation (issus de la simulation Python) ---
#define PID_KP         0.5   // Gain Proportionnel
#define PID_KI         0.05  // Gain Intégral
#define PID_KD         0.1   // Gain Dérivé
#define SAMPLE_TIME_S  1.0   // Période d'échantillonnage (Te = 1 seconde)

// --- Configuration Matérielle (Pins) ---

// SORTIE PUISSANCE
#define PIN_SSR_OUT    25    // [OUTPUT] Signal PWM vers le Relais Statique (SSR) pour piloter la résistance

// BUS SPI (Lecture du capteur MAX6675)
#define PIN_SPI_SO     19    // [INPUT]  MISO (Master In Slave Out) : Réception des données du thermocouple
#define PIN_SPI_CS     23    // [OUTPUT] Chip Select : Sélection du module MAX6675 par le microcontrôleur
#define PIN_SPI_SCK    5     // [OUTPUT] Serial Clock : Horloge de synchronisation générée par le microcontrôleur

#endif