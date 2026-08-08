#include <iostream>
#include <vector>
#include <unordered_map>
#include <memory>
#include <variant>
#include <stdexcept>
#include <sstream>
#include "../lab4/semantic_analyzer.cpp"

using namespace std;

enum class Atom
{
    OK,
    ERROR,
    UNKNOWN
};

struct Tuple
{
    vector<variant<int, double, bool, string, Atom>> elements;
};
struct List
{
    vector<variant<int, double, bool, string, Atom, Tuple, List>> elements;
};

using ErlangValue = variant<bool, int, double, string, Atom, Tuple, List>;

class InterpreterContext
{
private:
    unordered_map<string, ErlangValue> variables;

public:
    void setVariable(const string &name, const ErlangValue &value)
    {
        variables[name] = value;
    }

    ErlangValue getVariable(const string &name)
    {
        if (variables.find(name) == variables.end())
        {
            throw runtime_error("Undefined variable: " + name);
        }
        return variables.at(name);
    }

    bool hasVariable(const string &name) const
    {
        return variables.find(name) != variables.end();
    }

    void printVariables() const
    {
        for (const auto &[name, value] : variables)
        {
            cout << "Variable " << name << " = ";
            visit([](auto &&arg)
                  {
            using T = decay_t<decltype(arg)>;
            if constexpr (is_same_v<T, int>) {
                cout << arg;
            } else if constexpr (is_same_v<T, double>) {
                cout << arg;
            } else if constexpr (is_same_v<T, bool>) {
                cout << boolalpha << arg << noboolalpha;
            } else if constexpr (is_same_v<T, string>) {
                cout << "\"" << arg << "\"";
            } else if constexpr (is_same_v<T, Atom>) {
                switch (arg) {
                    case Atom::OK: cout << "ok"; break;
                    case Atom::ERROR: cout << "error"; break;
                    default: cout << "unknown_atom"; break;
                }
            } else if constexpr (is_same_v<T, Tuple>) {
                cout << "{";
                for (size_t i = 0; i < arg.elements.size(); ++i) {
                    if (i > 0) cout << ", ";
                    visit([](auto&& elem) {
                        using E = decay_t<decltype(elem)>;
                        if constexpr (is_same_v<E, int>) cout << elem;
                        else if constexpr (is_same_v<E, double>) cout << elem;
                        else if constexpr (is_same_v<E, bool>) cout << boolalpha << elem << noboolalpha;
                        else if constexpr (is_same_v<E, string>) cout << "\"" << elem << "\"";
                        else if constexpr (is_same_v<E, Atom>) {
                            switch (elem) {
                                case Atom::OK: cout << "ok"; break;
                                case Atom::ERROR: cout << "error"; break;
                                default: cout << "unknown_atom"; break;
                            }
                        }
                    }, arg.elements[i]);
                }
                cout << "}";
            } }, value);

            cout << " (type: ";
            if (holds_alternative<int>(value))
                cout << "int";
            else if (holds_alternative<double>(value))
                cout << "double";
            else if (holds_alternative<bool>(value))
                cout << "bool";
            else if (holds_alternative<string>(value))
                cout << "string";
            else if (holds_alternative<Atom>(value))
                cout << "atom";
            else if (holds_alternative<Tuple>(value))
                cout << "tuple";
            cout << ")" << endl;
        }
    }
};

class ErlangInterpreter
{
private:
    InterpreterContext context;

    string processErlangString(const string &str)
    {
        string result;
        for (size_t i = 0; i < str.size(); ++i)
        {
            if (str[i] == '~' && i + 1 < str.size())
            {
                switch (str[i + 1])
                {
                case 'n':
                    result += '\n';
                    break;
                case 't':
                    result += '\t';
                    break;
                default:
                    result += str[i + 1];
                    break;
                }
                ++i;
            }
            else
            {
                result += str[i];
            }
        }
        return result;
    }

    Atom stringToAtom(const string &s)
    {
        if (s == "ok")
            return Atom::OK;
        if (s == "error")
            return Atom::ERROR;
        return Atom::UNKNOWN;
    }

    std::string atomToString(Atom atom)
    {
        switch (atom)
        {
        case Atom::OK:
            return "ok";
        case Atom::ERROR:
            return "error";
        default:
            return "unknown";
        }
    }

