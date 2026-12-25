#include "MindMap.h"
#include "third_party/json.hpp"
#include <unordered_map>
#include <vector>
#include <fstream>
#include <iostream>

using json = nlohmann::json;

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

bool MindMap::saveToFile(const std::string& path) const {
    std::ofstream file(path);
    if(!file.is_open()) return false;

    json j;
    j["version"] = 1;
    j["nextId"] = nextId;
    json arr = json::array();
    
    for (const auto& [key, node] : nodes) {
        json obj = json::object();
        obj["id"] = node.id;
        obj["parentId"] = node.parentId;
        obj["text"] = node.text;
        obj["x"] = node.x;
        obj["y"] = node.y;
        arr.push_back(obj);
    }
    j["nodes"] = arr;

    std::string s = j.dump(2);
    file << s;

    bool fine = file.good();
    file.close();
    return fine;
}

bool MindMap::loadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) return false;

    try {
        json j;
        file >> j;
        int version = j.at("version").get<int>();
        if (version != 1) return false; // здесь была ошибка, на которой я потратил кучу времени, потому что проверял на то что версия 0, а не 1
        int newNextId = j.at("nextId").get<int>();
        std::unordered_map<int, Node> newNodes;
        for (auto& node : j.at("nodes")) {
            Node n;
            n.id = node.at("id").get<int>();
            n.parentId = node.at("parentId").get<int>();
            n.text = node.at("text").get<std::string>();
            n.x = node.at("x").get<float>();
            n.y = node.at("y").get<float>();
            newNodes[n.id] = n;
        }
        nodes = std::move(newNodes);
        nextId = newNextId;

        return true;
    }
    catch (const std::exception& e) {
        std::cout << "[loadFromFile] exception: " << e.what() << std::endl;
        return false;
    }
}

void MindMap::clear() {
    nodes.clear();
    nextId = 0;
}