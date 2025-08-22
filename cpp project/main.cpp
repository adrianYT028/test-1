#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <stdexcept>
#include "json.hpp" // Make sure to have nlohmann's json.hpp in your include path

// Use the nlohmann namespace for convenience
using json = nlohmann::json;

// Function to convert a string from a given base to a long long (base 10)
long long stringToBase(const std::string& str, int base) {
    long long result = 0;
    long long power = 1;

    for (int i = str.length() - 1; i >= 0; i--) {
        int digit;
        if (str[i] >= '0' && str[i] <= '9') {
            digit = str[i] - '0';
        }
        else if (str[i] >= 'a' && str[i] <= 'z') {
            digit = str[i] - 'a' + 10;
        }
        else if (str[i] >= 'A' && str[i] <= 'Z') {
            digit = str[i] - 'A' + 10;
        }
        else {
            throw std::invalid_argument("Invalid character in number string");
        }

        if (digit >= base) {
            throw std::invalid_argument("Digit exceeds base");
        }

        if (i == str.length() - 1) {
            result += digit;
        }
        else {
            result += digit * power;
        }
        power *= base;
    }
    return result;
}

// Function to calculate the constant term 'C' using Lagrange Interpolation
long long solve_for_c(const std::string& json_string) {
    // 1. Parse the JSON data
    auto data = json::parse(json_string);
    int k = data["keys"]["k"];
    std::vector<std::pair<int, long long>> points;

    // 2. Decode X and Y values
    for (auto& element : data.items()) {
        if (element.key() != "keys") {
            int x = std::stoi(element.key());
            std::string y_str = element.value()["value"];
            int base = std::stoi(static_cast<std::string>(element.value()["base"]));
            long long y = stringToBase(y_str, base);
            points.push_back({ x, y });
        }
    }

    // We only need 'k' points
    points.resize(k);

    // 3. Find the secret (C) using Lagrange Interpolation for P(0)
    long double C = 0.0;

    for (size_t i = 0; i < points.size(); ++i) {
        long double numerator = 1.0;
        long double denominator = 1.0;

        for (size_t j = 0; j < points.size(); ++j) {
            if (i != j) {
                numerator *= -points[j].first;
                denominator *= (points[i].first - points[j].first);
            }
        }
        C += points[i].second * (numerator / denominator);
    }

    return static_cast<long long>(round(C));
}

int main() {
    // Sample Test Case 1
    std::string test_case_1 = R"(
    {
        "keys": { "n": 4, "k": 3 },
        "1": { "base": "10", "value": "4" },
        "2": { "base": "2", "value": "111" },
        "3": { "base": "10", "value": "12" },
        "6": { "base": "4", "value": "213" }
    })";

    // Sample Test Case 2
    std::string test_case_2 = R"(
    {
      "keys": { "n": 10, "k": 7 },
      "1": { "base": "6", "value": "13444211440455345511" },
      "2": { "base": "15", "value": "aed7015a346d63" },
      "3": { "base": "15", "value": "6aeeb69631c227c" },
      "4": { "base": "16", "value": "e1b5e05623d881f" },
      "5": { "base": "8", "value": "316034514573652620673" },
      "6": { "base": "3", "value": "2122212201122002221120200210011020220200" },
      "7": { "base": "3", "value": "20120221122211000100210021102001201112121" }
    })";

    try {
        long long c1 = solve_for_c(test_case_1);
        std::cout << "The constant 'C' for the first test case is: " << c1 << std::endl;

        long long c2 = solve_for_c(test_case_2);
        std::cout << "The constant 'C' for the second test case is: " << c2 << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
    }

    return 0;
}
