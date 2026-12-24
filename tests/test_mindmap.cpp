#include <gtest/gtest.h>
#include "../src/MindMap.h"
#include <fstream>

TEST(MindMapTest, AddNodeStoresData) {
    MindMap map;
    int id = map.addNode(-1, "Test Node", 10.0f, 20.0f);

    Node* node = map.getNode(id);
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->text, "Test Node");
    EXPECT_FLOAT_EQ(node->x, 10.0f);
    EXPECT_FLOAT_EQ(node->y, 20.0f);
    EXPECT_EQ(node->parentId, -1);
}

TEST(MindMapTest, AddNodeReturnsUniqueId) {
    MindMap map;
    int id1 = map.addNode(-1, "Node 1", 0.0f, 0.0f);
    int id2 = map.addNode(-1, "Node 2", 0.0f, 0.0f);

    EXPECT_NE(id1, id2);
    EXPECT_EQ(id1, 0);
    EXPECT_EQ(id2, 1);
}

TEST(MindMapTest, GetNodeReturnsNullptrForNonexistentNode) {
    MindMap map;
    int id = map.addNode(-1, "Test Node", 10.0f, 20.0f);
    Node* node = map.getNode(id + 1);

    EXPECT_EQ(node, nullptr);
}

TEST(MindMapTest, GetNodesSizeReflectsAddedNodes) {
    MindMap map;
    map.addNode(-1, "Node 1", 0.0f, 0.0f);
    map.addNode(-1, "Node 2", 0.0f, 0.0f);

    EXPECT_EQ(map.getNodes().size(), 2u);
}

TEST(MindMapTest, RemoveNodeDecreasesSize) {
    MindMap map;
    int id1 = map.addNode(-1, "Node 1", 0.0f, 0.0f);
    int id2 = map.addNode(-1, "Node 2", 0.0f, 0.0f);

    map.removeNode(id1);
    EXPECT_EQ(map.getNodes().size(), 1u);
    EXPECT_EQ(map.getNode(id1), nullptr);
}

TEST(MindMapTest, RemoveNodeRemovesChildren) {
    MindMap map;
    int parentId = map.addNode(-1, "Parent", 0.0f, 0.0f);
    int childId = map.addNode(parentId, "Child", 0.0f, 0.0f);
    int grandchildId = map.addNode(childId, "Grandchild", 0.0f, 0.0f);

    map.removeNode(parentId);
    EXPECT_EQ(map.getNode(parentId), nullptr);
    EXPECT_EQ(map.getNode(childId), nullptr);
    EXPECT_EQ(map.getNode(grandchildId), nullptr);
}

TEST(MindMapTest, RemoveNonexistentNodeDoesNotCrash) {
    MindMap map;
    map.addNode(-1, "Node 1", 0.0f, 0.0f);

    map.removeNode(999); // Trying to remove a node that doesn't exist
    EXPECT_EQ(map.getNodes().size(), 1u); // The size should remain unchanged
}

TEST(MindMapTest, RemoveRootRemovesAllNodes) {
    MindMap map;
    int rootId = map.addNode(-1, "0", 0.0f, 0.0f);
    int id1 = map.addNode(rootId, "1", 0.0f, 0.0f);
    int id2 = map.addNode(id1, "2", 0.0f, 0.0f);
    int id3 = map.addNode(id2, "3", 0.0f, 0.0f);

    map.removeNode(rootId);
    EXPECT_EQ(map.getNodes().size(), 0u);
}

TEST(MindMapTest, IsDescendantReturnsTrueForDirectChild) {
    MindMap map;
    int parentId = map.addNode(-1, "Parent", 0.0f, 0.0f);
    int childId = map.addNode(parentId, "Child", 0.0f, 0.0f);

    EXPECT_TRUE(map.isDescendant(childId, parentId));
}

TEST(MindMapTest, IsDescendantReturnsTrueForGrandchild) {
    MindMap map;
    int parentId = map.addNode(-1, "Parent", 0.0f, 0.0f);
    int childId = map.addNode(parentId, "Child", 0.0f, 0.0f);
    int grandchildId = map.addNode(childId, "Grandchild", 0.0f, 0.0f);

    EXPECT_TRUE(map.isDescendant(grandchildId, parentId));
}

TEST(MindMapTest, IsDescendantReturnsFalseForParentToChild) {
    MindMap map;
    int parentId = map.addNode(-1, "Parent", 0.0f, 0.0f);
    int childId = map.addNode(parentId, "Child", 0.0f, 0.0f);

    EXPECT_FALSE(map.isDescendant(parentId, childId));
}

TEST(MindMapTest, IsDescendantReturnsFalseForDifferentBranches) {
    MindMap map;
    int rootId = map.addNode(-1, "Root", 0.0f, 0.0f);
    int child1Id = map.addNode(rootId, "Child 1", 0.0f, 0.0f);
    int child2Id = map.addNode(rootId, "Child 2", 0.0f, 0.0f);

    EXPECT_FALSE(map.isDescendant(child1Id, child2Id));
}

TEST(SerializationTest, SaveLoadRoundTrip) {
    MindMap original;
    int root = original.addNode(-1, "Root", 0, 0);
    int a = original.addNode(root, "A", 100, 50);
    original.addNode(root, "B", 100, -50);

    ASSERT_TRUE(original.saveToFile("test_roundtrip.json"));

    MindMap loaded;
    ASSERT_TRUE(loaded.loadFromFile("test_roundtrip.json"));

    ASSERT_EQ(loaded.getNodes().size(), original.getNodes().size());

    Node* rootLoaded = loaded.getNode(root);
    ASSERT_NE(rootLoaded, nullptr);
    EXPECT_EQ(rootLoaded->text, "Root");
    EXPECT_EQ(rootLoaded->parentId, -1);
    EXPECT_FLOAT_EQ(rootLoaded->x, 0.0f);
    EXPECT_FLOAT_EQ(rootLoaded->y, 0.0f);

    Node* aLoaded = loaded.getNode(a);
    ASSERT_NE(aLoaded, nullptr);
    EXPECT_EQ(aLoaded->text, "A");
    EXPECT_EQ(aLoaded->parentId, root);
    EXPECT_FLOAT_EQ(aLoaded->x, 100.0f);
    EXPECT_FLOAT_EQ(aLoaded->y, 50.0f);
}

TEST(SerializationTest, LoadRestoresNextId) {
    MindMap original;
    original.addNode(-1, "Root", 0, 0);
    original.addNode(0, "Child", 0, 0);
    ASSERT_TRUE(original.saveToFile("test_nextid.json"));

    MindMap loaded;
    ASSERT_TRUE(loaded.loadFromFile("test_nextid.json"));

    int newId = loaded.addNode(-1, "New", 0, 0);
    EXPECT_EQ(newId, 2);
    EXPECT_EQ(loaded.getNodes().size(), 3u);
}

TEST(SerializationTest, LoadNonexistentFileReturnsFalse) {
    MindMap map;
    EXPECT_FALSE(map.loadFromFile("no_such_file_xyz.json"));
}

TEST(SerializationTest, LoadBrokenJsonKeepsMapIntact) {
    {
        std::ofstream f("broken.json");
        f << "{ this is not valid json";
    }
    MindMap map;
    int id = map.addNode(-1, "Keep me", 0, 0);

    EXPECT_FALSE(map.loadFromFile("broken.json"));
    EXPECT_EQ(map.getNodes().size(), 1u);
    EXPECT_NE(map.getNode(id), nullptr);
}