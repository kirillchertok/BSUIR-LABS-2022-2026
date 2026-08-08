#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <cctype>
#include <iomanip>
#include <algorithm>
#include "lexer.cpp"

using namespace std;

int main()
{
    ifstream input_file("input.txt");
    if (!input_file.is_open())
    {
        cerr << "Error: Could not open input.txt" << endl;
        return 1;
    }

    string source((istreambuf_iterator<char>(input_file)),
                  istreambuf_iterator<char>());
    input_file.close();

    ErlangLexer lexer;
    vector<Token> tokens = lexer.tokenize(source);

    lexer.printTable(tokens, "Constants", CONSTANT);
    lexer.printTable(tokens, "Identifiers", IDENTIFIER);
    lexer.printTable(tokens, "Keywords", KEYWORD);
    lexer.printTable(tokens, "Operators", OPERATOR);
    lexer.printTable(tokens, "Separators", DELIMITER);
    lexer.printTable(tokens, "Module", MODULE_DECL);
    lexer.printTable(tokens, "Export", EXPORT_DECL);
    lexer.printTable(tokens, "Records", RECORD_DECL);
    lexer.printTable(tokens, "Errors", ERROR);

    return 0;
}