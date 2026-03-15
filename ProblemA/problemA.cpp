#include <iostream>
#include <vector>
#include <algorithm>

int checkFairness(std::vector<int> list){

    int n = list.size();
    for(int i : list){
            //std::cout << i << " ";
    }
    //std::cout << std::endl;

    int k = 0;
    bool found = false;
    while(k < n){
        int i = k + 1;
        int j = n - 1;

        while(i < j){
            //std::cout << "Checking: " << list[i] << " + " << list[k] << " == " << list[j] << std::endl;
            if(list[i] + list[k] + list[j] == 0){
                found = true;
                break;
            }
            else if(list[i] + list[k] + list[j] < 0){
                i++;
            }
            else{
                j--;
            }
        }

        if(found){
            break;
        }
        k++;
    }
    if(found){
        return 1;
    }
    else{
        return 0;
    }
}

int main(){
    int total = 0;

    while(std::cin >> total){
        std::vector<int> list;
        int num = 0;
        while(std::cin >> num){
            if(num == 0){
                break;
            }
            else{
                list.push_back(num);
            }
        }

        std::sort(list.begin(), list.end());
        int n = list.size();

        if(checkFairness(list)){
            std::cout << "Fair" << std::endl;
        }
        else{
            std::cout << "Rigged" << std::endl;
        }
    }
}