// Triangular Kingdom - Get the best score with pieces with 3 sides, pairing them up
// like domino, matching the sides to maximize the score.
// Each side has two integers and the match between to pieces equals an increment
// in the score of the sum of the two integers.

#include <iostream>
#include <vector>
#include <algorithm>
#include <array>

using namespace std;

struct Cell {
    int values[3];
    int orientation; // cima ou baixo
};

const int MAX_PIECES = 40;

std::vector<std::array<int,3>> pieces;
std::vector<bool> used;
std::array<std::array<Cell, MAX_PIECES>, MAX_PIECES> table; // this table will store each piece
std::array<std::array<bool, MAX_PIECES>, MAX_PIECES> occupied; // this table will store if the cell is occupied or not
std::array<std::array<bool, MAX_PIECES>, MAX_PIECES> blocked; 

int best_score = 0;

int calculate_score(int i, int j, int orientation, const std::array<int,3>& current_piece) {
    int score = 0;
    int matches = 0;
    // Check the adjacent cells and calculate the score based on the matching sides
    if(occupied[i][j]) {
        return -1; // No piece to match with
    }
    if(orientation == 0){
        // piece is pointing up
        // Check left side
        if(occupied[i][j-1]){
            Cell& left = table[i][j-1];
            if(left.orientation == 1){
                if(current_piece[0] == left.values[2] && current_piece[1] == left.values[1]){
                    score += current_piece[0] + current_piece[1];
                    matches++;
                }
                else{
                    // No match found
                    return -1;
                }
            }
        }
        // Check right side
        if(occupied[i][j+1]){
            Cell& right = table[i][j+1];
            if(right.orientation == 1){
                if(current_piece[1] == right.values[0] && current_piece[2] == right.values[2]){
                    score += current_piece[1] + current_piece[2];
                    matches++;
                }
                else{
                    // No match found
                    return -1;
                }
            }
        }
        // Check bottom side
        if(occupied[i+1][j]){
            Cell& bottom = table[i+1][j];
            if(bottom.orientation == 1){
                if(current_piece[2] == bottom.values[1] && current_piece[0] == bottom.values[0]){
                    score += current_piece[2] + current_piece[0];
                    matches++;
                }
                else{
                    // No match found
                    return -1;
                }
            }
        }
    }
    else {
        // piece is pointing down
        // Check left side
        if(occupied[i][j-1]){
            Cell& left = table[i][j-1];
            if(left.orientation == 0){
                if(current_piece[0] == left.values[1] && current_piece[2] == left.values[2]){
                    score += current_piece[0] + current_piece[2];
                    matches++;
                }
                else{
                    // No match found
                    return -1;
                }
            }
        }
        // Check right side
        if(occupied[i][j+1]){
            Cell& right = table[i][j+1];
            if(right.orientation == 0){
                if(current_piece[1] == right.values[1] && current_piece[2] == right.values[0]){
                    score += current_piece[1] + current_piece[2];
                    matches++;
                }
                else{
                    // No match found
                    return -1;
                }
            }
        }
        // Check top side
        if(occupied[i-1][j]){
            Cell& top = table[i-1][j];
            if(top.orientation == 0){
                if(current_piece[1] == top.values[2] && current_piece[0] == top.values[0]){
                    score += current_piece[1] + current_piece[0];
                    matches++;
                }
                else{
                    // No match found
                    return -1;
                }
            }
        }
    }

    if(matches == 0){
        // No matches found
        return -1;
    }
    return score;
}

