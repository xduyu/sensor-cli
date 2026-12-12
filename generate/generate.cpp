#include "generate.h"
#include "fstream"
#include <filesystem>
#include <iostream>
#include <random>

int GENERATE(int ROWS_COUNT) {
	std::filesystem::path dir_path = "../build_csv";
	std::error_code ec;
	std::filesystem::create_directories(dir_path, ec);

	std::ofstream file(dir_path / "data.csv");
	if (!file.is_open()) {
		std::cerr << "Can't read or open file\n";
		return 1;
	}

	std::random_device rd;
	std::mt19937 gen(rd());

	std::uniform_int_distribution<int> dist_battary(1, 100);       
	std::uniform_int_distribution<int> dist_ma(500, 3000);
	std::uniform_real_distribution<double> dist_real(0.0, 100.0);
	std::uniform_real_distribution<double> dist_angle(0.0, 135.0);

	file << "joint_angle,motor_temp,battery_pct,current_ma\n";

	const int rows_count = ROWS_COUNT;
	for (int i = 1; i <= rows_count; ++i) {
		double col1_joint_angle = dist_angle(gen);
		double col2_motor_temp = dist_real(gen);
		int col3_battary_pct = dist_battary(gen);
		int col4_current_ma = dist_ma(gen);

		file << col1_joint_angle << "," << col2_motor_temp << "," << col3_battary_pct << "," << col4_current_ma << "\n";
	}

	file.close();
	std::cout << "Success! Done " << rows_count << " rows.\n";
	return 0;

}