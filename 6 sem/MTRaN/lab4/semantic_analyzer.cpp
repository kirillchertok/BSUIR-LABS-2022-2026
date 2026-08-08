#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <iomanip>
#include "../lab3/parser.cpp"

using namespace std;

enum class ErlangType
{
    INTEGER,
    FLOAT,
    BOOLEAN,
    STRING,
    LIST,
    TUPLE,
    FUNCTION,
    MODULE,
    ATOM,
    RECORD,
    MACRO,
    PID,
    UNKNOWN,
    ANY
};

struct Symbol
{
    string name;
    ErlangType type;
    bool is_constant;
    int line;
    bool is_initialized;
    vector<ErlangType> parameters;           // For functions
    vector<pair<string, ErlangType>> fields; // For records
};

class SymbolTable
{
private:
    vector<unordered_map<string, Symbol>> scopes;
    int current_scope = 0;

public:
    SymbolTable()
    {
        enter_scope();
        // Predefined symbols
        add_symbol("true", ErlangType::BOOLEAN, true, 0);
        add_symbol("false", ErlangType::BOOLEAN, true, 0);
        add_symbol("io", ErlangType::MODULE, true, 0);
        add_symbol("format", ErlangType::FUNCTION, true, 0);
        add_symbol("ok", ErlangType::ATOM, true, 0);
        add_symbol("error", ErlangType::ATOM, true, 0);
        add_symbol("maps", ErlangType::MODULE, true, 0);
        add_symbol("put", ErlangType::FUNCTION, true, 0);
        add_symbol("find", ErlangType::FUNCTION, true, 0);
        add_symbol("self", ErlangType::FUNCTION, true, 0);
        add_symbol("_", ErlangType::ANY, true, 0);
    }

    const vector<unordered_map<string, Symbol>> &get_scopes() const { return scopes; }

    void enter_scope()
    {
        scopes.push_back({});
        current_scope++;
    }

    void exit_scope()
    {
        if (current_scope > 1)
        {
            scopes.pop_back();
            current_scope--;
        }
    }

    bool add_symbol(const string &name, ErlangType type, bool is_constant, int line)
    {
        if (scopes.back().count(name))
            return false;
        scopes.back()[name] = {name, type, is_constant, line, false, {}, {}};
        return true;
    }

    bool add_function(const string &name, const vector<ErlangType> &params, int line)
    {
        if (scopes.back().count(name))
            return false;
        scopes.back()[name] = {name, ErlangType::FUNCTION, true, line, true, params, {}};
        return true;
    }

    bool add_record(const string &name, const vector<pair<string, ErlangType>> &fields, int line)
    {
        if (scopes.back().count(name))
            return false;
        scopes.back()[name] = {name, ErlangType::RECORD, true, line, true, {}, fields};
        return true;
    }

    Symbol *lookup(const string &name)
    {
        for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
        {
            if (it->count(name))
                return &it->at(name);
        }
        return nullptr;
    }

    bool mark_as_initialized(const string &name)
    {
        auto symbol = lookup(name);
        if (symbol)
        {
            symbol->is_initialized = true;
            return true;
        }
        return false;
    }
};

class SemanticAnalyzer
{
private:
    SymbolTable symbol_table;
    vector<string> errors;
    shared_ptr<TreeNode> root;
    unordered_map<string, vector<pair<string, ErlangType>>> records;
    string current_module;

    string erlangTypeToString(ErlangType type)
    {
        switch (type)
        {
        case ErlangType::INTEGER:
            return "INTEGER";
        case ErlangType::FLOAT:
            return "FLOAT";
        case ErlangType::BOOLEAN:
            return "BOOLEAN";
        case ErlangType::STRING:
            return "STRING";
        case ErlangType::LIST:
            return "LIST";
        case ErlangType::TUPLE:
            return "TUPLE";
        case ErlangType::FUNCTION:
            return "FUNCTION";
        case ErlangType::ATOM:
            return "ATOM";
        case ErlangType::RECORD:
            return "RECORD";
        case ErlangType::MACRO:
            return "MACRO";
        case ErlangType::PID:
            return "PID";
        case ErlangType::MODULE:
            return "MODULE";
        case ErlangType::UNKNOWN:
            return "UNKNOWN";
        case ErlangType::ANY:
            return "ANY";
        default:
            return "UNKNOWN TYPE";
        }
    }

