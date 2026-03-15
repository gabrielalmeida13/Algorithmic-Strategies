#include <iostream>
#include <algorithm>
#include <vector>

int find_best_path(std::vector<std::vector<int>>& matrix, int n_lines){
    for(int i = 1; i < n_lines; i++){
        for(int j = 0; j <= i; j++){
            if(j == 0){
                matrix[i][j] += matrix[i - 1][j];
            }
            else if(j == i){
                matrix[i][j] += matrix[i - 1][j - 1];
            }
            else{
                matrix[i][j] += std::max(matrix[i - 1][j - 1], matrix[i - 1][j]);
            }
        }
    }
    return 0;
}

int main(){

    int n_test_cases;
    std::cin >> n_test_cases;

    for(int i = 0; i < n_test_cases; i++){
        int n_lines;
        std::cin >> n_lines;
        std::vector<std::vector<int>> matrix(n_lines);
        for(int j = 0; j < n_lines; j++){
            matrix[j].resize(j + 1);
            for(int k = 0; k <= j; k++){
                std::cin >> matrix[j][k];
            }
        }
        find_best_path(matrix, n_lines);
        // Now let's find the bigger number in the matrix
        int best_path = 0;
        for(int i = 0; i < n_lines; i++){
            best_path = std::max(best_path, matrix[n_lines - 1][i]);
        }
        std::cout << best_path << std::endl;
    }

    return 0;
}