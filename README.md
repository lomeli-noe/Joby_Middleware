# Joby FlightBus Middleware

A C++ middleware implementation for the Joby flight management system, providing real-time communication and data management capabilities for aircraft systems.

## Features

- **FlightBus**: Publish-subscribe messaging system for flight data
- **Topic Management**: Handle altitude, speed, and other flight parameters
- **Message Buffering**: Thread-safe message queuing with configurable capacity
- **Diagnostic System**: Monitor system health and data staleness
- **Listener Registration**: Event-driven architecture for real-time updates

## Project Structure

```
├── include/
│   ├── FlightBus.hpp          # Main flight bus interface
│   ├── Topic.hpp              # Topic definition and management
│   ├── MessageBuffer.hpp       # Generic message buffer template
│   └── DiagnosticSystem.hpp    # System health monitoring
├── src/
│   ├── FlightBus.cpp          # FlightBus implementation
│   └── main.cpp               # Example usage
└── README.md
```

## Building

```bash
g++ -std=c++17 -I./include src/*.cpp -o main
```

## Usage

```cpp
#include "FlightBus.hpp"
#include "MessageBuffer.hpp"

// Create a message buffer for altitude data
Joby::MessageBuffer<float, 10> altBuffer;

// Register a listener for altitude updates
void onAltUpdate(const float& val) {
    altBuffer.push(val);
}

int main() {
    // Subscribe to altitude updates
    Joby::FlightBus::Altitude.registerListener(onAltUpdate);
    
    // Publish altitude data
    Joby::FlightBus::Altitude.Publish(1000.0, 0);
    
    // Check for stale data
    if (Joby::FlightBus::Altitude.isStale(0, 3)) {
        std::cout << "Data is stale!" << std::endl;
    }
    
    return 0;
}
```

## Requirements

- C++17 or later
- g++ or compatible compiler

## License

Joby Aviation
