# Лаба 1 — Комбинаторика

C++ проект (CLion, macOS). Сборка: CMake, автотесты: Catch2.

## Как запустить тесты

**В CLion:**  
Правый клик по цели `lab_1_tests` → **Run 'lab_1_tests'**  
или меню **Run** → **Run...** → выбрать `lab_1_tests`.

**Из терминала:**
```bash
cd cmake-build-debug
ctest --output-on-failure
```
или напрямую:
```bash
./cmake-build-debug/lab_1_tests
```

## Как добавить свой тест

В файле `tests/lab1_tests.cpp` добавляй блоки:

```cpp
TEST_CASE("Описание проверки", "[тег]") {
    REQUIRE( твоя_функция(аргумент) == ожидаемый_результат );
}
```

- `REQUIRE` — при ошибке тест сразу падает.
- Тег в `"[тег]"` — чтобы запускать только часть тестов: `./lab_1_tests "[тег]"`.

## Git

Репозиторий: https://github.com/V1DeeK/-ombinatorics.git  
После изменений: коммит → `git push`.
