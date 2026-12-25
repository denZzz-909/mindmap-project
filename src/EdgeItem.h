#pragma once
#include <QGraphicsItem>
#include <QPainterPath>

class NodeItem;

class EdgeItem : public QGraphicsItem {
    private:
        NodeItem* from_;
        NodeItem* to_;
        QPainterPath path_;
    public:
        EdgeItem(NodeItem* from, NodeItem* to);
        QRectF boundingRect() const override;
        void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
            QWidget* widget) override;
        void updateGeometry();
};