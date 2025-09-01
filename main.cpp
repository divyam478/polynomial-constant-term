#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <cmath>

// Convert string number from given base to decimal
long long baseToDecimal(const std::string& value, int base) {
    long long result = 0;
    for (char c : value) {
        int digit;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'f') digit = 10 + (c - 'a');
        else if (c >= 'A' && c <= 'F') digit = 10 + (c - 'A');
        else digit = 0; // fallback
        result = result * base + digit;
    }
    return result;
}

// Lagrange interpolation to compute polynomial value at x0 given points (x,y)
double lagrangeInterpolation(const std::vector<double>& x, const std::vector<double>& y, double x0) {
    int n = x.size();
    double result = 0.0;
    for (int i = 0; i < n; i++) {
        double term = y[i];
        for (int j = 0; j < n; j++) {
            if (j != i)
                term *= (x0 - x[j]) / (x[i] - x[j]);
        }
        result += term;
    }
    return result;
}

int main() {
    // Example input (simulate JSON parsed data)
    int n = 4, k = 3;
    
    std::map<std::string, std::pair<int, std::string>> inputData = {
        {"1", {10, "4"}},
        {"2", {2, "111"}},
        {"3", {10, "12"}},
        {"6", {4, "213"}}
    };
    
    std::vector<double> x_vals, y_vals;

    // Assume y=0 (roots) for this example
    for (int i = 1; i <= n; i++) {
        std::string key = std::to_string(i);
        if (inputData.count(key)) {
            int base = inputData[key].first;
            std::string val = inputData[key].second;
            double x_dec = static_cast<double>(baseToDecimal(val, base));
            x_vals.push_back(x_dec);
            y_vals.push_back(0.0);
        }
    }

    // Use first k points
    x_vals.resize(k);
    y_vals.resize(k);

    // Calculate constant term by Lagrange interpolation at x=0
    double constantTermLagrange = lagrangeInterpolation(x_vals, y_vals, 0.0);

    // Calculate constant term by direct product (recommended)
    double constantTermDirect = 1.0;
    for (double root : x_vals) {
        constantTermDirect *= (-root);
    }

    std::cout << "Constant term (Lagrange interpolation): " << constantTermLagrange << std::endl;
    std::cout << "Constant term (direct product): " << constantTermDirect << std::endl;

    return 0;
}
