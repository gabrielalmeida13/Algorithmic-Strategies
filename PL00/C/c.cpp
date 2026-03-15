#include <iostream>
#include <vector>
#include <algorithm>

int main(){
    // We must read all integers until EOF and put them in a sorted array
    std::vector<int> vec;
    int input;
    while(std::cin >> input){
        vec.push_back(input);
    }
    std::sort(vec.begin(), vec.end());
    for(int i = 0; i < vec.size(); i++){
        std::cout << vec[i] << std::endl;
    }
}