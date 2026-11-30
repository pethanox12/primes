#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <string>
#include <stdexcept>
#include <chrono>
#include <iomanip>
#include <fstream>
#include <thread>
#include <mutex>
#include <unistd.h>  // For sleep_for
#include <atomic>  // For atomic operations

// Global vector to store the integer values
std::vector<unsigned int> values;
// Mutex to protect access to the values vector
std::mutex valuesMutex;
// Atomic flag to indicate when prime generation is complete
std::atomic<bool> generationComplete(false);

// Function to generate prime numbers up to a specified count
void GeneratePrimes(unsigned int limit) {
    std::lock_guard<std::mutex> lock(valuesMutex);
    values.clear(); // Clear the vector to ensure it's empty before generating new values

    // Add the first two prime numbers to the vector as they are special cases
    values.push_back(2);
    values.push_back(3);

    // We now add 2 to the last prime number in the vector to ensure we have a starting point for the next prime number search
    unsigned int testValue = values.back() + 2;

    // Generate prime numbers until we reach the count limit
    while (values.size() < limit) {
        bool isPrime = true;

        for (unsigned int prime : values) {
            if (prime * prime > testValue) break; // No need to check beyond the square root
            if (testValue % prime == 0) {
                isPrime = false;
                break;
            }
        }

        // If the number is prime, add it to the vector
        if (isPrime) {
            values.push_back(testValue);
        }

        // Increment by 2 to check only odd numbers, as even numbers greater than 2 are not prime
        testValue += 2;
    }

    generationComplete = true; // Indicate that prime generation is complete
}

// Main function to handle user input and initiate prime number generation
int main(int argc, char* argv[]) {
    int limit = 10000; // Default count limit for prime number generation

    if (argc == 1) {
        std::cout << "Enter the number of prime numbers to generate [" << limit << "]:";
        std::string input = "";
        std::getline(std::cin, input);

        if (input.empty()) {
            std::cerr << "Error: No input provided, using default limit.\n";
        } else {
            try {
                limit = std::stoi(input);
            } catch (const std::invalid_argument&) {
                std::cerr << "Error: Invalid integer input: \"" << input << "\"\n";
                return 1;
            } catch (const std::out_of_range&) {
                std::cerr << "Error: Integer input out of range: " << input << "\n";
                return 1;
            }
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

    // Validate that the final limit is a positive integer
    if (limit < 1) {
        std::cerr << "Error: Limit must be a positive integer.\n";
        return 1;
    }    
    
    // This isn't accurate for timing the prime generation since the thread may not have completed yet, but it will give us a rough estimate of the time taken to start the thread.
    auto startTime = std::chrono::high_resolution_clock::now();

    // Generate prime numbers up to the specified limit
    //GeneratePrimes(limit); // Call the function to generate prime numbers

    // Create a thread to generate prime numbers
    std::thread primeThread(GeneratePrimes, limit);

    std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Sleep for a short duration to allow the thread to start
    std::cout << "Generating " << limit << " prime numbers in a separate thread...\n";

    // See if the thread is still running and print a message if it is
    while (!generationComplete.load()) {
        std::cout << "Thread is still running...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Sleep for 100 milliseconds before checking again
    }

    // We know the thread has completed, so we can join it
    primeThread.join();
    
    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsedTime = endTime - startTime;

    // Sort the values vector in ascending order
	std::sort(values.begin(), values.end());
	std::cout << "Values (sorted):\n";

    // Print the values in a formatted manner, 10 values per line
    unsigned int column = 0;
/**
	for (unsigned int value : values) {
		std::cout << std::setw(12) << value;
        if (++column % 10 == 0) {
            std::cout << "\n";
        }
	}
**/

    // Write the results to a file named "primes.txt" ten per line
    std::ofstream outFile(std::to_string(limit) + "_primes.txt");
    if (!outFile) {
        std::cerr << "Error: Could not open file for writing.\n";
        return 1;
    }
    column = 0;
    for (unsigned int value : values) {
        outFile << std::setw(12) << value;
        if (++column % 10 == 0) {
            outFile << "\n";
        }   
    }

    outFile.close();

    // Print the count and sum of the generated prime numbers
	std::cout << "\n\nCount: " << values.size()
		<< "\nSum: " << std::accumulate(values.begin(), values.end(), 0LL)
		<< "\n";
    std::cout << "Generated " << values.size() << " primes in " << elapsedTime.count() << " seconds.\n";
	return 0;
}
