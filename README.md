# Лабораторная работа 6

**Вариант 4 — библиотека.** C++20, STL, SOLID, CQRS.
Три таблицы `std::map`: книги, читатели, выдачи; ключ каждой — положительный ID.

## Структура и устройство

- `models.h` — сущности и критерии поиска.
- `library.h` — хранилище, сервисы команд и запросов.
- `menu.h` — реестры фабрик и интерфейс меню.

Заголовки находятся в `include/`. В `src/` реализации разделены по назначению:
`criteria.cpp`, `commands.cpp`, `queries.cpp`, `factories.cpp`, `menu.cpp`.
`src/main.cpp` — сборка зависимостей; `tests/library_test.cpp` — 12 тестов Google Test.

```mermaid
classDiagram
    Repository <|-- MemoryRepository
    LibraryCommands --> Repository
    LibraryQueries --> Repository
    Loan <|-- HomeLoan
    Loan <|-- RoomLoan
    BookCriterion <|-- YearCriterion
    BookCriterion <|-- AuthorCriterion
```

- Книга: ID, название, автор, год (1–9999); читатель: ID, имя.
  Название, автор и имя не могут быть пустыми. Дубликаты ID отклоняются.
- Выдача ссылается на существующие книгу и читателя. `HomeLoan` разрешает 14 дней,
  `RoomLoan` — 1 день. Это выбранное различие поведения; сроки не заданы в ТЗ.
- Поиск выбирает выдачи по году или автору связанной книги, по точному совпадению.
  Статистика — количество, сумма и среднее разрешённых дней выбранных выдач.
  Топ-N — по сроку по убыванию, при равенстве — по ID по возрастанию.
- `LibraryCommands` изменяет данные, `LibraryQueries` только читает (CQRS).
  Сервисы зависят от абстракций `Repository`, `Loan`, `BookCriterion`.
  Хранилище владеет выдачами через `unique_ptr`; результаты запросов — временные
  указатели только для чтения. После удаления или замены выдачи они недействительны.
- Удаление книги или читателя с выдачами запрещено. `erase` удаляет только выдачи.
  Применяются STL-алгоритмы `for_each`, `transform`, `sort`, `accumulate`, `none_of`, `erase_if`.
- Новый тип: наследник `Loan` и одна регистрация в `makeFactories()`.
  Новый поиск: наследник `BookCriterion` и одна регистрация там же.
  Меню и существующие классы менять не нужно; создание конкретных типов сосредоточено в фабриках.
  Разделение хранения, команд, запросов и меню обеспечивает SRP и слабую связанность.

## Сборка и запуск

Из `~/oop_lab/lab6` в Ubuntu/WSL:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j 4
ctest --test-dir build --output-on-failure
./build/lab_06_main
```

Включены `-Wall -Wextra -Wpedantic`. Google Test берётся из системы или FetchContent.
Для ASan/LSan добавь `-DENABLE_SANITIZERS=ON` к команде CMake и запусти
`ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 ./build/lab_06_tests`.

## Пример команд

Меню интерактивное; строки с пробелами вводятся в кавычках. `help` — все команды.

```text
book add 1 "War and Peace" "Leo Tolstoy" 1869
reader add 1 "Anna Petrova"
loan add 1 1 1 home
loan add 2 1 1 room
find book 1
book edit 1 "War and Peace" "Leo Tolstoy" 1873
list
search author "Leo Tolstoy"
stats year 1873
top 1
erase year 1873
remove book 1
remove reader 1
quit
```

`edit` заменяет запись с указанным ID; `find` и `remove` принимают `book`, `reader` или `loan`.
