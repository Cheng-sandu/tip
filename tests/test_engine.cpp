#include "sqlcsv/engine.hpp"
#include <cassert>
#include <iostream>
#include <string>

void run_csv_tests();
void run_query_tests();

void run_engine_tests() {
    using namespace sqlcsv;

    Table t;
    t.headers = {"name", "grade"};
    t.rows = {
        {"Alice", "5"},
        {"Bob", "4"},
        {"Alice", "3"},
        {"Bob", "5"},
    };

    Query q = parse_query("SELECT name, avg(grade) FROM x.csv GROUP BY name ORDER BY name ASC");
    auto res = execute_query(q, t);
    assert(res.size() == 2);
    assert(res[0].values[0] == "Alice");
    assert(res[1].values[0] == "Bob");

    Query q2 = parse_query("SELECT name, grade FROM x.csv WHERE grade >= 4 ORDER BY grade DESC");
    auto res2 = execute_query(q2, t);
    assert(res2.size() == 3);

    Query q3 = parse_query("SELECT count(*) FROM x.csv");
    auto res3 = execute_query(q3, t);
    assert(res3.size() == 1);
    assert(res3[0].values[0] == "4");

    Query q4 = parse_query("SELECT name FROM x.csv ORDER BY name ASC LIMIT 2 OFFSET 1");
    auto res4 = execute_query(q4, t);
    assert(res4.size() == 2);

    std::cout << "test_engine OK\n";
}

int main() {
    run_csv_tests();
    run_query_tests();
    run_engine_tests();
    std::cout << "All tests passed\n";
    return 0;
}