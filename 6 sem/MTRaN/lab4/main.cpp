#include <iostream>
#include <fstream>
#include <string>
#include "semantic_analyzer.cpp"

using namespace std;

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

    // Лексический анализ
    ErlangLexer lexer;
    vector<Token> tokens = lexer.tokenize(source);

    bool has_errors = false;
    for (const auto &token : tokens)
    {
        if (token.type == ERROR)
        {
            has_errors = true;
            cerr << "[Lexer] Error at line " << token.line << ": " << token.description << " '" << token.value << "'" << endl;
        }
    }

    if (has_errors)
    {
        cerr << "[Lexer] Failed with errors" << endl;
        return 0;
    }
    else
    {
        cout << "[Lexer] Success" << endl;
    }

    // Синтаксический анализ
    ErlangParser parser;
    shared_ptr<TreeNode> tree = parser.parse(tokens);

    if (tree && !tree->children.empty())
    {
        cout << "[Parser] Success" << endl;
    }
    else
    {
        cerr << "[Parser] Failed - empty or invalid AST" << endl;
        return 0;
    }

    // parser.printTree(tree);

    // Семантический анализ
    SemanticAnalyzer analyzer(tree);
    bool success = analyzer.analyze();
    analyzer.print_errors();

    return success ? 0 : 1;
}