    void error(const string &message, const shared_ptr<TreeNode> &node)
    {
        errors.push_back("Line " + to_string(node->line) + ": " + message);
    }

    bool is_type_compatible(ErlangType t1, ErlangType t2)
    {
        if (t1 == t2)
            return true;
        if (t1 == ErlangType::ANY || t2 == ErlangType::ANY)
            return true;
        if ((t1 == ErlangType::INTEGER && t2 == ErlangType::FLOAT) ||
            (t1 == ErlangType::FLOAT && t2 == ErlangType::INTEGER))
            return true;
        return false;
    }

    ErlangType get_type_from_node(const shared_ptr<TreeNode> &node)
    {
        if (!node)
            return ErlangType::UNKNOWN;

        if (node->type == "IDENTIFIER")
        {
            auto symbol = symbol_table.lookup(node->value);
            if (!symbol)
            {
                error("Undeclared variable: " + node->value, node);
                return ErlangType::UNKNOWN;
            }
            return symbol->type;
        }
        else if (node->type == "CONSTANT")
        {
            if (node->value.find('.') != string::npos)
                return ErlangType::FLOAT;
            return ErlangType::INTEGER;
        }
        else if (node->type == "BOOLEAN")
            return ErlangType::BOOLEAN;
        else if (node->type == "STRING_LITERAL")
            return ErlangType::STRING;
        else if (node->type == "LIST")
            return ErlangType::LIST;
        else if (node->type == "TUPLE")
            return ErlangType::TUPLE;
        else if (node->type == "FUNCTION")
            return ErlangType::FUNCTION;
        else if (node->type == "COMPARISON")
            return ErlangType::BOOLEAN;
        else if (node->type == "LOGICAL_OR" || node->type == "LOGICAL_AND")
            return ErlangType::BOOLEAN;
        else if (node->type == "RECORD_ACCESS")
            return ErlangType::RECORD;
        else if (node->type == "MODULE_NAME")
            return ErlangType::MODULE;
        else if (node->type == "ATOM")
            return ErlangType::ATOM;
        else if (node->type == "PID")
            return ErlangType::PID;

        return ErlangType::UNKNOWN;
    }

    void analyze_record_field_access(const shared_ptr<TreeNode> &node)
    {
        if (node->children.size() != 2)
        {
            error("Invalid record field access", node);
            return;
        }

        auto record_access = node->children[0];
        auto field_name_node = node->children[1];

        // Сначала анализируем запись
        analyze_expression(record_access);

        // Проверяем, что это действительно доступ к записи
        if (record_access->type != "RECORD_ACCESS")
        {
            error("Expected record access before field access", record_access);
            return;
        }

        // Получаем имя записи и имя поля
        string record_name = record_access->children[0]->value; // RECORD_NAME
        string field_name = field_name_node->value;

        // Проверяем, что запись определена
        if (records.find(record_name) == records.end())
        {
            cout << 1 << endl;
            error("Undefined record type: " + record_name, record_access->children[1]);
            return;
        }

        // Проверяем, что поле существует в записи
        bool field_found = false;
        for (const auto &field : records[record_name])
        {
            if (field.first == field_name)
            {
                field_found = true;
                break;
            }
        }
        if (!field_found)
        {
            error("Undefined field '" + field_name + "' in record " + record_name, field_name_node);
        }
    }

    void analyze_module_declaration(const shared_ptr<TreeNode> &node)
    {
        if (node->children.empty() || node->children[0]->type != "MODULE_NAME")
        {
            error("Invalid module declaration", node);
            return;
        }

        current_module = node->children[0]->value;
        symbol_table.add_symbol(current_module, ErlangType::MODULE, true, node->line);
    }

