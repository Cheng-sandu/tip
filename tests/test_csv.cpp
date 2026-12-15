#include "sqlcsv/csv.hpp"
#include <cassert>
#include <iostream>

void run_csv_tests() {
    using namespace sqlcsv;
    auto row = split_csv_line("a,\"b,c\",d");
    assert(row.size() == 3);
    assert(row[0] == "a");
    assert(row[1] == "b,c");
    assert(row[2] == "d");

    auto row2 = split_csv_line("\"a\"\"b\",c");
    assert(row2.size() == 2);
    assert(row2[0] == "a\"b");
    assert(row2[1] == "c");

    std::cout << "test_csv OK\n";
}