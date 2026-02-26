#include "FlightBus.hpp"
#include "MessageBuffer.hpp"
#include <iostream>

Joby::MessageBuffer<float, 10> altBuffer;

void onAltUpdate(const float& val) {
    altBuffer.push(val);
}

int main() {

    uint32_t myLastAltVersion = 0;
    float myCurrentAlt = 0;
    Joby::FlightBus::Altitude.registerListener(onAltUpdate);

    for (int i = 0; i < 20; ++i) {
        myCurrentAlt += 100;
        if (i < 10) {
            Joby::FlightBus::Altitude.Publish(myCurrentAlt, i);
        }
        if (Joby::FlightBus::Altitude.isStale(i, 3)) {
            std::cout << "[ALARM] Altitude Data is STALE! Last update at tick: " << Joby::FlightBus::Altitude.getLastTick() << std::endl;
        }
        else {
            std::cout << "System Healthy. Alt: " << myCurrentAlt << std::endl;
        }
    }

    while (!altBuffer.isEmpty()) {
        std::cout << "Processing from Buffer: " << altBuffer.pop() << std::endl;
    }

    return 0;
}