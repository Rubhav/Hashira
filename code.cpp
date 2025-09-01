#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "json.hpp"

using json = nlohmann::json;

long long baseToDecimal(const std::string &value, int base) {
    long long result = 0;
    for (char digit : value) {
        int num;
        if (isdigit(digit)) num = digit - '0';
        else num = toupper(digit) - 'A' + 10;
        if (num >= base) throw std::invalid_argument("Invalid digit for base");
        result = result * base + num;
    }
    return result;
}

struct Root {
    long long value;
};

std::vector<Root> readRoots(const std::string &filename, int k) {
    std::ifstream file(filename);
    if (!file.is_open()) throw std::runtime_error("File not found");

    json j;
    file >> j;

    int n = j["keys"]["n"];
    int degree = k - 1;

    std::vector<Root> roots;
    for (int i = 1; i <= degree; i++) {
        std::string val = j[std::to_string(i)]["value"];
        int base = std::stoi(j[std::to_string(i)]["base"].get<std::string>());
        roots.push_back({ baseToDecimal(val, base) });
    }
    return roots;
}

long long computeConstant(const std::vector<Root>& roots, int degree) {
    long long product = 1;
    for (auto &r : roots) product *= r.value;
    if (degree % 2 != 0) product = -product; // (-1)^m
    return product;
}


int main() {
    try {
        std::string filename = "test.json"; // put your test case here
        int k;

        // Read k from file
        std::ifstream file(filename);
        json j;
        file >> j;
        k = j["keys"]["k"];

        int degree = k - 1;

        // Step 1: Decode roots
        std::vector<Root> roots = readRoots(filename, k);

        // Step 2: Compute constant
        long long c = computeConstant(roots, degree);

        // Step 3: Print result
        std::cout << "Constant term c = " << c << std::endl;

    } catch (std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    return 0;
}

