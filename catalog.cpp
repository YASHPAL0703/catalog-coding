#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <cmath>
#include <nlohmann/json.hpp>
using json = nlohmann::json;

int toDecimal(const std::string &val, int base) {
    int result = 0;
    for (char ch : val) {
        int digit = (ch >= '0' && ch <= '9') ? ch - '0' : ch - 'A' + 10;
        result = result * base + digit;

        
    }
    return result;
}

double lagrange(const std::map<int, int> &points, double x) {
    double res = 0.0;
    int size = points.size();
    auto it = points.begin();
    
    for (int i = 0; i < size; ++i) {
        auto it_i = std::next(points.begin(), i);
        double xi = it_i->first;
        double yi = it_i->second;

        double term = yi;
        
        for (int j = 0; j < size; ++j) {
            if (j == i) continue;
            auto it_j = std::next(points.begin(), j);
            double xj = it_j->first;

            term *= (x - xj) / (xi - xj);
            
        }
        
        res += term;
    }
    
    return res;
}

int main() {
    std::ifstream inputFile("data.json");
        if (!inputFile.is_open()) {
            std::cerr << "Can't open file\n";
             return 1;
        }
    json jsonData;
    inputFile >> jsonData;
    inputFile.close();

    std::map<int, int> valMap;
    
    for (auto &item : jsonData.items()) {
        if (item.key() == "keys") continue;
        
            int xVal = std::stoi(item.key());
            
            int baseVal = std::stoi(item.value()["base"].get<std::string>());
            
            std::string yValStr = item.value()["value"].get<std::string>();
            
            int yVal = toDecimal(yValStr, baseVal);
            
            valMap[xVal] = yVal;
            
    }


  double xQuery = 5;
  double yResult = lagrange(valMap, xQuery);
    
        
    std::cout << "Polynomial value at x = " << xQuery << " : " << yResult << std::endl;
    
    
    return 0;
}
