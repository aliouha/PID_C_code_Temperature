#include <Arduino.h>
#include "Config.hpp"
#include "PID.hpp"
#include "Thermocouple.hpp"

// --- Instanciation des objets ---
PID ovenPID(PID_KP, PID_KI, PID_KD, SAMPLE_TIME_S);
Thermocouple sensor(PIN_SPI_SCK, PIN_SPI_CS, PIN_SPI_SO);

// Variables de contrôle
double setpoint = 180.0; // Température cible : 180°C
double currentTemp = 0.0;
double powerOutput = 0.0;

void setup() {
    Serial.begin(115200);
    
    // Configuration de la sortie puissance (Relais Statique)
    pinMode(PIN_SSR_OUT, OUTPUT);
    digitalWrite(PIN_SSR_OUT, LOW); // Sécurité au démarrage

    // Configuration des limites du PID (0 à 100%)
    ovenPID.setOutputLimits(0, 100);

    Serial.println("--- SYSTEME DE CONTROLE FOUR ELECTRIQUE ---");
    Serial.println("Initialisation du PID et du Capteur...");
}

void loop() {
    static uint32_t lastMillis = 0;
    uint32_t currentMillis = millis();

    // Boucle de régulation à intervalle fixe (100ms)
    if (currentMillis - lastMillis >= (SAMPLE_TIME_S * 1000)) {
        lastMillis = currentMillis;

        // 1. Lecture de la température
        currentTemp = sensor.getTemperature();

        // 2. Sécurité : Vérification du capteur
        if (currentTemp < 0 || currentTemp > 300.0) { // Exemple de limite à 300°C
            digitalWrite(PIN_SSR_OUT, LOW); // COUPURE D'URGENCE
            Serial.println("ERREUR CRITIQUE : Capteur défectueux ou Surchauffe !");
            return; 
        }

        // 3. Calcul du PID
        powerOutput = ovenPID.compute(setpoint, currentTemp);

        // 4. Commande de puissance (PWM logicielle pour SSR)
        // Note: Pour un SSR, on utilise souvent une PWM lente ou un cycle On/Off
        analogWrite(PIN_SSR_OUT, (powerOutput * 255) / 100);

        // 5. Monitoring (Format CSV pour le Serial Plotter de VS Code)
        Serial.print("Consigne:"); Serial.print(setpoint);
        Serial.print(",Temp:"); Serial.print(currentTemp);
        Serial.print(",Puissance:"); Serial.println(powerOutput);
    }
}