    ErlangValue evaluateArithmetic(const string &op, const ErlangValue &left, const ErlangValue &right)
    {
        return visit([&](auto &&l, auto &&r) -> ErlangValue
                     {
            using L = decay_t<decltype(l)>;
            using R = decay_t<decltype(r)>;
            
            if constexpr (is_same_v<L, int> && is_same_v<R, int>) {
                if (op == "+") return l + r;
                if (op == "-") return l - r;
                if (op == "*") return l * r;
                if (op == "/") return l / r;
            }
            else if constexpr ((is_same_v<L, int> || is_same_v<L, double>) && 
                              (is_same_v<R, int> || is_same_v<R, double>)) {
                double dl = is_same_v<L, int> ? static_cast<double>(l) : l;
                double dr = is_same_v<R, int> ? static_cast<double>(r) : r;
                if (op == "+") return dl + dr;
                if (op == "-") return dl - dr;
                if (op == "*") return dl * dr;
                if (op == "/") return dl / dr;
            }
            throw runtime_error("Invalid arithmetic operation"); }, left, right);
    }

    bool evaluateComparison(const string &op, const ErlangValue &left, const ErlangValue &right)
    {
        return visit([&](auto &&l, auto &&r) -> bool
                     {
            using L = decay_t<decltype(l)>;
            using R = decay_t<decltype(r)>;
            
            if constexpr (is_same_v<L, int> && is_same_v<R, int>) {
                if (op == "==") return l == r;
                if (op == "/=") return l != r;
                if (op == "<") return l < r;
                if (op == ">") return l > r;
                if (op == "<=") return l <= r;
                if (op == ">=") return l >= r;
            }
            else if constexpr ((is_same_v<L, int> || is_same_v<L, double>) && 
                              (is_same_v<R, int> || is_same_v<R, double>)) {
                double dl = is_same_v<L, int> ? static_cast<double>(l) : l;
                double dr = is_same_v<R, int> ? static_cast<double>(r) : r;
                if (op == "==") return dl == dr;
                if (op == "/=") return dl != dr;
                if (op == "<") return dl < dr;
                if (op == ">") return dl > dr;
                if (op == "<=") return dl <= dr;
                if (op == ">=") return dl >= dr;
            }
            else if constexpr (is_same_v<L, bool> && is_same_v<R, bool>) {
                if (op == "==") return l == r;
                if (op == "/=") return l != r;
            }
            else if constexpr (is_same_v<L, string> && is_same_v<R, string>) {
                if (op == "==") return l == r;
                if (op == "/=") return l != r;
            }
            else if constexpr (is_same_v<L, Atom> && is_same_v<R, Atom>) {
                if (op == "==") return l == r;
                if (op == "/=") return l != r;
            }
            throw runtime_error("Invalid comparison operation"); }, left, right);
    }

    bool evaluateLogical(const string &op, const ErlangValue &left, const ErlangValue &right)
    {
        bool l = visit([](auto &&arg) -> bool
                       {
        using T = decay_t<decltype(arg)>;
        if constexpr (is_same_v<T, bool>) return arg;
        else if constexpr (is_same_v<T, int>) return arg != 0;
        else throw runtime_error("Operand must be boolean or integer"); }, left);

        bool r = visit([](auto &&arg) -> bool
                       {
        using T = decay_t<decltype(arg)>;
        if constexpr (is_same_v<T, bool>) return arg;
        else if constexpr (is_same_v<T, int>) return arg != 0;
        else throw runtime_error("Operand must be boolean or integer"); }, right);

        if (op == "and" || op == "andalso")
            return l && r;
        if (op == "or" || op == "orelse")
            return l || r;
        throw runtime_error("Invalid logical operation");
    }

    string getTypeInfo(const ErlangValue &value)
    {
        if (holds_alternative<int>(value))
            return "int";
        if (holds_alternative<double>(value))
            return "double";
        if (holds_alternative<bool>(value))
            return "bool";
        if (holds_alternative<string>(value))
            return "string";
        if (holds_alternative<Atom>(value))
            return "atom";
        if (holds_alternative<Tuple>(value))
            return "tuple";
        return "unknown";
    }

public:
    void interpret()
    {
        std::ifstream input("input.txt");
        std::ofstream erlFile("program.erl");
        erlFile << input.rdbuf();
        erlFile.close();

        system("erlc +nowarn_unused_vars program.erl > nul 2>&1");
        // system("erlc program.erl");
        system("erl -noshell -s program start -s init stop");
        system("del program.beam >nul 2>&1");
        system("del program.erl >nul 2>&1");
    }

