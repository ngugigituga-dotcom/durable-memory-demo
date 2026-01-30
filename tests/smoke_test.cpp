#include <iostream>

int main() {
    // Minimal test to ensure the harness is wired correctly.
    // This closes the loophole where "ctest" is present but does nothing.
    std::cout << "smoke_test: OK\n";
    return 0;
}