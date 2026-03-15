#include <iostream>
#include <vector>

int main() {
    int size;
    std::cin >> size;
    std::vector<int> arr(size);
    for(int i = 0; i < size; i++) {
        std::cin >> arr[i];
    }

    for(int i = size; i > 0; i--) {
        if(i != 1){
            std::cout << arr[i-1] << " ";
        }
        else{
            std::cout << arr[i-1] << "\n";
        }
    }
}