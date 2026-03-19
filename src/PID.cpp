#include "PID.hpp"

// Constructeur : Initialisation des paramètres
PID::PID(double kp, double ki, double kd, double dt) 
    : _kp(kp), _ki(ki), _kd(kd), _dt(dt), _integral(0), _lastError(0), _minOut(0), _maxOut(100) {}

// Algorithme PID avec Anti-Windup
double PID::compute(double setpoint, double measure) {
    double error = setpoint - measure;

    // 1. Terme Proportionnel
    double Pout = _kp * error;

    // 2. Terme Intégral avec calcul discret
    _integral += error * _dt;
    double Iout = _ki * _integral;

    // 3. Terme Dérivé (Variation de l'erreur)
    double derivative = (error - _lastError) / _dt;
    double Dout = _kd * derivative;

    // Calcul de la sortie totale
    double output = Pout + Iout + Dout;

    // --- ANTI-WINDUP & SATURATION ---
    // Si la sortie dépasse les limites du PWM (0-100%), 
    // on sature la sortie ET on bloque l'intégrale pour éviter l'emballement.
    if (output > _maxOut) {
        output = _maxOut;
        _integral -= error * _dt; // On annule l'ajout précédent
    } else if (output < _minOut) {
        output = _minOut;
        _integral -= error * _dt; // On annule l'ajout précédent
    }

    _lastError = error;
    return output;
}

// Permet de limiter la puissance (ex: 0 à 100%)
void PID::setOutputLimits(double min, double max) {
    if (min >= max) return;
    _minOut = min;
    _maxOut = max;
}

// Permet de changer les gains pendant que le four tourne
void PID::setTunings(double kp, double ki, double kd) {
    _kp = kp;
    _ki = ki;
    _kd = kd;
}