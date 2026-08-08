extern "C" __declspec(dllexport) 
 double Solve(int* arr, int start, int end) 
{
    if (end == start) {
        return static_cast<double>(arr[end]) / (1 + end);
    }
    return static_cast<double>(arr[end]) / (1 + end) * Solve(arr, start, end - 1);
}