    void analyze_export_declaration(const shared_ptr<TreeNode> &node)
    {
        for (const auto &child : node->children)
        {
            if (child->type == "FUNCTION_SIGNATURE")
            {
                if (child->children.size() < 2 ||
                    child->children[0]->type != "FUNCTION_NAME" ||
                    child->children[1]->type != "ARITY")
                {
                    error("Invalid function signature in export", child);
                    continue;
                }

                string func_name = child->children[0]->value;
                int arity = stoi(child->children[1]->value);
                vector<ErlangType> params(arity, ErlangType::ANY);

                if (!symbol_table.add_function(func_name, params, child->line))
                {
                    error("Duplicate function export: " + func_name, child);
                }
            }
        }
    }

    void analyze_record_declaration(const shared_ptr<TreeNode> &node)
    {
        if (node->children.empty() || node->children[0]->type != "RECORD_NAME")
        {
            error("Invalid record declaration", node);
            return;
        }

        string record_name = node->children[0]->value;
        vector<pair<string, ErlangType>> fields;

        for (size_t i = 1; i < node->children.size(); i++)
        {
            if (node->children[i]->type == "FIELD_NAME")
            {
                fields.emplace_back(node->children[i]->value, ErlangType::ANY);
            }
        }

        if (!symbol_table.add_record(record_name, fields, node->line))
        {
            error("Duplicate record definition: " + record_name, node);
        }
        else
        {
            records[record_name] = fields;
        }
    }

    void analyze_record_access(const shared_ptr<TreeNode> &node)
    {
        if (node->children.size() < 2)
        {
            error("Invalid record access", node);
            return;
        }

        string record_name = node->children[0]->value;
        if (records.find(record_name) == records.end())
        {
            cout << 2 << endl;
            error("Undefined record type: " + record_name, node);
            return;
        }

        if (node->children[0]->type == "IDENTIFIER" &&
            node->children[1]->type == "RECORD_NAME" &&
            node->children.size() > 2 &&
            node->children[2]->type == "FIELD_NAME")
        {
            string var_name = node->children[0]->value;
            string record_name = node->children[1]->value;
            string field_name = node->children[2]->value;

            auto var_symbol = symbol_table.lookup(var_name);
            if (!var_symbol)
            {
                error("Undefined variable: " + var_name, node->children[0]);
                return;
            }

            if (records.find(record_name) == records.end())
            {
                cout << 3 << endl;
                error("Undefined record type: " + record_name, node->children[1]);
                return;
            }

            bool field_found = false;
            for (const auto &field : records[record_name])
            {
                if (field.first == field_name)
                {
                    field_found = true;
                    break;
                }
            }
            if (!field_found)
            {
                error("Undefined field '" + field_name + "' in record " + record_name, node->children[2]);
            }
        }
        else if (node->children[1]->type == "TUPLE")
        {
            // Record creation
            const auto &record_fields = records[record_name];
            if (node->children[1]->children.size() != record_fields.size())
            {
                error("Wrong number of fields in record " + record_name + " initialization", node);
                return;
            }

            for (size_t i = 0; i < record_fields.size(); i++)
            {
                analyze_expression(node->children[1]->children[i]);
                ErlangType field_type = get_type_from_node(node->children[1]->children[i]);
                if (!is_type_compatible(record_fields[i].second, field_type))
                {
                    error("Type mismatch in field '" + record_fields[i].first + "' of record " + record_name,
                          node->children[1]->children[i]);
                }
            }
        }
    }

