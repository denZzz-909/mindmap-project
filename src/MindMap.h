#pragma once
#include <string>
#include <vector>
#include <unordered_map>

struct Node {
    int id;
    int parentId;
    std::string text;
    float x;
    float y;
};

class MindMap {
    private:
    
        std::unordered_map<int, Node> nodes;
        int nextId = 0;

    public:

        int addNode(int parentId, const std::string& text, float x, float y);

        void removeNode(int id);

        Node* getNode(int id);

        const std::unordered_map<int, Node>& getNodes() const;

        bool isDescendant(int nodeId, int potentialParentId) const;

        //запись в файл и чтение из файла

        bool saveToFile(const std::string& path) const;
        
        bool loadFromFile(const std::string& path);
};