#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <cctype>
#include <memory>
#include <algorithm>
#include "parser.cpp"

using namespace std;

std::string tokenTypeToString(TokenType type)
{
    switch (type)
    {
    case IDENTIFIER:
        return "IDENTIFIER";
    case CONSTANT:
        return "CONSTANT";
    case KEYWORD:
        return "KEYWORD";
    case OPERATOR:
        return "OPERATOR";
    case DELIMITER:
        return "DELIMITER";
    case STRING_LITERAL:
        return "STRING_LITERAL";
    case MODULE_DECL:
        return "MODULE_DECL";
    case EXPORT_DECL:
        return "EXPORT_DECL";
    case RECORD_DECL:
        return "RECORD_DECL";
    case MACRO_DEF:
        return "MACRO_DEF";
    case ERROR:
        return "ERROR";
    default:
        return "UNKNOWN";
    }
}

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

    // for (const auto &token : tokens)
    // {
    //     cout << "[" << token.line << "] " << tokenTypeToString(token.type) << " '" << token.value << "'" << endl;
    // }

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

    // Синтаксический анализ и вывод дерева
    ErlangParser parser;
    shared_ptr<TreeNode> tree = parser.parse(tokens);

    if (tree)
    {
        cout << "Parse Tree :" << endl;
        parser.printTree(tree);
    }

    return 0;
}