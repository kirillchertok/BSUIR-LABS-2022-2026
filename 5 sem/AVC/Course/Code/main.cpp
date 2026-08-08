#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>
#include <thread>
#include <mutex>
#include <fstream>
#include <condition_variable>
#include <atomic>

using namespace std;
using namespace std::chrono;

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
    for (int i = 0; i < 10000000; i++){
        j++;
    }
}

pair<vector<int>, double> parallel_sieve_of_eratosthenes(int n) {
    auto start_time = high_resolution_clock::now();

    vector<char> primes(n + 1, true);
    primes[0] = primes[1] = false;

    int sqrt_n = static_cast<int>(sqrt(n));
    vector<thread> threads;
    int num_threads = thread::hardware_concurrency();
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

    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(worker);
    }

    for (auto& th : threads) {
        if (th.joinable()) th.join();
    }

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

pair<vector<int>, double> sieve_of_eratosthenes(int n) {
    auto start_time = high_resolution_clock::now();

    vector<char> primes(n + 1, true);
    primes[0] = primes[1] = false;

    for (int p = 2; p * p <= n; ++p) {
        if (primes[p]) {
            mark_multiples(primes, p * p, p, n);
        }
    }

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

void run_test(int n){
    std::ofstream outfile("output_Windows.txt");
    for (int i = 0; i < 5; ++i)
    {
        outfile << "----------------------------------------------"<< std::endl;
        long int num = n * pow(10,i);
        long double times = 0;
        outfile << "Число: " << num << std::endl;
        outfile << std::endl;
        for (int j = 0 ; j < 5 ; ++j)
        {
            auto result = parallel_sieve_of_eratosthenes(num);
            outfile << "Тест номер: " << j + 1 << std::endl;
            outfile << "Время выполнения: " << result.second << " секунд" << std::endl;
            // outfile << "Количество простых чисел" << result.first.size() << std::endl;
            times += result.second;
        }
        outfile << std::endl;
        outfile << "Среднее время: " << times / 5 << std::endl;
    }
    outfile << "----------------------------------------------"<< std::endl;
    outfile.close();
}

int main() {
    int n = 100;
    run_test(n);
    return 0;
}
