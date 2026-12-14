# SEC6 — Security Analysis Report

Учебный статический анализатор исходного кода C/C++ на C++17. Ищет потенциально опасные функции по правилам JSON и проверяет числовой аргумент размера у `snprintf` и `fgets`. Формирует текстовый отчёт.

## Сборка

Требуются CMake 3.24+, компилятор C++17 и доступ к GitHub для загрузки зависимостей nlohmann/json и Google Test.

```powershell
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Запуск (Windows, MinGW)

Из корневой папки проекта:

```powershell
.\build\SEC6.exe examples
.\build\SEC6.exe examples/second.cpp report.txt rules/default_rules.json
```

Аргументы: путь к файлу или каталогу, необязательный путь к отчёту (по умолчанию `report.txt`), необязательный путь к правилам (по умолчанию `rules/default_rules.json`).
