# Embedded PID Temperature Control - Contrôle de Température PID Embarqué

## Description du Projet - Project Description

This project implements a professional-grade PID (Proportional-Integral-Derivative) controller in C++ for an industrial electric oven. It is designed to run on an ESP32 microcontroller using the PlatformIO ecosystem.

Ce projet implémente un régulateur PID (Proportionnel-Intégral-Dérivé) de classe industrielle en C++ pour un four électrique. Il est conçu pour fonctionner sur un microcontrôleur ESP32 via l'écosystème PlatformIO.

### De la Simulation à l'Implémentation - From Simulation to Implementation

This repository is the hardware evolution of the [Python Simulation Project](https://github.com/aliouha/pid-temperature-control). 
1. **Validation (Python):** The control logic and Anti-Windup parameters were first validated using a First-Order Plus Dead Time (FOPDT) mathematical model.
2. **Implementation (C++):** The validated logic was ported to C++ to handle real-time constraints, hardware interrupts, and physical sensor data acquisition.

Ce dépôt est l'évolution matérielle du projet de simulation Python. La logique de commande et l'Anti-Windup ont été validés sur un modèle mathématique avant d'être portés en C++ pour gérer les contraintes temps réel et l'acquisition de données physiques.

---

## Paramètres du Système - System Parameters

The controller is tuned based on the following physical constants identified during the simulation phase:
Le régulateur est réglé selon les constantes physiques identifiées lors de la phase de simulation :

| Paramètre | Symbole | Valeur | Description |
| :--- | :--- | :--- | :--- |
| Gain Proportionnel | Kp | 0.5 | Réponse à l'erreur actuelle |
| Gain Intégral | Ki | 0.05 | Élimination de l'erreur statique |
| Gain Dérivé | Kd | 0.1 | Anticipation des variations |
| Échantillonnage | Te | 1.0s | Période de calcul (Sample Time) |

---

## Matériel Choisi - Hardware Selection

| Composant | Référence | Rôle |
| :--- | :--- | :--- |
| Microcontrôleur | ESP32 DevKit V1 | Traitement du signal et logique PID |
| Capteur | MAX6675 + Thermocouple K | Mesure de température (Interface SPI) |
| Actionneur | Relais Statique (SSR) | Commande de puissance par PWM |

---

## Arborescence du Projet - Project Structure

```text
PID_C++_code_Temperature/
├── include/                
│   ├── PID.hpp             # Classe PID (Logique de calcul et Anti-Windup)
│   ├── Thermocouple.hpp    # Interface SPI pour le MAX6675
│   └── Config.hpp          # Définition des Pins et des constantes
├── src/                    
│   ├── PID.cpp             # Implémentation mathématique du régulateur
│   ├── Thermocouple.cpp    # Gestion de l'acquisition et des erreurs
│   └── main.cpp            # Boucle déterministe de contrôle temps réel
└── platformio.ini          # Configuration de l'environnement PlatformIO
```

---

## Installation et Utilisation - Setup and Usage

### Prérequis - Requirements
* Visual Studio Code
* Extension PlatformIO IDE

### Configuration - Installation
1. Cloner le dépôt :
   ```bash
   git clone [https://github.com/aliouha/Embedded-PID-Oven.git](https://github.com/aliouha/Embedded-PID-Oven.git)
   ```
2. Ouvrir le dossier sous VS Code.
3. Vérifier les branchements dans `include/Config.hpp`.

### Compilation et Flash - Build and Upload
1. Connecter le microcontrôleur en USB.
2. Lancer le **Build** (icône ✓ dans la barre d'état).
3. Lancer l'**Upload** (icône →).
4. Ouvrir le **Serial Monitor** (115200 baud) pour suivre la réponse du système.

---

## Sécurités Intégrées - Integrated Safety Features

* **Anti-Windup:** Prevents integral saturation during long heating phases. (Empêche la saturation de l'intégrale pendant les phases de chauffe prolongées).
* **Thermal Runaway Protection:** Automatic shutdown if the sensor is disconnected or if temperature limits are exceeded. (Coupure automatique en cas de déconnexion de sonde ou dépassement des limites thermiques).

---

## Auteur - Author

**Aliou Harber**
Master en Automatique et Informatique Industrielle
```