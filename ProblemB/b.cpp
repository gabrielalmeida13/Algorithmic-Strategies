#include <iostream>
#include <array>

std::array<std::array<int, 400>, 400> table;

int chess(int x, int y, int moves){
    int val = 0;
    if (moves < 0){
        return 0;
    }
    if (table[x+200][y+200] == 0){
        table[x+200][y+200] = 1;
        val = 1;
    }
    // We must use recursion to simulate the possibilities of each horse
    return val + chess(x + 2, y + 1, moves - 1) + chess(x + 2, y - 1, moves - 1) + chess(x - 2, y + 1, moves - 1) + chess(x - 2, y - 1, moves - 1) + chess(x + 1, y + 2, moves - 1) + chess(x + 1, y - 2, moves - 1) + chess(x - 1, y + 2, moves - 1) + chess(x - 1, y - 2, moves - 1);
}

int main(){
    int total = 0;
    int horses_num = 0;
    std::cin >> horses_num;
    while(horses_num--){
        int x, y, moves;
        std::cin >> x >> y >> moves;
        total += chess(x, y, moves);
    }
    std::cout << total << std::endl;
}