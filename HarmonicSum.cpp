#include <iostream>
#include <iomanip>  // для управления форматом вывода

int main() {
    double sum = 0.0;
    for (int n = 1; n <= 10000; ++n) {
        sum += 1.0 / n;
    }
    std::cout << std::fixed << std::setprecision(10);
    std::cout << "Sum of 1/n for n from 1 to 10000: " << sum << std::endl;
    return 0;
}