    void analyze_function_call(const shared_ptr<TreeNode> &node)
    {
        if (node->children.size() < 2)
        {
            error("Invalid function call", node);
            return;
        }

        auto func_node = node;
        if (func_node->type == "MODULE_FUNCTION_CALL")
        {
            auto module_node = func_node->children[0];
            auto func_name_node = func_node->children[1];

            if (module_node->value == "io" && func_name_node->value == "format")
            {
                // Special handling for io:format
                if (node->children[2]->children.size() < 1)
                {
                    error("io:format requires at least one argument", node);
                }
                else
                {
                    analyze_expression(node->children[2]->children[0]);
                    if (get_type_from_node(node->children[2]->children[0]) != ErlangType::STRING)
                    {
                        error("First argument to io:format must be a string", node->children[2]->children[0]);
                    }
                }
                return;
            }
            else if (module_node->value == "maps" &&
                     (func_name_node->value == "put" || func_name_node->value == "find"))
            {
                // Special handling for maps functions
                for (auto &arg : node->children[1]->children)
                {
                    analyze_expression(arg);
                }
                return;
            }
            else if (func_name_node->value == "self")
            {
                // Special handling for self()
                return;
            }
        }

        // Regular function call analysis
        string func_name = (func_node->type == "MODULE_FUNCTION_CALL") ? func_node->children[1]->value : func_node->children[0]->value;

        auto func_symbol = symbol_table.lookup(func_name);
        if (!func_symbol || func_symbol->type != ErlangType::FUNCTION)
        {
            error("Undefined function: " + func_name, func_node);
            return;
        }

        auto args_node = node->children[1];
        if (args_node->children.size() != func_symbol->parameters.size())
        {
            error("Wrong number of arguments for function " + func_name +
                      ". Expected " + to_string(func_symbol->parameters.size()) +
                      ", got " + to_string(args_node->children.size()),
                  node);
        }
        else
        {
            for (size_t i = 0; i < args_node->children.size(); i++)
            {
                analyze_expression(args_node->children[i]);
                ErlangType arg_type = get_type_from_node(args_node->children[i]);
                if (!is_type_compatible(func_symbol->parameters[i], arg_type))
                {
                    error("Type mismatch in argument " + to_string(i + 1) + " for function " + func_name,
                          args_node->children[i]);
                }
            }
        }
    }

    void analyze_logical_expr(const shared_ptr<TreeNode> &node)
    {
        if (node->children.size() != 2)
        {
            error("Invalid logical expression", node);
            return;
        }

        auto left = node->children[0];
        auto right = node->children[1];
        analyze_expression(left);
        analyze_expression(right);

        auto left_type = get_type_from_node(left);
        auto right_type = get_type_from_node(right);

        if (left_type != ErlangType::BOOLEAN && left_type != ErlangType::UNKNOWN)
        {
            error("Left operand must be boolean", left);
        }
        if (right_type != ErlangType::BOOLEAN && right_type != ErlangType::UNKNOWN)
        {
            error("Right operand must be boolean", right);
        }
    }

    void analyze_comparison(const shared_ptr<TreeNode> &node)
    {
        if (node->children.size() != 2)
        {
            error("Invalid comparison", node);
            return;
        }

        auto left = node->children[0];
        auto right = node->children[1];
        analyze_expression(left);
        analyze_expression(right);

        auto left_type = get_type_from_node(left);
        auto right_type = get_type_from_node(right);

        if (!is_type_compatible(left_type, right_type) &&
            left_type != ErlangType::UNKNOWN &&
            right_type != ErlangType::UNKNOWN)
        {
            error("Types can't compare", node);
        }
    }

    void analyze_arithmetic(const shared_ptr<TreeNode> &node)
    {
        if (node->children.size() != 2)
        {
            error("Invalid arithmetic operation", node);
            return;
        }

        auto left = node->children[0];
        auto right = node->children[1];
        analyze_expression(left);
        analyze_expression(right);

        auto left_type = get_type_from_node(left);
        auto right_type = get_type_from_node(right);

        if (left_type != ErlangType::INTEGER && left_type != ErlangType::FLOAT && left_type != ErlangType::UNKNOWN)
        {
            error("Left operand must be numeric", left);
        }
        if (right_type != ErlangType::INTEGER && right_type != ErlangType::FLOAT && right_type != ErlangType::UNKNOWN)
        {
            error("Right operand must be numeric", right);
        }
    }

