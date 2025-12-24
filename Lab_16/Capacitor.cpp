#include "Capacitor.h"

Capacitor::Capacitor(double cap, double volt, std::string mat)
    : capacitance(cap), maxVoltage(volt), materialType(mat) {
    std::cout << "  [Constructor] Створено: " << materialType 
              << " (" << capacitance << " uF, " << maxVoltage << " V)\n";
}

Capacitor::~Capacitor() {
    std::cout << "  [Destructor] Знищено: " << materialType << "\n";
}

void Capacitor::printInfo() const {
    std::cout << " -> " << materialType << ": " 
              << capacitance << " uF, " << maxVoltage << " V\n";
}