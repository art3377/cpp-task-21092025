#include <iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <bitset>

union FloatUnion {
    float f;
    uint32_t u;
};

// Function to print 32-bit IEEE 754 representation of a float number
void printFloatBits(float num) {
    FloatUnion fu;
    fu.f = num;

    std::bitset<32> bits(fu.u);
    std::cout << "IEEE 754 (float) representation: " << bits << std::endl;

    // Decode bits according to IEEE 754
    uint32_t sign = (fu.u >> 31) & 0x1;
    uint32_t exponent = (fu.u >> 23) & 0xFF;
    uint32_t mantissa = fu.u & 0x7FFFFF;

    std::cout << "Sign bit: " << sign << std::endl;
    std::cout << "Exponent bits: " << std::bitset<8>(exponent) << " (" << exponent << ")" << std::endl;
    std::cout << "Mantissa bits: " << std::bitset<23>(mantissa) << std::endl;

    // Show reconstructed value from bits: (-1)^sign * 1.mantissa * 2^(exponent-127)
    float reconstructed = std::ldexp(1.0f + mantissa / static_cast<float>(1 << 23), static_cast<int>(exponent) - 127);
    if (sign == 1) reconstructed = -reconstructed;
    std::cout << std::fixed << std::setprecision(10);
    std::cout << "Reconstructed float from bits (approx): " << reconstructed << std::endl;
}

int main() {
    // Constant n
    const int n = 3;

    // Create a float number of the form n.n, e.g. 3.3
    float num = static_cast<float>(n) + n / 10.0f;

    std::cout << "Created float number of the form n.n = " << num << std::endl;

    printFloatBits(num);

    // Check precision
    double num_double = static_cast<double>(num); // number in double precision
    float num_from_float = num;                    // number in float with possible precision loss

    double diff = std::fabs(num_double - num_from_float);

    std::cout << "Double precision value: " << std::setprecision(15) << num_double << std::endl;
    std::cout << "After conversion to float: " << std::setprecision(15) << num_from_float << std::endl;
    std::cout << "Absolute difference: " << std::setprecision(15) << diff << std::endl;

    // Analyze precision
    if (diff == 0.0) {
        std::cout << "The number is represented exactly in float format." << std::endl;
    } else {
        std::cout << "The number is NOT represented exactly in float format." << std::endl;
        std::cout << "Precision loss occurs due to the limited number of bits in the mantissa (23 bits)." << std::endl;
        std::cout << "As a result, fractional parts that cannot be exactly represented in binary are approximated." << std::endl;
    }

    return 0;
}
