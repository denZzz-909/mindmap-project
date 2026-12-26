#include "MainWindow.h"
#include "NodeItem.h"
#include "EdgeItem.h"
#include "ZoomableView.h"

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
#include <QInputDialog>
#include <QLineEdit>
#include <QShortcut>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("MindMap");
    resize(1200, 800);

    auto* scene = new QGraphicsScene(this);
    scene->setSceneRect(-5000, -5000, 10000, 10000);

    auto* view = new ZoomableView(scene, this);
    view->setRenderHint(QPainter::Antialiasing);
    view->setDragMode(QGraphicsView::ScrollHandDrag);
    view->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setCentralWidget(view);

    scene_ = scene;
    view_ = view;

    auto* resetZoomAct = new QAction("Reset zoom", this);
    resetZoomAct->setShortcut(QKeySequence("Ctrl+0"));
    connect(resetZoomAct, &QAction::triggered, this, [this]() {
        static_cast<ZoomableView*>(view_)->resetZoom();
    });
    addAction(resetZoomAct);

    rootId_ = map_.addNode(-1, "Root", 0, 0);
    auto* rootItem = new NodeItem(rootId_, "Root");
    rootItem->setPos(0,0);
    scene_->addItem(rootItem);
    nodeItems_[rootId_] = rootItem;
    connect(rootItem, &NodeItem::positionChanged, this, &MainWindow::onNodeMoved);
    connect(rootItem, &NodeItem::doubleClicked, this, &MainWindow::onNodeDoubleClicked);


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


    QMenu* editMenu = menuBar()->addMenu("Edit");

    QAction* delAct = editMenu->addAction("Delete selected");
    delAct->setShortcut(QKeySequence::Delete);
    connect(delAct, &QAction::triggered, this, &MainWindow::onDeleteSelected);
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
    auto selected = scene_->selectedItems();
    if (!selected.isEmpty()) {
        if (auto* sel = dynamic_cast<NodeItem*>(selected.first())) {
            parentId = sel->id();
        }
    }

    QPointF pos;
    if (parentId != -1 && nodeItems_.count(parentId)) {
        pos = nodeItems_[parentId]->pos() + QPointF(220, 0);
    } else {
        pos = center;
    }

    int id = map_.addNode(parentId, "New Node",
             static_cast<float>(pos.x()), static_cast<float>(pos.y()));

    auto* item = new NodeItem(id, QString("New Node"));
    item->setPos(pos);
    scene_->addItem(item);
    nodeItems_[id] = item;
    connect(item, &NodeItem::positionChanged, this, &MainWindow::onNodeMoved);
    connect(item, &NodeItem::doubleClicked, this, &MainWindow::onNodeDoubleClicked);

    if (parentId != -1) {
        auto itParent = nodeItems_.find(parentId);
        if (itParent != nodeItems_.end()) {
            addEdge(itParent->second, item);
        }
    }

    scene_->clearSelection();
    item->setSelected(true);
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

void MainWindow::onOpen() {
    if (map_.getNodes().size() > 1) {
        auto reply = QMessageBox::question(
            this, "New MindMap", "Open another mind map? The current will be lost!",
            QMessageBox::Yes | QMessageBox::No
        );
        if (reply != QMessageBox::Yes) return;
    }

    QString path = QFileDialog::getOpenFileName(this,
        "Open MindMap", "", "MindMap (*.json)");
    if (path.isEmpty()) return;

    bool ok = map_.loadFromFile(path.toStdString());

    if(!ok) {
        QMessageBox::warning(this, "Error", "Failed to load file");
        return;
    }
    rebuildSceneFromMap();
}

void MainWindow::onNew() {
    if (map_.getNodes().size() > 1) {
        auto reply = QMessageBox::question(
            this, "New MindMap", "Create a new mind map? The current will be lost!",
            QMessageBox::Yes | QMessageBox::No
        );
        if (reply != QMessageBox::Yes) return;
    }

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
        connect(item, &NodeItem::doubleClicked, this, &MainWindow::onNodeDoubleClicked);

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

void MainWindow::onNodeDoubleClicked(int id) {
    Node* n = map_.getNode(id);
    if (!n) return;

    auto it = nodeItems_.find(id);
    if(it == nodeItems_.end()) return;

    bool ok = false;
    QString newText = QInputDialog::getText(
        this,
        "Edit node",
        "Text: ",
        QLineEdit::Normal,
        QString::fromStdString(n->text),
        &ok
    );

    if (!ok) return;
    if (newText.trimmed().isEmpty()) return;

    n->text = newText.toStdString();
    it->second->setText(newText);
}

void MainWindow::onDeleteSelected() {
    auto selected = scene_->selectedItems();
    if (selected.isEmpty()) return;

    for (QGraphicsItem* gi : selected) {
        if (auto* ni = dynamic_cast<NodeItem*>(gi)) {
            if (ni->id() == rootId_) {
                QMessageBox::information(this, "Delete", "Can't delete the root node.");
                return;
            }
        }
    }

    for (QGraphicsItem* gi : selected) {
        if (auto* ni = dynamic_cast<NodeItem*>(gi)) {
            map_.removeNode(ni->id());
        }
    }

    rebuildSceneFromMap();
}