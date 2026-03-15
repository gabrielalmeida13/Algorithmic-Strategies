// We want to implement a simple program that receives two integers on a single line with a space in between from stdin
// The output should be the product of the two given numbers, followed by \n

#include <iostream>

int main() {
    int a, b;
    std::cin >> a >> b;
    std::cout << a * b << std::endl;
    return 0;
}