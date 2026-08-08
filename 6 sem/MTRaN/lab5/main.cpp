#include <iostream>
#include <fstream>
#include "interpreter.cpp"

int main()
{
    // Чтение входного файла
    ifstream input_file("input.txt");
    if (!input_file.is_open())
    {
        cerr << "Error: Could not open input.txt" << endl;
        return 1;
    }

    string source((istreambuf_iterator<char>(input_file)),
                  istreambuf_iterator<char>());
    input_file.close();

    Pipeline pipeline(source);
    pipeline.execute();

    return 0;
}