    ErlangValue evaluate(const shared_ptr<TreeNode> &node)
    {
        if (!node)
            return 0;

        try
        {
            if (node->type == "IDENTIFIER")
            {
                if (node->value == "ok" || node->value == "error")
                {
                    return stringToAtom(node->value);
                }
                return context.getVariable(node->value);
            }
            else if (node->type == "CONSTANT")
            {
                if (node->value.find('.') != string::npos)
                {
                    return stod(node->value);
                }
                else
                {
                    return stoi(node->value);
                }
            }
            else if (node->type == "BOOLEAN")
            {
                return node->value == "true";
            }
            else if (node->type == "STRING_LITERAL")
            {
                return node->value;
            }
            else if (node->type == "ASSIGNMENT")
            {
                auto var_node = node->children[0];
                auto value_node = node->children[1];
                ErlangValue value;

                if (value_node->type == "GROUP" &&
                    !value_node->children.empty() &&
                    (value_node->children[0]->type == "COMPARISON" ||
                     value_node->children[0]->type == "LOGICAL_AND" ||
                     value_node->children[0]->type == "LOGICAL_OR"))
                {
                    value = evaluate(value_node->children[0]);
                    if (!holds_alternative<bool>(value))
                    {
                        value = visit([](auto &&arg) -> bool
                                      {
                using T = decay_t<decltype(arg)>;
                if constexpr (is_same_v<T, bool>) return arg;
                else if constexpr (is_same_v<T, int>) return arg != 0;
                else throw runtime_error("Comparison result must be boolean"); }, value);
                    }
                }
                else
                {
                    value = evaluate(value_node);
                }

                context.setVariable(var_node->value, value);
                return value;
            }
            else if (node->type == "TERM" || node->type == "FACTOR")
            {
                auto left = evaluate(node->children[0]);
                auto right = evaluate(node->children[1]);
                return evaluateArithmetic(node->value, left, right);
            }
            else if (node->type == "COMPARISON")
            {
                auto left = evaluate(node->children[0]);
                auto right = evaluate(node->children[1]);
                bool result = evaluateComparison(node->value, left, right);
                return result;
            }
            else if (node->type == "LOGICAL_AND" || node->type == "LOGICAL_OR")
            {
                auto left = evaluate(node->children[0]);
                auto right = evaluate(node->children[1]);
                return evaluateLogical(node->value, left, right);
            }
            else if (node->type == "FUNCTION_CALL")
            {
                if (node->children.size() >= 1)
                {
                    auto func_name_node = node->children[0];
                    if (func_name_node->value == "format" && node->children.size() >= 2)
                    {
                        auto args_node = node->children[1];
                        if (!args_node->children.empty())
                        {
                            auto format_str_node = args_node->children[0];
                            auto format_str = evaluate(format_str_node);
                            if (holds_alternative<string>(format_str))
                            {
                                cout << processErlangString(get<string>(format_str));
                            }
                        }
                    }
                }
                return 0;
            }
            else if (node->type == "MODULE_FUNCTION_CALL")
            {
                if (node->children.size() >= 2)
                {
                    auto module_node = node->children[0];
                    auto func_name_node = node->children[1];
                    if (module_node->value == "io" && func_name_node->value == "format")
                    {
                        if (node->children.size() >= 3)
                        {
                            auto args_node = node->children[2];
                            if (!args_node->children.empty())
                            {
                                auto format_str_node = args_node->children[0];
                                auto format_str_val = evaluate(format_str_node);

                                if (holds_alternative<string>(format_str_val))
                                {
                                    string format_str = get<string>(format_str_val);
                                    string result;

                                    vector<ErlangValue> arguments;

                                    // Собираем аргументы из второго элемента списка
                                    if (args_node->children.size() >= 2)
                                    {
                                        auto list_node = args_node->children[1];
                                        for (auto &child : list_node->children)
                                        {
                                            arguments.push_back(evaluate(child));
                                        }
                                    }

                                    size_t arg_index = 0;
                                    for (size_t i = 0; i < format_str.size(); ++i)
                                    {
                                        if (format_str[i] == '~' && i + 1 < format_str.size())
                                        {
                                            char next = format_str[i + 1];
                                            if (next == 'n')
                                            {
                                                result += '\n';
                                                ++i;
                                            }
                                            else if (next == 't')
                                            {
                                                result += '\t';
                                                ++i;
                                            }
                                            else if (next == 'p')
                                            {
                                                if (arg_index < arguments.size())
                                                {
                                                    const ErlangValue &val = arguments[arg_index++];

                                                    if (holds_alternative<int>(val))
                                                        result += to_string(get<int>(val));
                                                    else if (holds_alternative<double>(val))
                                                        result += to_string(get<double>(val));
                                                    else if (holds_alternative<bool>(val))
                                                        result += get<bool>(val) ? "true" : "false";
                                                    else if (holds_alternative<string>(val))
                                                        result += "\"" + get<string>(val) + "\"";
                                                    else if (holds_alternative<Tuple>(val))
                                                    {
                                                        const auto &tuple = get<Tuple>(val);
                                                        result += "{";
                                                        for (size_t j = 0; j < tuple.elements.size(); ++j)
                                                        {
                                                            if (holds_alternative<int>(tuple.elements[j]))
                                                                result += to_string(get<int>(tuple.elements[j]));
                                                            else if (holds_alternative<double>(tuple.elements[j]))
                                                                result += to_string(get<double>(tuple.elements[j]));
                                                            else if (holds_alternative<bool>(tuple.elements[j]))
                                                                result += get<bool>(tuple.elements[j]) ? "true" : "false";
                                                            else if (holds_alternative<string>(tuple.elements[j]))
                                                                result += "\"" + get<string>(tuple.elements[j]) + "\"";
                                                            else if (holds_alternative<Atom>(tuple.elements[j]))
                                                                result += atomToString(get<Atom>(tuple.elements[j]));
                                                            else
                                                                result += "[unsupported type]";

                                                            if (j < tuple.elements.size() - 1)
                                                                result += ", ";
                                                        }
                                                        result += "}";
                                                    }
                                                    else if (holds_alternative<List>(val))
                                                    {
                                                        const auto &list = get<List>(val);
                                                        result += "[";
                                                        for (size_t j = 0; j < list.elements.size(); ++j)
                                                        {
                                                            if (holds_alternative<int>(list.elements[j]))
                                                                result += to_string(get<int>(list.elements[j]));
                                                            else if (holds_alternative<double>(list.elements[j]))
                                                                result += to_string(get<double>(list.elements[j]));
                                                            else if (holds_alternative<bool>(list.elements[j]))
                                                                result += get<bool>(list.elements[j]) ? "true" : "false";
                                                            else if (holds_alternative<string>(list.elements[j]))
                                                                result += "\"" + get<string>(list.elements[j]) + "\"";
                                                            else if (holds_alternative<Atom>(list.elements[j]))
                                                                result += atomToString(get<Atom>(list.elements[j]));
                                                            else
                                                                result += "[unsupported type]";

                                                            if (j < list.elements.size() - 1)
                                                                result += ", ";
                                                        }
                                                        result += "]";
                                                    }
                                                    else
                                                    {
                                                        result += "[unsupported type]";
                                                    }

                                                    ++i;
                                                }
                                                else
                                                {
                                                    result += "~p";
                                                    ++i;
                                                }
                                            }
                                            else
                                            {
                                                result += '~';
                                                result += next;
                                                ++i;
                                            }
                                        }
                                        else
                                        {
                                            result += format_str[i];
                                        }
                                    }

                                    cout << result;
                                }
                            }
                        }
                    }
                }
                return 0;
            }
            else if (node->type == "IF")
            {
                for (auto &clause : node->children)
                {
                    if (clause->type == "IF_CLAUSE" && clause->children.size() >= 2)
                    {
                        auto condition_node = clause->children[0];
                        if (condition_node->type == "IF_CONDITION" && !condition_node->children.empty())
                        {
                            auto condition = evaluate(condition_node->children[0]);
                            if (holds_alternative<bool>(condition) && get<bool>(condition))
                            {
                                for (size_t i = 1; i < clause->children.size(); i++)
                                {
                                    evaluate(clause->children[i]);
                                }
                                return 0;
                            }
                        }
                    }
                }
                return 0;
            }
            else if (node->type == "CASE")
            {
                if (node->children.size() >= 2)
                {
                    auto expr = evaluate(node->children[0]);

                    for (size_t i = 1; i < node->children.size(); i++)
                    {
                        auto clause = node->children[i];
                        if (clause->type == "CASE_CLAUSE" && clause->children.size() >= 2)
                        {
                            auto pattern = evaluate(clause->children[0]);
                            bool match = false;
                            match = evaluateComparison("==", expr, pattern);

                            if (match)
                            {
                                return evaluate(clause->children[1]);
                            }
                        }
                    }
                }
                return 0;
            }
            else if (node->type == "TUPLE")
            {
                Tuple tuple;
                for (auto &child : node->children)
                {
                    ErlangValue value = evaluate(child);
                    visit([&tuple](auto &&arg)
                          {
            using T = decay_t<decltype(arg)>;
            if constexpr (is_same_v<T, int> || is_same_v<T, double> || 
                          is_same_v<T, bool> || is_same_v<T, string> || 
                          is_same_v<T, Atom>) {
                tuple.elements.push_back(arg);
            } else {
                throw runtime_error("Invalid type for tuple element");
            } }, value);
                }
                return tuple;
            }
            else if (node->type == "LIST")
            {
                List list;
                for (auto &child : node->children)
                {
                    ErlangValue value = evaluate(child);
                    visit([&list](auto &&arg)
                          {
            using T = decay_t<decltype(arg)>;
            if constexpr (is_same_v<T, int> || is_same_v<T, double> || 
                          is_same_v<T, bool> || is_same_v<T, string> || 
                          is_same_v<T, Atom>) {
                list.elements.push_back(arg);
            } else {
                throw runtime_error("Invalid type for tuple element");
            } }, value);
                }
                return list;
            }
            else if (node->type == "GROUP")
            {
                if (!node->children.empty())
                {
                    return evaluate(node->children[0]);
                }
                return 0;
            }

            for (auto &child : node->children)
            {
                evaluate(child);
            }

            return 0;
        }
        catch (const exception &e)
        {
            cerr << "Error evaluating node " << node->type << " at line " << node->line << ": " << e.what() << endl;
            throw;
        }
    }

