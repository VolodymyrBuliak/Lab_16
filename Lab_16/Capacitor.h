#ifndef CAPACITOR_H
#define CAPACITOR_H

#include <string>
#include <iostream>

class Capacitor {
private:
    double capacitance;       
    double maxVoltage;        
    std::string materialType; 

public:
    Capacitor(double cap, double volt, std::string mat);
    ~Capacitor();

    void printInfo() const;
};

#endif