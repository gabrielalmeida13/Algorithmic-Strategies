#include <iostream>
#include <string>
#include <unordered_map>

int main(){
    std::unordered_map<int, int> inventory;
    std::string command;
    while (std::cin >> command){
        if(command == "ADD"){
            int id, quantity;
            std::cin >> quantity >> id;
            inventory[id] += quantity;
        }
        else if(command == "REM"){
            int id, quantity;
            std::cin >> quantity >> id;
            if(inventory[id] >= quantity){
                inventory[id] -= quantity;
            } else {
                std::cout << "removal refused" << std::endl;
            }
        }
        else if(command == "QUERY"){
            int id;
            std::cin >> id;
            std::cout << inventory[id] << std::endl;
        }
    }
}