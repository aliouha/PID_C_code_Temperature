#include "Thermocouple.hpp"

Thermocouple::Thermocouple(int sck, int cs, int so) 
    : _sensor(sck, cs, so) {}

void Thermocouple::begin() {
    // Le MAX6675 n'a pas besoin d'initialisation complexe, 
    // mais on pourrait ajouter des tests de continuité ici.
}

double Thermocouple::getTemperature() {
    double temp = _sensor.readCelsius();
    
    // Sécurité industrielle : vérification de la lecture
    if (isnan(temp)) {
        return -1.0; // Code erreur si sonde débranchée
    }
    return temp;
}