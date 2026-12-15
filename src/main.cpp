#include "sqlcsv/csv.hpp"
#include "sqlcsv/query.hpp"
#include "sqlcsv/engine.hpp"
#include "sqlcsv/printer.hpp"

#include <iostream>
#include <string>
#include <exception>

int main() {
    using namespace sqlcsv;
    std::string query;
    std::cout << "Введите SQL-запрос: ";
    std::getline(std::cin, query);
    std::cout << "\n";

    try {
        Query q = parse_query(query);
        Table table = read_csv(q.from_file);
        auto result = execute_query(q, table);
        print_result(q.select_all ? table.headers : q.select_cols, result);
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}