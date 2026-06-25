#include <iostream>
#include <vector>

using namespace std;

#include <vector>
#include <string>

std::vector<std::string> tiles = {     
    "blank",      
    "red",        
    "orange",     
    "yellow",
    "green",      
    "light blue", 
    "dark blue",  
    "purple",     
    "pink",       
    "white",    
    "black"       
};

struct Slider{
    int colour, capacity;
    vector<pair<int,int>> coords;
};

void load_lvl_42(vector<vector<int>>& grid, vector<Slider>& sliders, vector<vector<int>>& slider_grid){
    grid[0][0] = 3; grid[0][1] = 7; grid[0][4] = 4;
    grid[1][0] = 8; grid[1][2] = 7; grid[1][3] = 6;
    grid[2][3] = 4;
    grid[3][0] = 4; grid[3][3] = 1; grid[3][4] = 3;
    grid[4][0] = 1; grid[4][2] = 6;
    grid[5][0] = 1; grid[5][2] = 3;
    grid[6][2] = 3; grid[6][3] = 8;

    sliders = {
        {7, 2, {{0, 2}, {0, 3}}},                   // Purple
        {8, 2, {{1, 4}, {2, 4}}},                   // Pink
        {4, 3, {{2, 0}, {2, 1}, {2, 2}}},           // Green
        {5, 1, {{3, 2}}},                           // Light Blue
        {1, 4, {{4, 1}, {5, 1}, {6, 1}, {6, 0}}},   // Red (L-Shape)
        {3, 4, {{4, 3}, {4, 4}, {5, 4}, {6, 4}}}    // Yellow (Inverted L-Shape)
    };

    for (int i = 0; i < sliders.size(); i++) {
        for (const pair<int,int>& coord : sliders[i].coords) {
            slider_grid[coord.first][coord.second] = i+1; 
        }
    }
}

void print_vector(vector<vector<int>>& v){
    for (vector<int>  vec: v){
        for (int x : vec){
            cout << x << ' ';
        }
        cout << '\n';
    }
}

void translate_vector(vector<vector<int>>& v){
    for (vector<int>  vec: v){
        for (int x : vec){
            cout << tiles[x] << ' ';
        }
        cout << '\n';
    }
}

bool can_move(const vector<vector<int>>& grid, const vector<vector<int>>& slider_grid, const Slider& curr_slider,const int slider_id, const int& dy, const int& dx){
    for (const pair<int,int> coord : curr_slider.coords){
        int next_y = coord.first + dy;
        int next_x = coord.second + dx;

        if (next_x <0 || next_x >= grid[0].size()){
            //cout << "side edge of map\n";
            return false;
        }
        if (next_y < 0 || next_y >= grid.size()){
            //cout << "top edge of map\n";
            return false;
        }
        if ((grid[next_y][next_x] != curr_slider.colour) && (grid[next_y][next_x] != 0)){
            //cout << "obstruction, hit a cat \n";
            return false;
        }
        if ((slider_grid[next_y][next_x] != slider_id+1) && (slider_grid[next_y][next_x] != 0)){
            //cout << "obstruction, hit another slider \n";
            return false;
        }
    }
    return true;
};



struct Moves{
    int SliderId;
    pair<int,int> dydx;
};

vector<Moves> get_possible_moves(const vector<vector<int>>& grid, const vector<vector<int>>& slider_grid, const vector<Slider>& sliders){
    vector<Moves> possible_moves;

    vector<pair<int,int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int i=0; i<sliders.size(); i++){
        for (pair<int,int> dydx : directions){
            if (can_move(grid,slider_grid, sliders[i], i, dydx.first, dydx.second)){
               possible_moves.push_back({i, dydx});
            }
        }
    } 
    return possible_moves;
};

void print_moves(const vector<Moves>& possible_moves, const vector<Slider>& sliders) {
    if (possible_moves.empty()) {
        cout << "No moves available!\n";
        return;
    }

    cout << "--- Possible Moves (" << possible_moves.size() << ") ---\n";
    
    for (const Moves& move : possible_moves) {
        int color_id = sliders[move.SliderId].colour;
        string color_name = tiles[color_id];

        string direction;
        if (move.dydx == make_pair(-1, 0)) {
            direction = "Up";
        } else if (move.dydx == make_pair(1, 0)) {
            direction = "Down";
        } else if (move.dydx == make_pair(0, -1)) {
            direction = "Left";
        } else if (move.dydx == make_pair(0, 1)) {
            direction = "Right";
        } else {
            direction = "Unknown";
        }
        cout << "Slider " << move.SliderId << " (" << color_name << ") can move " << direction << '\n';
    }
    cout << "------------------------\n";
}

int main(){
    std:: cout << "Enter size\n";
    int m,n;
    cin >> m >> n;

    vector<vector<int>> grid(m, vector<int>(n, 0));
    vector<vector<int>> slider_grid(m, vector<int>(n, 0));
    vector<Slider> sliders;
    load_lvl_42(grid, sliders, slider_grid);
    print_vector(grid);

    vector<Moves> possible_moves = get_possible_moves(grid, slider_grid, sliders);
    print_moves(possible_moves, sliders);
    return 0;
}