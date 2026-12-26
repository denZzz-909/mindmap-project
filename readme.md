# MindMap — редактор интеллектуальных карт

Курсовая работа по программированию. Приложение на C++17 с графическим
интерфейсом на Qt6 Widgets и модульными тестами на Google Test.

## Цель и решение

Редактор mind map: создание узлов, перетаскивание, редактирование текста,
удаление поддеревьев, связи «родитель → ребёнок» в виде кривых Безье,
сохранение и загрузка карты в JSON, масштабирование.

Ядро (`MindMap`) не зависит от Qt и покрыто тестами GTest. Визуальная часть
построена на Qt Graphics View Framework: `QGraphicsScene` — «мир», `QGraphicsView`
— окно просмотра. Узел — `NodeItem` (`QGraphicsObject`), линия связи — `EdgeItem`
(`QGraphicsItem`), масштабирование — `ZoomableView` (наследник `QGraphicsView`).

Внешние зависимости: Qt6 (Widgets), Google Test, nlohmann/json (один заголовок
`src/third_party/json.hpp`).

## Возможности

- Создание корневого узла при старте; добавление дочерних узлов от выделенного
  (или от корня, если ничего не выделено).
- Перетаскивание узлов мышью; линии-связи пересчитываются на лету.
- Редактирование текста узла по двойному клику.
- Удаление выделенного узла вместе с поддеревом и инцидентными рёбрами.
  Корень удалить нельзя — выводится предупреждение.
- Масштабирование: Ctrl + колесо мыши, сброс — Ctrl+0. Точка под курсором
  остаётся на месте (`AnchorUnderMouse`).
- Панорамирование: перетаскивание пустого места сцены; обычное колесо — скролл.
- Меню File: New (с подтверждением, если карта не пуста), Open, Save (JSON).
- 16 модульных тестов GTest: 12 на логику ядра, 4 на сериализацию.

## Структура

- `src/main.cpp` — точка входа, `QApplication`, показ главного окна.
- `src/MindMap.h`, `src/MindMap.cpp` — ядро: `Node`, `MindMap`
  (add/remove/get/isDescendant/clear), JSON save/load.
- `src/NodeItem.h`, `src/NodeItem.cpp` — графический узел: отрисовка,
  перетаскивание, выделение, сигналы `positionChanged`, `doubleClicked`.
- `src/EdgeItem.h`, `src/EdgeItem.cpp` — линия связи (кривая Безье), пересчёт
  при перемещении узлов.
- `src/ZoomableView.h` — header-only `QGraphicsView` с зумом по Ctrl+колесо.
- `src/MainWindow.h`, `src/MainWindow.cpp` — главное окно, тулбар, меню,
  связывание UI и ядра.
- `src/third_party/json.hpp` — nlohmann/json (single header).
- `tests/test_mindmap.cpp` — 16 тестов Google Test.
- `CMakeLists.txt` — сборка приложения и тестов.
- `README.md` — этот файл.

## Сборка

Требования: CMake ≥ 3.16, Qt6 (модуль Widgets), Google Test, MinGW-w64
(MSYS2 `mingw64`). Путь к Qt задан в `CMakeLists.txt` строкой
`set(CMAKE_PREFIX_PATH "C:/Qt/6.12.1/mingw_64")` — при другой версии/пути
поправьте её.

Сборку советую вести в терминале **MSYS2 MinGW 64-bit**.

```bash
mkdir build && cd build

cmake -G "MinGW Makefiles" \
  -DCMAKE_C_COMPILER="C:/msys64/mingw64/bin/gcc.exe" \
  -DCMAKE_CXX_COMPILER="C:/msys64/mingw64/bin/g++.exe" \
  ..

cmake --build . --parallel 1