12 sqlcsv — генератор отчётов на основе SQL-подобного языка


Linux / macOS
bash

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/sqlcsv
ctest --test-dir build --output-on-failure

Windows
powershell

cmake -S . -B build -G "Visual Studio 17 2022"
cmake --build build --config Release
.\build\Release\sqlcsv.exe


Поддерживаемый синтаксис
SELECT <колонки | * | агрегаты>
FROM <файл.csv>
[WHERE <колонка> <оператор> <значение>]
[GROUP BY <колонки>]
[ORDER BY <колонка> [ASC|DESC]]
[LIMIT <n>]
[OFFSET <m>];


Агрегаты: `count(*)`, `count(col)`, `sum(col)`, `avg(col)`, `min(col)`, `max(col)`.
Операторы WHERE: `=`, `!=`, `>`, `<`, `>=`, `<=`.


Примеры
SELECT name, avg(grade) FROM examples/students.csv GROUP BY name;
SELECT * FROM examples/students.csv WHERE grade >= 4 ORDER BY grade DESC;
SELECT count(*) FROM examples/students.csv;
SELECT name FROM examples/students.csv ORDER BY name ASC LIMIT 2 OFFSET 1;
