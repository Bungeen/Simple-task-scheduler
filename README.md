# Simple task scheduler

---

Библиотека простого шедулера задач на C++, основанный на графах с поддержкой ленивых вычислений

---

## ⭐ Особенности

* Возможность добавления задач через лямбда
* Возможность добавления задач через указатель на метод класса
* Поддержка до двух внешних аргументов
* Выполнение только необходимых задач
* Выполнение всего графа задач
* Преобразование типов при получении значений
* [Callable object](https://en.cppreference.com/w/cpp/named_req/Callable)
* Поддержка Rvalue, Pointers
* Использование `type_traits`

---

## 📚 API Reference

 - **add** - принимает в качестве аргумента задание для шедулера. Возвращает объект описывающий добавленную таску.
 - **getFutureResult<T>** - возвращает объект, из которого в будущем можно получить результат задания, переданного в качестве результата типа Т
 - **getResult<T>** - возвращает результат выполнения задания определенного типа. Вычисляет его если оно еще не подсчитано, при это не происходит вычисления не нужных заданий
 - **executeAll** - выполняет все запланированные задания

---

## 🚀 Быстрый старт

### Задача

Нахождение корней квадратного уравнения с однократным подсчётом корня.

### Возможная реализация

```cpp
#include "scheduler.h"

struct AddNumber {
    float add(float a) const {
        return a + number;
    }

    float number;
};

int main(int argc, char** argv) {
    float a = 1;
    float b = -2;
    float c = 0;
    AddNumber add{
        .number = 3
    };

    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](float a, float c) {return -4 * a * c;}, a, c);

    auto id2 = scheduler.add([](float b, float v) {return b * b + v;}, b, scheduler.getFutureResult<float>(id1));

    auto id3 = scheduler.add([](float b, float d) {return -b + std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));

    auto id4 = scheduler.add([](float b, float d) {return -b - std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));

    auto id5 = scheduler.add([](float a, float v) {return v / (2 * a);}, a, scheduler.getFutureResult<float>(id3));

    auto id6 = scheduler.add([](float a, float v) {return v / (2 * a);}, a, scheduler.getFutureResult<float>(id4));

    auto id7 = scheduler.add(&AddNumber::add, add, scheduler.getFutureResult<float>(id6));

    scheduler.executeAll();

    std::cout << "x1 = " << scheduler.getResult<int>(id5) << std::endl;
    std::cout << "x2 = " << scheduler.getResult<int>(id6) << std::endl;
    std::cout << "x3 = " << scheduler.getResult<int>(id7) << std::endl;

    return 0;
}
```

---

## 🔁 Сборка и запуск утилиты

Для сборки используется `CMake` от версии `3.12` и `Cpp Standart 23`

Пример сборки:
```bash
mkdir build
cd build
cmake ..
cmake --build .
```