#include <vector>
#include <iostream>
#include <iomanip>
using namespace std;
int dimension = 30;
int bell_rings = 50; 

bool is_corner(int& i, int&j){return (i==0 && j==0) || (i==dimension-1 && j==0) || (i==0 && j==dimension-1) || (i==dimension-1 && j==dimension-1);}
bool is_edge(int& i, int&j){return (i==0 || j==0 || i==dimension-1 || j==dimension-1);}
bool is_centre(int& i, int&j){return !(is_edge(i,j) || is_corner(i,j));}

void disperse_corner_heat(double increment, int& i, int&j, vector<vector<double>>& grid){
    if (i==0 && j==0){ //00
        grid[i][j+1] += increment;
        grid[i+1][j] += increment;
    }
    else if (i==dimension-1 && j==0){ //0d
        grid[i][j+1] += increment;
        grid[i-1][j] += increment;
    }
    else if (i==0 && j==dimension-1){ //d0
        grid[i][j-1] += increment;
        grid[i+1][j] += increment;
        }
    else{ //dd
        grid[i-1][j] += increment;
        grid[i][j-1] += increment;
    }
}

void disperse_edge_heat(double increment, int& i, int&j, vector<vector<double>>& grid){
    if (i==0){ //0j
        grid[i+1][j] += increment;
        grid[i][j+1] += increment;
        grid[i][j-1] += increment;
    }
    else if (i==dimension-1){ //0d
        grid[i-1][j] += increment;
        grid[i][j+1] += increment;
        grid[i][j-1] += increment;
    }
    else if (j==0){ //d0
        grid[i][j+1] += increment;
        grid[i+1][j] += increment;
        grid[i-1][j] += increment;
        }
    else{ //dd
        grid[i][j-1] += increment;
        grid[i+1][j] += increment;
        grid[i-1][j] += increment;
    }
}

void disperse_centre_heat(double increment, int& i, int&j, vector<vector<double>>& grid){
    grid[i+1][j] += increment;
    grid[i-1][j] += increment;
    grid[i][j+1] += increment;
    grid[i][j-1] += increment;
}


void print_grid(vector<vector<double>>& grid){
    for (auto row : grid){
        for(auto& x : row){
            cout << std::left << std::setw(20) << x; 
        }
        cout << '\n';
    }
    cout << '\n';
}

vector<vector<double>> generate_heatmap(int& i, int& j){
    vector<vector<double>> probabilities(dimension, vector<double>(dimension, 0.0));
    probabilities[i][j] = 1.0;
    for (int b=0; b<bell_rings; b++){
        vector<vector<double>> new_probabilities(dimension, vector<double>(dimension, 0.0));
        for(int i=0; i<dimension; i++){
            for(int j=0; j<dimension;j++){
                if (probabilities[i][j] != 0){
                    if (is_corner(i,j)){
                        disperse_corner_heat(0.5*probabilities[i][j], i,j, new_probabilities);
                    }
                    else if (is_edge(i,j)){
                        disperse_edge_heat((1.0/3.0)*probabilities[i][j], i,j, new_probabilities);
                    }
                    else {
                        disperse_centre_heat(0.25*probabilities[i][j], i,j, new_probabilities);
                    }
                }
            }
        }
        probabilities.swap(new_probabilities);
    }
    return probabilities;
}


void invert(vector<vector<vector<double>>>& heat_maps){
    for (size_t k = 0; k < heat_maps.size(); ++k) {
        for (int i = 0; i < dimension; ++i) {
            for (int j = 0; j < dimension; ++j) {
                heat_maps[k][i][j] = (1-heat_maps[k][i][j]);
            }
        }
    }
}

vector<vector<double>> merge_heatmaps(const vector<vector<vector<double>>>& heat_maps) {
    vector<vector<double>> merged = heat_maps[0];

    //invert maps
    //multiply
    for (size_t k = 1; k < heat_maps.size(); ++k) {
        for (int i = 0; i < dimension; ++i) {
            for (int j = 0; j < dimension; ++j) {
                merged[i][j] *= heat_maps[k][i][j];
            }
        }
    }
    return merged;
}

double sum_grid(vector<vector<double>> grid){
    double sum = 0.0;
    for(int i=0; i<dimension; i++){
        for(int j=0; j<dimension; j++){
            sum += grid[i][j];
        }
    }
    return sum; 
}

int main() {            
    vector<vector<int>> grid(dimension, vector<int>(dimension,1));
    
    vector<vector<vector<double>>> heat_maps; 
    for(int i=0; i<dimension; i++){
        for(int j=0; j<dimension; j++){
            heat_maps.push_back(generate_heatmap(i,j)); //for each point
        }
    }

    for(auto& heatmap : heat_maps){
        //print_grid(heatmap);
    }

    invert(heat_maps);
    vector<vector<double>> merged = merge_heatmaps(heat_maps);
    print_grid(merged);
    cout << fixed << setprecision(16) << (sum_grid(merged)); 
    return 0; 
}