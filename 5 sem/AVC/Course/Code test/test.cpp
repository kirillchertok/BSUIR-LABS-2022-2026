// #include <iostream>
// #include <vector>
// #include <chrono>
// #include <cmath>
// #include <thread>
// #include <mutex>
// #include <fstream>
// #include <condition_variable>
// #include <atomic>

// using namespace std;
// using namespace std::chrono;

// // Мьютекс для синхронизации доступа к вектору простых чисел
// std::mutex prime_mutex;

// void mark_multiples(vector<char>& primes, int start, int step_in, int n_in) {
//     // for (int multiple = start; multiple <= n; multiple += step) {
//     //     primes[multiple] = false;
//     // }
//     int multiple = start;
//     int step = step_in;
//     int n = n_in;
//     char* primes_ptr = primes.data();

//     __asm volatile (
//         "mov %[multiple], %%eax;"       
//         "mov %[step], %%ebx;"           
//         "1:"                            
//         "cmp %[n], %%eax;"              
//         "jg 2f;"                        
//         "movb $0, (%[primes_ptr], %%rax, 1);"
//         "add %%ebx, %%eax;"             
//         "jmp 1b;"                      
//         "2:"   
//         : 
//         : [multiple] "r" (multiple), [step] "r" (step), [n] "r" (n), [primes_ptr] "r" (primes_ptr)
//         : "eax", "ebx", "memory"
//     );
// }

// pair<vector<int>, double> parallel_sieve_of_eratosthenes(int n) {
//     auto start_time = high_resolution_clock::now();

//     vector<char> primes(n + 1, true);
//     primes[0] = primes[1] = false;

//     int sqrt_n = static_cast<int>(sqrt(n));
//     vector<thread> threads;
//     int num_threads = thread::hardware_concurrency();
//     cout << num_threads << std::endl;
//     atomic<int> current_index(2);

//     auto worker = [&]() {
//         while (true) {
//             int p = current_index.fetch_add(1);
//             if (p > sqrt_n) break;

//             if (primes[p]) {
//                 mark_multiples(primes, p * p, p, n);
//             }
//         }
//     };

//     for (int i = 0; i < num_threads; ++i) {
//         threads.emplace_back(worker);
//     }

//     for (auto& th : threads) {
//         if (th.joinable()) th.join();
//     }

//     vector<int> prime_numbers;
//     for (int p = 2; p <= n; ++p) {
//         if (primes[p]) {
//             prime_numbers.push_back(p);
//         }
//     }

//     auto end_time = high_resolution_clock::now();
//     duration<double> execution_time = duration_cast<duration<double>>(end_time - start_time);

//     return make_pair(prime_numbers, execution_time.count());
// }

// int main() {
//     int n = 100; // Максимальное число для поиска простых чисел
//     auto result = parallel_sieve_of_eratosthenes(n);
    
//     cout << "finded " << result.first.size() << " multiple numbers from  " << n << endl;
//     cout << "time: " << result.second << " seconds" << endl;

//     return 0;
// }



#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>
#include <thread>
#include <atomic>

using namespace std;
using namespace std::chrono;

// Function to mark multiples of a prime number
void mark_multiples(vector<char>& primes, int start, int step_in, int n_in) {
    int multiple = start;
    char* primes_ptr = primes.data();

    __asm volatile (
        "mov %[multiple], %%eax;"       
        "mov %[step], %%ebx;"           
        "1:"                            
        "cmp %[n], %%eax;"              
        "jg 2f;"                        
        "movb $0, (%[primes_ptr], %%rax, 1);"
        "add %%ebx, %%eax;"             
        "jmp 1b;"                      
        "2:"   
        : 
        : [multiple] "r" (multiple), [step] "r" (step_in), [n] "r" (n_in), [primes_ptr] "r" (primes_ptr)
        : "eax", "ebx", "memory"
    );
    int j = 0;
    for (int i = 0; i < 100000000; i++){
        j++;
    }
}

// Parallel implementation of the Sieve of Eratosthenes
pair<vector<int>, double> parallel_sieve_of_eratosthenes(int n, int max_threads) {
    auto start_time = high_resolution_clock::now();

    vector<char> primes(n + 1, true);
    primes[0] = primes[1] = false;

    int sqrt_n = static_cast<int>(sqrt(n));
    vector<thread> threads;
    atomic<int> current_index(2);

    auto worker = [&]() {
        while (true) {
            int p = current_index.fetch_add(1);
            if (p > sqrt_n) break;

            if (primes[p]) {
                mark_multiples(primes, p * p, p, n);
            }
        }
    };

    // Create threads up to max_threads
    for (int i = 0; i < max_threads; ++i) {
        threads.emplace_back(worker);
    }

    // Wait for all threads to finish
    for (auto& th : threads) {
        if (th.joinable()) th.join();
    }

    // Collect the prime numbers
    vector<int> prime_numbers;
    for (int p = 2; p <= n; ++p) {
        if (primes[p]) {
            prime_numbers.push_back(p);
        }
    }

    auto end_time = high_resolution_clock::now();
    duration<double> execution_time = duration_cast<duration<double>>(end_time - start_time);

    return make_pair(prime_numbers, execution_time.count());
}

// Sequential implementation of the Sieve of Eratosthenes
pair<vector<int>, double> sieve_of_eratosthenes(int n) {
    auto start_time = high_resolution_clock::now();

    vector<char> primes(n + 1, true);
    primes[0] = primes[1] = false;

    for (int p = 2; p * p <= n; ++p) {
        if (primes[p]) {
            mark_multiples(primes, p * p, p, n);
        }
    }

    // Collect the prime numbers
    vector<int> prime_numbers;
    for (int p = 2; p <= n; ++p) {
        if (primes[p]) {
            prime_numbers.push_back(p);
        }
    }

    auto end_time = high_resolution_clock::now();
    duration<double> execution_time = duration_cast<duration<double>>(end_time - start_time);

    return make_pair(prime_numbers, execution_time.count());
}

int main() {
    int n = 1000000; // Maximum number to find prime numbers
    pair<vector<int>, double> result;

    // Use all available cores
    result = parallel_sieve_of_eratosthenes(n, thread::hardware_concurrency());
    cout << "Using all cores: Found " << result.first.size() << " prime numbers up to " << n << endl;
    cout << "Time: " << result.second << " seconds" << endl;

    // Use three cores
    result = parallel_sieve_of_eratosthenes(n, 3);
    cout << "Using three cores: Found " << result.first.size() << " prime numbers up to " << n << endl;
    cout << "Time: " << result.second << " seconds" << endl;

    // Use one core
    result = parallel_sieve_of_eratosthenes(n, 1);
    cout << "Using one core: Found " << result.first.size() << " prime numbers up to " << n << endl;
    cout << "Time: " << result.second << " seconds" << endl;

    return 0;
}