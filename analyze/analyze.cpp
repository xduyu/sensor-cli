#include "analyze.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

int ANALYZE(std::string PATH) {
    std::ifstream file(PATH);
    if (!file.is_open()) {
        std::cerr << "Can't read or open file: " << PATH << "\n";
        return 1;
    }

    std::string line;
    if (!std::getline(file, line)) {
        std::cerr << "File is empty\n";
        return 1;
    }

    int rows = 0;

    double sum_angle = 0.0, min_angle = std::numeric_limits<double>::max(), max_angle = std::numeric_limits<double>::lowest();
    double sum_temp = 0.0, min_temp = std::numeric_limits<double>::max(), max_temp = std::numeric_limits<double>::lowest();
    long long sum_batt = 0; int min_batt = std::numeric_limits<int>::max(), max_batt = std::numeric_limits<int>::lowest();
    long long sum_curr = 0; int min_curr = std::numeric_limits<int>::max(), max_curr = std::numeric_limits<int>::lowest();

    int high_temp_alerts = 0;
    int low_batt_alerts = 0; 

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string cell;

        try {
            std::getline(ss, cell, ',');
            double angle = std::stod(cell);

            std::getline(ss, cell, ',');
            double temp = std::stod(cell);

            std::getline(ss, cell, ',');
            int batt = std::stoi(cell);

            std::getline(ss, cell, ',');
            int curr = std::stoi(cell);

            sum_angle += angle;
            min_angle = std::min(min_angle, angle);
            max_angle = std::max(max_angle, angle);

            sum_temp += temp;
            min_temp = std::min(min_temp, temp);
            max_temp = std::max(max_temp, temp);

            sum_batt += batt;
            min_batt = std::min(min_batt, batt);
            max_batt = std::max(max_batt, batt);

            sum_curr += curr;
            min_curr = std::min(min_curr, curr);
            max_curr = std::max(max_curr, curr);

            if (temp > 80.0) high_temp_alerts++;
            if (batt < 15)   low_batt_alerts++;

            rows++;
        }
        catch (const std::exception&) {
            std::cerr << "Warning: skipped malformed row -> " << line << "\n";
        }
    }

    file.close();

    if (rows == 0) {
        std::cerr << "No valid data rows found\n";
        return 1;
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "=== SENSOR DATA REPORT (" << rows << " rows) ===\n";
    std::cout << "Joint Angle : avg = " << (sum_angle / rows) << " | min = " << min_angle << " | max = " << max_angle << "\n";
    std::cout << "Motor Temp  : avg = " << (sum_temp / rows) << " | min = " << min_temp << " | max = " << max_temp << "\n";
    std::cout << "Battery (%) : avg = " << (static_cast<double>(sum_batt) / rows) << " | min = " << min_batt << " | max = " << max_batt << "\n";
    std::cout << "Current (mA): avg = " << (static_cast<double>(sum_curr) / rows) << " | min = " << min_curr << " | max = " << max_curr << "\n";
    std::cout << "----------------------------------------\n";
    std::cout << "Alerts -> Overheat (>80C): " << high_temp_alerts
        << " | Low Battery (<15%): " << low_batt_alerts << "\n";

    return 0;
}
