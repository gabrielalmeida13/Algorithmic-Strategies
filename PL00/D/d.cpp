#include <iostream>
#include <string>
#include <list>
#include <iterator> // Necessário para o std::next

int main(){
    std::list<int> l;
    l.push_back(0);
    auto it = l.begin(); 
    std::string order;

    while(std::cin >> order){
        if(order == "INSERT"){
            std::string direction;
            std::cin >> direction;
            int x;
            std::cin >> x;
            if(direction == "LEFT"){
                l.insert(it, x);
            } else {
                l.insert(std::next(it), x);
            }
        }
        else if(order == "MOVE"){
            std::string direction;
            std::cin >> direction;
            if(direction == "LEFT"){
                --it;
            } else {
                ++it;
            }
        }
    }

    for(int val : l){
        std::cout << val << "\n";
    }

    return 0;
}