    void analyze_assignment(const shared_ptr<TreeNode> &node)
    {
        if (node->children.size() != 2)
        {
            error("Invalid assignment", node);
            return;
        }

        auto left = node->children[0];
        auto right = node->children[1];
        analyze_expression(right);
        ErlangType right_type = get_type_from_node(right);

        if (left->type == "IDENTIFIER")
        {
            auto symbol = symbol_table.lookup(left->value);
            if (symbol)
            {
                if (symbol->is_constant)
                {
                    error("Cannot assign to constant: " + left->value, left);
                }
                else if (symbol->is_initialized)
                {
                    error("Variable '" + left->value + "' is already declared", left);
                }

                if (!is_type_compatible(symbol->type, right_type) &&
                    right_type != ErlangType::UNKNOWN)
                {
                    error("Type mismatch in assignment for variable: " + left->value, left);
                }
                symbol_table.mark_as_initialized(left->value);
            }
            else
            {
                symbol_table.add_symbol(left->value, right_type, false, left->line);
                symbol_table.mark_as_initialized(left->value);
            }
        }
        else if (left->type == "RECORD_ACCESS")
        {
            analyze_record_access(left);
        }
        else
        {
            analyze_expression(left);
        }
    }

    void analyze_if(const shared_ptr<TreeNode> &node)
    {
        for (auto &clause : node->children)
        {
            if (clause->type != "IF_CLAUSE" || clause->children.size() < 2)
            {
                error("Invalid if clause structure", clause);
                continue;
            }

            auto condition_node = clause->children[0];
            if (condition_node->type != "IF_CONDITION" || condition_node->children.empty())
            {
                error("Invalid if condition structure", condition_node);
                continue;
            }

            auto condition = condition_node->children[0];
            analyze_expression(condition);

            if (condition->type == "COMPARISON" ||
                condition->type == "LOGICAL_OR" ||
                condition->type == "LOGICAL_AND")
            {
                continue;
            }

            if (condition->type == "BOOLEAN")
            {
                continue;
            }

            if (condition->type == "IDENTIFIER")
            {
                auto symbol = symbol_table.lookup(condition->value);
                if (symbol && symbol->type == ErlangType::BOOLEAN)
                {
                    continue;
                }
            }

            error("If condition must be boolean expression", condition);

            for (size_t i = 1; i < clause->children.size(); i++)
            {
                analyze_expression(clause->children[i]);
            }
        }
    }

    void analyze_case(const shared_ptr<TreeNode> &node)
    {
        if (node->children.size() < 2)
        {
            error("Invalid case expression", node);
            return;
        }

        auto expr = node->children[0];
        analyze_expression(expr);
        auto expr_type = get_type_from_node(expr);

        for (size_t i = 1; i < node->children.size(); i++)
        {
            auto clause = node->children[i];
            if (clause->children.size() < 2)
            {
                error("Invalid case clause", clause);
                continue;
            }

            auto pattern = clause->children[0];
            analyze_expression(pattern);

            if (expr->type != "FIELD_ACCESS")
            {
                if (!is_type_compatible(expr_type, get_type_from_node(pattern)))
                {
                    error("Case pattern type does not match expression type", pattern);
                }
            }

            for (size_t j = 1; j < clause->children.size(); j++)
            {
                analyze_expression(clause->children[j]);
            }
        }
    }

    void analyze_list(const shared_ptr<TreeNode> &node)
    {
        if (node->children.empty())
            return;

        auto first_type = get_type_from_node(node->children[0]);
        for (size_t i = 1; i < node->children.size(); i++)
        {
            analyze_expression(node->children[i]);
            if (!is_type_compatible(first_type, get_type_from_node(node->children[i])))
            {
                error("List elements must have compatible types", node->children[i]);
            }
        }
    }

    void analyze_tuple(const shared_ptr<TreeNode> &node)
    {
        for (auto &element : node->children)
        {
            analyze_expression(element);
        }
    }

