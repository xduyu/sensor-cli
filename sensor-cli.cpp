#include <iostream>
#include <limits>
#include <string>
#include "sensor-cli.h"

int main() {
    while (true) {
        std::cout << "\n========================================\n"
            << "          SENSOR DATA CLI TOOL          \n"
            << "========================================\n"
            << "  [1] Generate CSV (500,000 rows)\n"
            << "  [2] Analyze CSV file\n"
            << "  [0] Exit\n"
            << "----------------------------------------\n"
            << "Select option: ";

        int input = 0;
        if (!(std::cin >> input)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "\n[!] Error: please enter a valid number.\n";
            continue;
        }

        if (input == 1) {
            std::cout << "\n[*] Generating 500,000 rows...\n";
            GENERATE(500000);
        }
        else if (input == 2) {
            std::cout << "\nEnter path to CSV file: ";
            std::string path;
            std::cin >> std::ws;
            std::getline(std::cin, path); 
            if (path.size() >= 2 && path.front() == '"' && path.back() == '"') {
                path = path.substr(1, path.size() - 2);
            }

            std::cout << "\n[*] Analyzing...\n";
            ANALYZE(path);
        }
        else if (input == 0) {
            std::cout << "\nGoodbye!\n";
            break;
        }
        else {
            std::cerr << "\n[!] Unknown option. Try, [2] or [0].\n";
        }
    }

    return 0;
}
