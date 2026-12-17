#include "MindMap.h"
#include <unordered_map>
#include <vector>

int MindMap::addNode(int parentId, const std::string& text, float x, float y) {
    int id = nextId++;
    nodes[id] = Node{id, parentId, text, x, y};
    return id;
}

void MindMap::removeNode(int id) {
    auto it = nodes.find(id);
    if (it == nodes.end()) return;
    
    std::vector<int> children;
    for (const auto& [key, node] : nodes) { // перебираем пары и проверяем их на то, дети ли они
        if (node.parentId == id) {
            children.push_back(key);
        }
    }
    
    for (int child_Id : children) {
        removeNode(child_Id);
    }
    nodes.erase(id);
}

Node* MindMap::getNode(int id) {
    auto it = nodes.find(id);
    if (it != nodes.end()) {
        return &(it->second);
    }
    return nullptr;
}

const std::unordered_map<int, Node>& MindMap::getNodes() const {
    return nodes;
}

bool MindMap::isDescendant(int nodeId, int potentialParentId) const {
    auto it = nodes.find(nodeId);
    while (it != nodes.end()) {
        if (it->second.parentId == potentialParentId) {
            return true;
        }
        it = nodes.find(it->second.parentId);
    }
    return false;
}