#include <iostream>
#include <string>
#include <set>

int main(){
    std::multiset<int> shoe_sizes;
    std::string command;
    while (std::cin >> command) {
        if (command == "ADD") {
            int size;
            std::cin >> size;
            shoe_sizes.insert(size);
        }
        else if (command == "REQUEST"){
            int size;
            std::cin >> size;
            auto it = shoe_sizes.find(size);
            if (it != shoe_sizes.end()) {
                shoe_sizes.erase(it);
                std::cout << size << std::endl;
            } else {
                it = shoe_sizes.upper_bound(size);
                if (it != shoe_sizes.end()) {
                    std::cout << *it << std::endl;
                    shoe_sizes.erase(it);
                } else {
                    std::cout << "impossible" << std::endl;
                }
            }
        }
    }
}