#pragma once
#include "MindMap.h"
#include "NodeItem.h"
#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QPointF>
#include <unordered_map>
#include <vector>

class EdgeItem;

class MainWindow : public QMainWindow {
    Q_OBJECT
    private:
        MindMap map_;
        int rootId_ = -1;
        std::unordered_map<int, NodeItem*> nodeItems_;
        QGraphicsScene* scene_ = nullptr;
        QGraphicsView* view_ = nullptr;
        std::vector<EdgeItem*> edges_;

    public:
        explicit MainWindow(QWidget* parent = nullptr);

    private slots:
        void onAddNode();
        void onNodeMoved(int id, const QPointF& newPos);
        void onSave();
        void onOpen();
        void onNew();
        void onNodeDoubleClicked(int id);

        void onDeleteSelected();

    private:
        void addEdge(NodeItem* from, NodeItem* to);
        void updateEdges();
        void rebuildSceneFromMap();
};
