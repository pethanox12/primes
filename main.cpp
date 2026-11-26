#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <string>
#include <stdexcept>

int main(int argc, char* argv[]) {
	if (argc < 2) {
		std::cerr << "Usage: " << argv[0] << " <integer> [integer ...]\n";
		return 1;
	}

	std::vector<int> values;
	try {
		for (int i = 1; i < argc; ++i) {
			std::size_t parsed = 0;
			int value = std::stoi(argv[i], &parsed);
			if (parsed != std::string(argv[i]).size()) {
				throw std::invalid_argument("not an integer");
			}
			values.push_back(value);
		}
	} catch (const std::exception&) {
		std::cerr << "Please provide only valid integers.\n";
		return 1;
	}

	std::sort(values.begin(), values.end());
	std::cout << "Values (sorted):";
	for (int value : values) {
		std::cout << ' ' << value;
	}
	std::cout << "\nCount: " << values.size()
		<< "\nSum: " << std::accumulate(values.begin(), values.end(), 0LL)
		<< "\n";
	return 0;
}
