#include <iostream>
#include <cassert>
#include <windows.h>
#include "MindMap.h"

//Проверки пока просто нагенерены

int main() {
    SetConsoleOutputCP(CP_UTF8);

    MindMap map;
    
    // 1. Добавляем корень и детей
    int root = map.addNode(-1, "Root", 100, 100);
    int child1 = map.addNode(root, "Child 1", 200, 150);
    int child2 = map.addNode(root, "Child 2", 200, 50);
    int grandchild = map.addNode(child1, "Grandchild", 300, 150);

    // 2. Проверяем добавление
    assert(map.getNodes().size() == 4);
    assert(map.getNode(root)->text == "Root");
    
    // 3. Проверяем isDescendant
    assert(map.isDescendant(grandchild, root) == true);
    assert(map.isDescendant(root, child1) == false);

    // 4. Проверяем рекурсивное удаление (удаляем child1, grandchild должен тоже исчезнуть)
    std::cout << "Удаляем Child 1 (id: " << child1 << ")..." << std::endl;
    map.removeNode(child1);
    
    // Должно остаться 2 узла: root и child2
    assert(map.getNodes().size() == 2);
    assert(map.getNode(child1) == nullptr);
    assert(map.getNode(grandchild) == nullptr);
    assert(map.getNode(child2) != nullptr);

    std::cout << "Все тесты пройдены успешно!" << std::endl;
    return 0;
}