    void analyze_function(const shared_ptr<TreeNode> &node)
    {
        if (node->children.size() < 3)
        {
            error("Invalid function definition", node);
            return;
        }

        auto func_name_node = node->children[0];
        auto args_node = node->children[1];

        symbol_table.enter_scope();

        // Add function parameters to the symbol table
        for (auto &arg : args_node->children)
        {
            if (arg->type != "IDENTIFIER")
            {
                error("Function argument must be an identifier", arg);
                continue;
            }
            if (!symbol_table.add_symbol(arg->value, ErlangType::ANY, false, arg->line))
            {
                error("Duplicate argument name: " + arg->value, arg);
            }
            symbol_table.mark_as_initialized(arg->value);
        }

        // Analyze function body
        for (size_t i = 2; i < node->children.size(); i++)
        {
            analyze_expression(node->children[i]);
        }

        symbol_table.exit_scope();
    }

    void analyze_expression(const shared_ptr<TreeNode> &node)
    {
        if (!node)
            return;

        if (node->type == "FUNCTION_CALL" || node->type == "MODULE_FUNCTION_CALL")
        {
            analyze_function_call(node);
        }
        else if (node->type == "LOGICAL_OR" || node->type == "LOGICAL_AND")
        {
            analyze_logical_expr(node);
        }
        else if (node->type == "COMPARISON")
        {
            analyze_comparison(node);
        }
        else if (node->type == "TERM" || node->type == "FACTOR")
        {
            analyze_arithmetic(node);
        }
        else if (node->type == "ASSIGNMENT")
        {
            analyze_assignment(node);
        }
        else if (node->type == "IF")
        {
            analyze_if(node);
        }
        else if (node->type == "CASE")
        {
            analyze_case(node);
        }
        else if (node->type == "LIST")
        {
            analyze_list(node);
        }
        else if (node->type == "TUPLE")
        {
            analyze_tuple(node);
        }
        else if (node->type == "FUNCTION")
        {
            analyze_function(node);
        }
        else if (node->type == "RECORD_ACCESS")
        {
            analyze_record_access(node);
        }
        else if (node->type == "MODULE")
        {
            analyze_module_declaration(node);
        }
        else if (node->type == "EXPORT")
        {
            analyze_export_declaration(node);
        }
        else if (node->type == "RECORD")
        {
            analyze_record_declaration(node);
        }
        else if (node->type == "FIELD_ACCESS")
        {
            analyze_record_field_access(node);
        }
        else
        {
            for (auto &child : node->children)
            {
                analyze_expression(child);
            }
        }
    }

public:
    SemanticAnalyzer(shared_ptr<TreeNode> ast_root) : root(ast_root) {}

    bool analyze()
    {
        if (!root)
        {
            cerr << "Error: Empty Tree" << endl;
            return false;
        }

        for (auto &child : root->children)
        {
            if (child->type == "MODULE")
            {
                analyze_module_declaration(child);
            }
            else if (child->type == "EXPORT")
            {
                analyze_export_declaration(child);
            }
            else if (child->type == "RECORD")
            {
                analyze_record_declaration(child);
            }
            else if (child->type == "FUNCTION")
            {
                analyze_function(child);
            }
            else
            {
                analyze_expression(child);
            }
        }

        return errors.empty();
    }

    void print_errors()
    {
        if (errors.empty())
        {
            cout << "No semantic errors found." << endl;
        }
        else
        {
            cout << "Semantic errors:" << endl;
            for (const auto &err : errors)
            {
                cout << "  " << err << endl;
            }
        }
    }

    void print_symbol_table()
    {
        cout << "\nSymbol Table:\n";
        cout << "-------------------------------------------------\n";
        cout << "| Scope | Variable Name | Type      | Is Const | Line |\n";
        cout << "-------------------------------------------------\n";

        const auto &scopes = symbol_table.get_scopes();
        for (size_t scope = 0; scope < scopes.size(); ++scope)
        {
            for (const auto &entry : scopes[scope])
            {
                const Symbol &sym = entry.second;
                cout << "| " << setw(5) << scope << " | "
                     << setw(13) << sym.name << " | "
                     << setw(9) << erlangTypeToString(sym.type) << " | "
                     << setw(8) << (sym.is_constant ? "true" : "false") << " | "
                     << setw(4) << sym.line << " |\n";
            }
        }
        cout << "-------------------------------------------------\n";
    }
};