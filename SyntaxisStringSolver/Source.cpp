#include <iostream>
#include <string>
#include <unordered_map>
#include <cctype>
#include <cstdlib>

using namespace std;

class Value {
public:
    int num;
};

// Определяем функции
Value sum(Value a, Value b) {
    Value r; r.num = a.num + b.num; return r;
}

Value mult(Value a, Value b) {
    Value r; r.num = a.num * b.num; return r;
}

Value neg(Value a) {
    Value r; r.num = -a.num; return r;
}

Value randomVal() {
    Value r; r.num = rand() % 100; return r;
}

// Универсальное хранилище информации о функциях
struct Function {
    int arity; // количество аргументов
    void* func;
};

// Глобальная таблица функций
unordered_map<string, Function> functions;

// Прототип рекурсивного парсера
Value parseExpression(const string& s, int& pos);

// Пропускаем пробелы
void skipSpaces(const string& s, int& pos) {
    while (pos < (int)s.size() && isspace(s[pos])) pos++;
}

// Разбор числа
Value parseNumber(const string& s, int& pos) {
    skipSpaces(s, pos);
    int start = pos;
    while (pos < (int)s.size() && isdigit(s[pos])) pos++;
    int n = stoi(s.substr(start, pos - start));
    Value v; v.num = n;
    return v;
}

// Разбор идентификатора (имя функции)
string parseIdentifier(const string& s, int& pos) {
    skipSpaces(s, pos);
    int start = pos;
    while (pos < (int)s.size() && (isalpha(s[pos]) || isdigit(s[pos]) || s[pos] == '_')) pos++;
    return s.substr(start, pos - start);
}

// Разбор выражения (число, функция, скобки)
Value parseExpression(const string& s, int& pos) {
    skipSpaces(s, pos);

    if (isdigit(s[pos])) {
        return parseNumber(s, pos);
    }

    string name = parseIdentifier(s, pos);
    skipSpaces(s, pos);

    // Если не функция, ошибка
    if (pos >= (int)s.size() || s[pos] != '(') {
        cerr << "Ошибка: ожидалась '(' после " << name << endl;
        exit(1);
    }

    pos++; // пропускаем '('
    skipSpaces(s, pos);

    // Парсим аргументы
    vector<Value> args;
    if (s[pos] != ')') {
        while (true) {
            Value v = parseExpression(s, pos);
            args.push_back(v);
            skipSpaces(s, pos);

            if (s[pos] == ')') break;
            if (s[pos] != ',') {
                cerr << "Ошибка: ожидалась ',' или ')'\n";
                exit(1);
            }
            pos++;
        }
    }

    pos++; // пропускаем ')'

    // Ищем функцию
    if (!functions.count(name)) {
        cerr << "Неизвестная функция: " << name << endl;
        exit(1);
    }

    Function f = functions[name];
    if (f.arity != (int)args.size()) {
        cerr << "Ошибка: функция " << name << " ожидала " << f.arity
            << " аргументов, но получено " << args.size() << endl;
        exit(1);
    }

    // Вызываем по количеству аргументов
    switch (f.arity) {
    case 0: return ((Value(*)())f.func)();
    case 1: return ((Value(*)(Value))f.func)(args[0]);
    case 2: return ((Value(*)(Value, Value))f.func)(args[0], args[1]);
    default:
        cerr << "Ошибка: неподдерживаемое число аргументов\n";
        exit(1);
    }
}

int main() {
    srand(time(nullptr));

    // Заполняем таблицу функций
    functions["sum"] = { 2, (void*)sum };
    functions["mult"] = { 2, (void*)mult };
    functions["neg"] = { 1, (void*)neg };
    functions["random"] = { 0, (void*)randomVal };

    cout << "Введите выражение: ";
    string s;
    getline(cin, s);

    int pos = 0;
    Value result = parseExpression(s, pos);

    cout << "Результат: " << result.num << endl;
    return 0;
}
