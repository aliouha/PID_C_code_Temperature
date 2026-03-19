#ifndef THERMOCOUPLE_HPP
#define THERMOCOUPLE_HPP

#include <Arduino.h>
#include <max6675.h> // Bibliothèque standard pour le MAX6675

class Thermocouple {
public:
    // Le constructeur prend les pins définis dans Config.hpp
    Thermocouple(int sck, int cs, int so);
    
    // Initialise le capteur
    void begin();
    
    // Retourne la température filtrée (Moyenne glissante)
    double getTemperature();

private:
    MAX6675 _sensor;
};

#endif