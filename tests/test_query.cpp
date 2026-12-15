#include "sqlcsv/query.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>

void run_query_tests() {
    using namespace sqlcsv;

    Query q = parse_query("SELECT name, avg(grade) FROM students.csv GROUP BY name ORDER BY avg(grade) DESC LIMIT 5;");
    assert(!q.select_all);
    assert(q.select_cols.size() == 2);
    assert(q.from_file == "students.csv");
    assert(q.has_group_by);
    assert(q.group_by_cols.size() == 1 && q.group_by_cols[0] == "name");
    assert(q.order_by.size() == 1 && q.order_by[0].desc);
    assert(q.limit == 5);

    Query q2 = parse_query("SELECT * FROM data.csv WHERE age >= 18");
    assert(q2.select_all);
    assert(q2.where_conditions.size() == 1);
    assert(q2.where_conditions[0].column == "age");
    assert(q2.where_conditions[0].op == ">=");
    assert(q2.where_conditions[0].value == "18");

    bool threw = false;
    try { parse_query("SELECT FROM x.csv"); }
    catch (const std::exception&) { threw = true; }
    assert(threw);

    std::cout << "test_query OK\n";
}