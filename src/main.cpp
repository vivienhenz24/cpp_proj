#include <iostream>
#include <string>

int main() {
    std::cout << "Hello, C++ World!" << std::endl;
    std::cout << "Your C++ workspace is ready!" << std::endl;
    
    // Demonstrate some C++17 features
    std::string message = "C++17 features available";
    std::cout << "Message: " << message << std::endl;
    
    // Structured bindings (C++17)
    auto [first, second] = std::make_pair(42, "test");
    std::cout << "First: " << first << ", Second: " << second << std::endl;
    
    return 0;
} 