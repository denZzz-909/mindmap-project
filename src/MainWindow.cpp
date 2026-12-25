#include "MainWindow.h"
#include "NodeItem.h"
#include "EdgeItem.h"

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPainter>
#include <QToolBar>
#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QKeySequence>
#include <QFileDialog>
#include <QMessageBox>

#include <QDebug>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("MindMap");
    resize(1200, 800);

    auto* scene = new QGraphicsScene(this);
    scene->setSceneRect(-5000, -5000, 10000, 10000);

    auto* view = new QGraphicsView(scene, this);
    view->setRenderHint(QPainter::Antialiasing);
    view->setDragMode(QGraphicsView::ScrollHandDrag);
    setCentralWidget(view);

    scene_ = scene;
    view_ = view;

    rootId_ = map_.addNode(-1, "Root", 0, 0);
    auto* rootItem = new NodeItem(rootId_, "Root");
    rootItem->setPos(0,0);
    scene_->addItem(rootItem);
    nodeItems_[rootId_] = rootItem;
    connect(rootItem, &NodeItem::positionChanged, this, &MainWindow::onNodeMoved);


    auto* addAct = new QAction("Add a node", this);
    addAct->setShortcut(QKeySequence("Ctrl+Shift+N"));
    addAct->setToolTip("Add a new Node (Ctrl+Shift+N)");
    connect(addAct, &QAction::triggered, this, &MainWindow::onAddNode);
    addToolBar("Tools")->addAction(addAct);

    QMenu* fileMenu = menuBar()->addMenu("File");

    QAction* newAct = fileMenu->addAction("New");
    newAct->setShortcut(QKeySequence::New);
    connect(newAct, &QAction::triggered, this, &MainWindow::onNew);

    QAction* openAct = fileMenu->addAction("Open...");
    openAct->setShortcut(QKeySequence::Open);
    connect(openAct, &QAction::triggered, this, &MainWindow::onOpen);

    QAction* saveAct = fileMenu->addAction("Save...");
    saveAct->setShortcut(QKeySequence::Save);
    connect(saveAct, &QAction::triggered, this, &MainWindow::onSave);
}

void MainWindow::onNodeMoved(int id, const QPointF& newPos) {
    Node* n = map_.getNode(id);
    if (n) {
        n->x = static_cast<float>(newPos.x());
        n->y = static_cast<float>(newPos.y());
    }
    updateEdges();
}

void MainWindow::onAddNode() {
    QPointF center = view_->mapToScene(view_->viewport()->rect().center());

    int parentId = rootId_;
    int id = map_.addNode(parentId, "New Node",
             static_cast<float>(center.x()), static_cast<float>(center.y()));

    auto* item = new NodeItem(id, QString("New Node"));
    item->setPos(center);
    scene_->addItem(item);
    nodeItems_[id] = item;
    connect(item, &NodeItem::positionChanged, this, &MainWindow::onNodeMoved);

    if (parentId != -1) {
        auto itParent = nodeItems_.find(parentId);
        if (itParent != nodeItems_.end()) {
            addEdge(itParent->second, item);
        }
    }
}

void MainWindow::addEdge(NodeItem* from, NodeItem* to) {
    auto* edge = new EdgeItem(from, to);
    scene_->addItem(edge);
    edges_.push_back(edge);
}

void MainWindow::updateEdges() {
    for (auto* e : edges_) e->updateGeometry();
}

void MainWindow::onSave() {
    QString path = QFileDialog::getSaveFileName(this,
        "Save MindMap", "", "MindMap (*.json)");
    if(path.isEmpty()) return;

    if(!map_.saveToFile(path.toStdString())) {
        QMessageBox::warning(this, "Error", "Failed to save file");
    }
}

//DEBUG onOpen
void MainWindow::onOpen() {
    QString path = QFileDialog::getOpenFileName(this,
        "Open MindMap", "", "MindMap (*.json)");
    // qDebug() << "[onOpen] path: " << path;
    if (path.isEmpty()) return;

    bool ok = map_.loadFromFile(path.toStdString());
    // qDebug() << "[onOpen] loadFromFile: " << ok
    //          << "nodes in map: " << map_.getNodes().size();

    if(!ok) {
        QMessageBox::warning(this, "Error", "Failed to load file");
        return;
    }
    rebuildSceneFromMap();
    // qDebug() << "[onOpen] scene items: " << scene_->items().size();
}

void MainWindow::onNew() {
    map_.clear();
    rootId_ = map_.addNode(-1, "Root", 0, 0);
    rebuildSceneFromMap();
}

void MainWindow::rebuildSceneFromMap() {
    scene_->clear();
    nodeItems_.clear();
    edges_.clear();
    rootId_ = -1;

    const auto& nodes = map_.getNodes();

    for (const auto& [id, node] : nodes) {
        auto* item = new NodeItem(id, QString::fromStdString(node.text));
        item->setPos(node.x, node.y);
        scene_->addItem(item);
        nodeItems_[id] = item;
        connect(item, &NodeItem::positionChanged, this, &MainWindow::onNodeMoved);

        if (node.parentId == -1) rootId_ = id;
    }

    for (const auto& [id, node] : nodes) {
        if (node.parentId == -1) continue;
        auto itParent = nodeItems_.find(node.parentId);
        auto itChild = nodeItems_.find(id);
        if (itParent != nodeItems_.end() && itChild != nodeItems_.end()) {
            addEdge(itParent->second, itChild->second);
        }
    }
}