    void interpret(const shared_ptr<TreeNode> &root)
    {
        if (!root)
            return;

        for (auto &child : root->children)
        {
            try
            {
                evaluate(child);
            }
            catch (const exception &e)
            {
                cerr << "Runtime error at line " << child->line << ": " << e.what() << endl;
                break;
            }
        }
    }
};

class Pipeline
{
private:
    string source_code;
    vector<Token> tokens;
    shared_ptr<TreeNode> cst;
    bool lexer_success = false;
    bool parser_success = false;
    bool semantic_success = false;

public:
    Pipeline(const string &code) : source_code(code) {}

    void runLexer()
    {
        try
        {
            ErlangLexer lexer;
            tokens = lexer.tokenize(source_code);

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
            }
            else
            {
                cout << "[Lexer] Success" << endl;
                lexer_success = true;
            }
        }
        catch (const exception &e)
        {
            cerr << "[Lexer] Error: " << e.what() << endl;
        }
    }

    void runParser()
    {
        if (!lexer_success)
        {
            cerr << "[Parser] Cannot run - lexer failed" << endl;
            return;
        }

        try
        {
            ErlangParser parser;
            cst = parser.parse(tokens);

            if (cst && !cst->children.empty())
            {
                cout << "[Parser] Success" << endl;
                parser_success = true;
            }
            else
            {
                cerr << "[Parser] Failed - empty or invalid tree" << endl;
            }
        }
        catch (const exception &e)
        {
            cerr << "[Parser] Error: " << e.what() << endl;
        }
    }

    void runSemanticAnalysis()
    {
        if (!parser_success)
        {
            cerr << "[Semantic Analyzer] Cannot run - parser failed" << endl;
            return;
        }

        try
        {
            SemanticAnalyzer analyzer(cst);
            semantic_success = analyzer.analyze();

            if (semantic_success)
            {
                cout << "[Semantic Analyzer] Success" << endl;
            }
            else
            {
                analyzer.print_errors();
                cerr << "[Semantic Analyzer] Failed with errors" << endl;
            }
        }
        catch (const exception &e)
        {
            cerr << "[Semantic Analyzer] Error: " << e.what() << endl;
        }
    }

    void runInterpreter()
    {
        if (!semantic_success)
        {
            cerr << "[Interpreter] Cannot run - semantic analysis failed" << endl;
            return;
        }

        try
        {
            cout << "[Interpreter] Running..." << endl;
            cout << "----------------------" << endl;

            ErlangInterpreter interpreter;
            interpreter.interpret(cst);
            // interpreter.interpret();

            cout << "----------------------" << endl;
            cout << "[Interpreter] Finished" << endl;
        }
        catch (const exception &e)
        {
            cerr << "[Interpreter] Error: " << e.what() << endl;
        }
    }

    void execute()
    {
        runLexer();
        runParser();
        runSemanticAnalysis();
        runInterpreter();
    }
};