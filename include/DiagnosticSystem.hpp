#pragma once
#include "MessageBuffer.hpp"
#include <iostream>

namespace Joby {

class DiagnosticSystem {
private:
    Joby::MessageBuffer<float, 5> m_logBuffer;

public:
    // This is the Callback function that will be registered
    // Hint: In C++, it's easier to make this 'static' or use a lambda
    static void onDataReceived(const float& val); 

    void processLogs() {
        // Drain the buffer and print "Writing to Black Box: [val]"
        while (!m_logBuffer.isEmpty()) {
            std::cout << "Writing to Black Box: " << m_logBuffer.pop() << std::endl;
        }
    }
};

}