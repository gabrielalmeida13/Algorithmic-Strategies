#include <iostream>
#include <string>
#include <stack>
#include <sstream>

int main() {
    int line_number;
    if (!(std::cin >> line_number)) return 0;

    std::string dummy;
    std::getline(std::cin, dummy);

    for (int i = 0; i < line_number; i++) {
        std::stack<int> s;
        std::string line;
    
        if (std::getline(std::cin, line)) {
            std::stringstream ss(line);
            std::string input;

            while (ss >> input) {
                if (input == "+") {
                    int a = s.top(); 
                    s.pop();
                    int b = s.top(); 
                    s.pop();
                    s.push(b + a);
                }
                else if (input == "-") {
                    int a = s.top(); 
                    s.pop();
                    int b = s.top(); 
                    s.pop();
                    s.push(b - a);
                }
                else {
                    s.push(std::stoi(input));
                }
            }
            
            if (!s.empty()) {
                std::cout << s.top() << std::endl;
            }
        }
    }
    return 0;
}