void get_best_matching_score(int current_score, std::vector<bool>& used){
    best_score = std::max(best_score, current_score);
    
    int pieces_to_play = 0;
    for (size_t i = 0; i < pieces.size(); i++) {
        if (!used[i]) pieces_to_play++;
    }
    int max_potencial = pieces_to_play * 30;
    if(max_potencial + current_score <= best_score) return;

    std::vector<std::pair<int, int>> empty_neighbors;
    bool already_in_list[MAX_PIECES][MAX_PIECES] = {false};

    for(int j = 0; j < MAX_PIECES; j++){
        for(int k = 0; k < MAX_PIECES; k++){
            if(occupied[j][k]){
                int occupied_orientation = (j+k) % 2;
            
                if (occupied_orientation == 0) { // UP
                    if (!occupied[j][k-1] && !blocked[j][k-1] && !already_in_list[j][k-1]) { empty_neighbors.push_back({j, k-1}); already_in_list[j][k-1] = true; }
                    if (!occupied[j][k+1] && !blocked[j][k+1] && !already_in_list[j][k+1]) { empty_neighbors.push_back({j, k+1}); already_in_list[j][k+1] = true; }
                    if (!occupied[j+1][k] && !blocked[j+1][k] && !already_in_list[j+1][k]) { empty_neighbors.push_back({j+1, k}); already_in_list[j+1][k] = true; }
                } else { // DOWN
                    if (!occupied[j][k-1] && !blocked[j][k-1] && !already_in_list[j][k-1]) { empty_neighbors.push_back({j, k-1}); already_in_list[j][k-1] = true; }
                    if (!occupied[j][k+1] && !blocked[j][k+1] && !already_in_list[j][k+1]) { empty_neighbors.push_back({j, k+1}); already_in_list[j][k+1] = true; }
                    if (!occupied[j-1][k] && !blocked[j-1][k] && !already_in_list[j-1][k]) { empty_neighbors.push_back({j-1, k}); already_in_list[j-1][k] = true; }
                }
            }
        }
    }

    if (empty_neighbors.empty()) return;

    std::sort(empty_neighbors.begin(), empty_neighbors.end());

    int nj = empty_neighbors[0].first;
    int nk = empty_neighbors[0].second;
    int slot_orientation = (nj + nk) % 2;
    
    for (size_t i = 0; i < pieces.size(); i++){
        if (!used[i]){
            std::array<int, 3> p = pieces[i];
            for (int rot = 0; rot < 3; rot++) {
                std::array<int, 3> rodada;
                rodada[0] = p[2]; rodada[1] = p[0]; rodada[2] = p[1];
                
                int score = calculate_score(nj, nk, slot_orientation, rodada);
                if(score != -1){
                    table[nj][nk] = {rodada[0], rodada[1], rodada[2], slot_orientation};
                    occupied[nj][nk] = true;
                    used[i] = true;
                    
                    get_best_matching_score(current_score + score, used);
                    
                    occupied[nj][nk] = false;
                    used[i] = false;
                }
                p = rodada; 
            }
        }
    }

    blocked[nj][nk] = true;
    get_best_matching_score(current_score, used);
    blocked[nj][nk] = false;
}
/*
FIRST STRATEGY WITHOUT BACKTRACKING AND CONSIDERING DIRECT BEST OPTIONS ONLY (not viable)

int get_best_matching_score(){
    int best_score = 0;

    for (size_t i = 0; i < pieces.size(); i++) {
        int best_match = 0;
        int best_position[2] = {-1, -1};
        int best_orientation = -1;
        for (size_t j = 0; j < 100; j++){
            for (size_t k = 0; k < 100; k++){
                if (occupied[j][k]) {
                    // If the cell is occupied, we can try to match the sides
                    Cell& cell = table[j][k];

                    if(cell.orientation == 0){
                        std::array<int, 2> left_side = {cell.values[0], cell.values[1]};
                        std::array<int, 2> right_side = {cell.values[1], cell.values[2]};
                        std::array<int, 2> bottom_side = {cell.values[2], cell.values[0]};

                        std::array<int, 3> current_piece = {pieces[i][0], pieces[i][1], pieces[i][2]};
                        std::array<std::array<int, 2>, 3> current_sides = {
                            std::array<int, 2>{current_piece[0], current_piece[1]},
                            std::array<int, 2>{current_piece[1], current_piece[2]},
                            std::array<int, 2>{current_piece[2], current_piece[0]}
                        };

                        for (const auto& side : current_sides) {
                            if (side == std::array<int, 2>{left_side[1], left_side[0]}) {
                                best_match = max(best_match, side[0] + side[1]);
                                best_position[0] = j;
                                best_position[1] = k-1;
                                best_orientation = 1;
                            }
                            if (side == std::array<int, 2>{right_side[1], right_side[0]}) {
                                best_match = max(best_match, side[0] + side[1]);
                                best_position[0] = j;
                                best_position[1] = k+1;
                                best_orientation = 1;
                            }
                            if (side == std::array<int, 2>{bottom_side[1], bottom_side[0]}) {
                                best_match = max(best_match, side[0] + side[1]);
                                best_position[0] = j+1;
                                best_position[1] = k;
                                best_orientation = 1;
                            }
                        }
                    }
                    else if(cell.orientation){
                        std::array<int, 2> left_side = {cell.values[0], cell.values[1]};
                        std::array<int, 2> right_side = {cell.values[1], cell.values[2]};
                        std::array<int, 2> bottom_side = {cell.values[2], cell.values[0]};

                        std::array<int, 3> current_piece = {pieces[i][0], pieces[i][1], pieces[i][2]};
                        std::array<std::array<int, 2>, 3> current_sides = {
                            std::array<int, 2>{current_piece[0], current_piece[1]},
                            std::array<int, 2>{current_piece[1], current_piece[2]},
                            std::array<int, 2>{current_piece[2], current_piece[0]}
                        };

                        for (const auto& side : current_sides) {
                            if (side == std::array<int, 2>{left_side[1], left_side[0]}) {
                                best_match = max(best_match, side[0] + side[1]);
                                best_position[0] = j;
                                best_position[1] = k-1;
                                best_orientation = 0;
                            }
                            if (side == std::array<int, 2>{right_side[1], right_side[0]}) {
                                best_match = max(best_match, side[0] + side[1]);
                                best_position[0] = j;
                                best_position[1] = k+1;
                                best_orientation = 0;
                            }
                            if (side == std::array<int, 2>{bottom_side[1], bottom_side[0]}) {
                                best_match = max(best_match, side[0] + side[1]);
                                best_position[0] = j-1;
                                best_position[1] = k;
                                best_orientation = 0;
                            }
                        }
                    }
                    
                }
            }
        }
        table[best_position[0]][best_position[1]] = {pieces[i][0], pieces[i][1], pieces[i][2], best_orientation};
    }

    return best_score;
}

*/

int main(){
    // Each piece have 3 integers
    int a, b, c;
    int num_pieces = 0;
    while(std::cin >> a >> b >> c) {
        pieces.push_back({{a, b, c}});
    }

    used.resize(pieces.size(), false);

    for(size_t i = 0; i < pieces.size(); i++){

        // reset data
        for(size_t j = 0; j < MAX_PIECES; j++){
            for(size_t k = 0; k < MAX_PIECES; k++){
                occupied[j][k] = false;
                blocked[j][k] = false;
            }
        }

        for(size_t j = 0; j < used.size(); j++){
            used[j] = false;
        }
        table[MAX_PIECES/2][MAX_PIECES/2] = {pieces[i][0], pieces[i][1], pieces[i][2], 0}; // placing the first piece
        occupied[MAX_PIECES/2][MAX_PIECES/2] = true;
        used[i] = true;
        get_best_matching_score(0, used);
    }

    std::cout << best_score << std::endl;

    return 0;
}