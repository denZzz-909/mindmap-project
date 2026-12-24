#include "MainWindow.h"
#include "NodeItem.h"
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPainter>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("MindMap");
    resize(1200, 800);

    auto* scene = new QGraphicsScene(this);
    scene->setSceneRect(-5000, -5000, 10000, 10000);

    auto* view = new QGraphicsView(scene, this);
    view->setRenderHint(QPainter::Antialiasing);
    view->setDragMode(QGraphicsView::ScrollHandDrag);
    setCentralWidget(view);

    auto* node = new NodeItem(0, "Test Node");
    node->setPos(0,0);
    scene->addItem(node);
}