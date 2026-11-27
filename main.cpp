#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <string>
#include <stdexcept>
#include <chrono>
#include <iomanip>

// Global vector to store the integer values
std::vector<unsigned int> values;

int main(int argc, char* argv[]) {
    int limit = 0; // Count limit for prime number generation

    if (argc == 1) {
        std::cout << "Enter the number of prime numbers to generate:";
        std::string input = "";
        std::getline(std::cin, input);

        if (input.empty()) {
            std::cerr << "Error: No input provided. Please enter a valid integer next time.\n";
            return 1;
        }

        try {
            limit = std::stoi(input);
        } catch (const std::invalid_argument&) {
            std::cerr << "Error: Invalid integer input: " << input << "\n";
            return 1;
        } catch (const std::out_of_range&) {
            std::cerr << "Error: Integer input out of range: " << input << "\n";
            return 1;
        }

    } else if (argc == 2) { // If a command line argument is provided, use it as the limit
        try {
            limit = std::stoi(argv[1]);
        } catch (const std::invalid_argument&) {
            std::cerr << "Error: Invalid integer argument: " << argv[1] << "\n";
            return 1;
        } catch (const std::out_of_range&) {
            std::cerr << "Error: Integer argument out of range: " << argv[1] << "\n";
            return 1;
        }
    } else {
        std::cerr << "Error: Too many arguments provided. Please provide only one positive integer argument.\n";
        return 1;
    }

    // Validate that the limit is a positive integer
    if (limit < 1) {
        std::cerr << "Error: Limit must be a positive integer.\n";
        return 1;
    }    

    values.clear(); // Clear the vector to ensure it's empty before generating new values

    // Add the first two prime numbers to the vector as they are special cases
    values.push_back(2);
    values.push_back(3);

    // We now add 2 to the last prime number in the vector to ensure we have a starting point for the next prime number search
    unsigned int testValue = values.back() + 2;

    // Get the starting time for performance measurement
    auto startTime = std::chrono::high_resolution_clock::now();
    // Generate prime numbers until we reach the limit
    while (values.size() < limit) {
        bool isPrime = true;
        for (unsigned int prime : values) {
            if (prime * prime > testValue) break; // No need to check beyond the square root
            if (testValue % prime == 0) {
                isPrime = false;
                break;
            }
        }
        if (isPrime) {
            values.push_back(testValue);
        }
        testValue += 2; // Check only odd numbers
    }
    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsedTime = endTime - startTime;


	std::sort(values.begin(), values.end());
	std::cout << "Values (sorted):\n";

    unsigned int column = 0;
	for (unsigned int value : values) {
		std::cout << std::setw(12) << value;
        if (++column % 10 == 0) {
            std::cout << "\n";
        }
	}

	std::cout << "\n\nCount: " << values.size()
		<< "\nSum: " << std::accumulate(values.begin(), values.end(), 0LL)
		<< "\n";
    std::cout << "Generated " << values.size() << " primes in " << elapsedTime.count() << " seconds.\n";
	return 0;
}
