#include <vector>
#include <iostream>
#include <cmath>
#include <iomanip>

int main() {
    std::vector<double> sample_data = {392, 1396, 3056, 5332, 8224, 11756, 15904, 20676, 26104, 32160, 38836};
    int n = sample_data.size();
    std::vector<std::vector<double>> R(n, std::vector<double>(n, 0.0));

    for (int i = 0; i < n; i++) {
        double h = 10.0*(i+1)+0.5;
        R[i][0] = sample_data[i]/(h*h);
    }

    for (int k = 1; k < n; k++) {
        for (int i = k; i < n; i++) {
            double p = (double)(i + 1) / (i + 1 - k);
            R[i][k] = R[i][k-1] + (R[i][k-1] - R[i-1][k-1]) / (p - 1.0);
    }
}
    for (int i = 0; i < n; i++) {
        for (int k = 0; k <= i; k++) {
            std::cout << std::fixed << std::setprecision(5) << R[i][k] << "\t";
        }
        std::cout << '\n';
        }

    return 0;
}