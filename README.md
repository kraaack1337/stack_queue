<div align="center">

# 📦 DataStructuresProject

**Реализация базовых структур данных на C++17 с итеративной сортировкой слиянием за `O(n log n)` и `O(1)` памяти**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.14+-064F8C?style=for-the-badge&logo=cmake&logoColor=white)
![GoogleTest](https://img.shields.io/badge/Tests-GoogleTest-4285F4?style=for-the-badge&logo=google&logoColor=white)
![Memory](https://img.shields.io/badge/Aux%20Memory-O(1)-2EA44F?style=for-the-badge)

</div>

---

## 📋 О проекте

Проект содержит шаблонные (`template <typename T>`) реализации классических структур данных без использования готовых контейнеров STL:
* **`ForwardList<T>`** — односвязный список с поддержкой итераторов, семантики перемещения, операторов сравнения/ввода-вывода и **устойчивой итеративной сортировки слиянием (Bottom-Up Merge Sort)**.
* **`Stack<T>`** — стек (LIFO).
* **`Queue<T>`** — очередь (FIFO).

> [!TIP]
> Сортировка `ForwardList::sort()` не использует рекурсию и не требует конструктора по умолчанию для типа `T`. Все перестановки выполняются исключительно перенаправлением указателей `next`.

---

## ⚡ Асимптотическая сложность (`ForwardList`)

| Операция | Временная сложность | Доп. память | Примечание |
| :--- | :---: | :---: | :--- |
| `push_front` / `pop_front` | `O(1)` | `O(1)` | Работа с головой списка |
| `insert_after` / `erase_after` | `O(1)` | `O(1)` | По переданному итератору |
| `front` / `empty` | `O(1)` | `O(1)` | — |
| `clear` / копирование | `O(n)` | `O(1)` / `O(n)` | Глубокое копирование (Rule of Five) |
| **`sort()`** | **`Θ(n log n)`** | **`O(1)`** | **Устойчивая (Bottom-Up Merge Sort)** |

---

## 🔀 Как работает `ForwardList::sort()`

Вместо рекурсивного подхода (Top-Down), который тратит `O(log n)` памяти на стек вызовов, используется **восходящий итеративный алгоритм (Bottom-Up)**. Список проходит через раунды с шагом `step = 1, 2, 4, 8...`, на каждом шаге разрезаясь на пары блоков (`split`) и склеиваясь обратно (`merge`).



<div align="center">
  <img src="algorithm_overview.svg" alt="Архитектура Bottom-Up Merge Sort" width="100%">
</div>

<br>

### Визуализация алгоритма на примере `[5, 2, 8, 1, 9]`

<br>

<div align="center">
  <img src="sort_rounds_anim.svg" alt="Анимация раундов Bottom-Up Merge Sort" width="100%">
</div>

## 📂 Структура проекта

```text
STACK_QUEUE/
├── includes/
│   ├── forwardlist.h        # Реализация ForwardList + Bottom-Up Merge Sort
│   ├── queue.h              # Реализация Queue
│   └── stack.h              # Реализация Stack
├── tests/
│   ├── test_forwardlist.cpp # Unit-тесты списка и сортировки (включая стабильность)
│   ├── test_queue.cpp       # Unit-тесты очереди
│   └── test_stack.cpp       # Unit-тесты стека
├── main.cpp                 # Замер времени работы сортировки
└── CMakeLists.txt           # Конфигурация сборки и FetchContent для GoogleTest
```

---

## 🛠️ Сборка и запуск

Проект использует **CMake** и автоматически загружает **GoogleTest** через `FetchContent`.

```bash
# 1. Конфигурация (Release нужен для корректных замеров времени с -O3)
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release

# 2. Сборка всех целей (тесты + бенчмарк)
cmake --build build
```

### Запуск unit-тестов
```bash
./build/run_tests
# или через CTest:
ctest --test-dir build --output-on-failure
```

### Запуск замера времени (`main.cpp`)
```bash
./build/main_app
```

---

## 💻 Пример использования

<details>
<summary><b>Нажмите, чтобы развернуть пример кода</b></summary>

```cpp
#include "forwardlist.h"
#include <iostream>

int main() {
    ForwardList<int> fl;
    for (int x : {9, 1, 8, 2, 5}) {
        fl.push_front(x);
    }

    std::cout << "До сортировки:    " << fl << "\n";
    fl.sort();
    std::cout << "После сортировки: " << fl << "\n";

    return 0;
}
```

**Вывод:**
```text
До сортировки:    [5, 2, 8, 1, 9]
После сортировки: [1, 2, 5, 8, 9]
```

</details>