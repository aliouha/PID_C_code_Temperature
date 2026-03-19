#ifndef PID_HPP
#define PID_HPP

class PID {
public:
    // Constructeur : Kp, Ki, Kd et temps d'échantillonnage en secondes
    PID(double kp, double ki, double kd, double dt);

    // Fonction principale de calcul
    double compute(double setpoint, double measure);

    // Fonctions de réglage
    void setOutputLimits(double min, double max);
    void setTunings(double kp, double ki, double kd);

private:
    double _kp, _ki, _kd;
    double _dt;
    double _integral;
    double _lastError;
    double _minOut, _maxOut;
};

#endif