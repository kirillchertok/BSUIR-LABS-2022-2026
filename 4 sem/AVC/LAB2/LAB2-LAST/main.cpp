// OpenCL example
#include <CL/cl.h>
#include <iostream>
#include <cmath>
#include <chrono>
#include <fstream>
#include <string>
#include <future>
#include <vector>
#include <mutex>

std::string logFileDataName = "logIntelGPUData.txt";
std::string logFileName = "logIntelGPU.txt";

std::ofstream logFile(logFileName);
std::ofstream logFileData(logFileDataName);

double Y(double x)
{
    return (x * std::sin(3.14 / 4) / (1 - 2 * x * std::cos(3.14 / 4) + x * x));
}

// OpenCL kernel to compute each term in S
const char *kernelSource = 
"__kernel void computeTerm(const double x, __global double* results) \n"
"{                                                                                \n"
"   int id = get_global_id(0);                                                    \n"
"   results[id] =  pow(x, id) * sin(3.14 * id / 4);                               \n"
"}                                                                                \n";

void S(double x, double eps, int& n)
{
    double sum = 0;
    double res;

    double yVal = Y(x);

    n = 0;

    cl_platform_id platform_id = NULL;
    cl_device_id device_id = NULL;   
    cl_uint ret_num_devices;
    cl_uint ret_num_platforms;
    cl_int ret = clGetPlatformIDs(1, &platform_id, &ret_num_platforms);

    ret = clGetDeviceIDs( platform_id, CL_DEVICE_TYPE_DEFAULT, 1, &device_id, &ret_num_devices);

    cl_context context = clCreateContext(NULL, 1, &device_id, NULL, NULL, &ret);
    cl_command_queue_properties properties = 0;
    

    // Create memory buffers
    cl_mem results_mem_obj = clCreateBuffer(context, CL_MEM_WRITE_ONLY, 512 * sizeof(double), NULL, &ret);

    // Create kernel program
    cl_program program = clCreateProgramWithSource(context, 1, (const char **)&kernelSource, NULL, &ret);

    cl_int buildErr = clBuildProgram(program, 1, &device_id, NULL, NULL, NULL);
    if (buildErr != CL_SUCCESS)
    {
        char buildLog[16384];
        clGetProgramBuildInfo(program, device_id, CL_PROGRAM_BUILD_LOG, sizeof(buildLog), buildLog, NULL);
        std::cerr << "Error in kernel: " << buildLog << std::endl;
        exit(1);
    }

    cl_kernel kernel = clCreateKernel(program, "computeTerm", &ret);

    // Set kernel arguments
    ret = clSetKernelArg(kernel, 0, sizeof(double), (void *)&x);
    ret = clSetKernelArg(kernel, 1, sizeof(cl_mem), (void *)&results_mem_obj);

    double *results = new double[512];

    auto start = std::chrono::high_resolution_clock::now();

    while (true)
    {
        cl_command_queue command_queue = clCreateCommandQueueWithProperties(context, device_id, &properties, &ret);

        int i = 0;

        // Execute the kernel
        size_t global_item_size = 512;
        ret = clEnqueueNDRangeKernel(command_queue, kernel, 1, NULL, &global_item_size, NULL, 0, NULL, NULL);

        // Read the results back from the device to the host
        ret = clEnqueueReadBuffer(command_queue, results_mem_obj, CL_TRUE, 0, 512 * sizeof(double), results, 0, NULL, NULL);

        while (i < 512 && std::abs(sum - yVal) > eps)
        {
            sum += results[i];
            i++;
        }

        n += i;

        if (std::abs(sum - yVal) <= eps)
        {
            break;
        }

        ret = clFlush(command_queue);
        ret = clFinish(command_queue);
        ret = clReleaseCommandQueue(command_queue);
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

    // Clean up
    ret = clReleaseKernel(kernel);
    ret = clReleaseProgram(program);
    ret = clReleaseMemObject(results_mem_obj);
    
    ret = clReleaseContext(context);

    delete[] results;

    std::cout << "x = " << x << ", Y(x) = " << yVal << ", S(x) = " << sum << ", n = " << n << ", time = " << duration << " ns" << std::endl;
    logFile << "x = " << x << ", Y(x) = " << yVal << ", S(x) = " << sum << ", n = " << n << ", time = " << duration << " ns" << std::endl;
    logFileData << n << " " << duration << std::endl;
}

int main()
{
    double a, b, h, eps;
    // std::cout << "Enter a, b, h, eps: ";
    // std::cin >> a >> b >> h >> eps;
    a = 0, b = 0.97, h = 0.0001, eps = 0.000001;

    for (double x = a; std::abs(x - b) > eps; x += h)
    {
        int n = 0;

        S(x, eps, n);
    }

    return 0;
}