#include "EdgeItem.h"
#include "NodeItem.h"
#include <QPainter>

EdgeItem::EdgeItem(NodeItem* from, NodeItem* to) : from_(from), to_(to) {
    setZValue(-1);
    updateGeometry();
}

void EdgeItem::updateGeometry() {
    prepareGeometryChange();

    QPointF p1 = from_->pos();
    QPointF p2 = to_->pos();

    qreal dx = p2.x() - p1.x();
    QPointF c1(p1.x() + dx*0.5, p1.y());
    QPointF c2(p1.x() + dx*0.5, p2.y());

    path_ = QPainterPath(p1);
    path_.moveTo(p1);
    path_.cubicTo(c1, c2, p2);
}

QRectF EdgeItem::boundingRect() const {
    return path_.boundingRect().adjusted(-2, -2, 2, 2);
}

void EdgeItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
QWidget* widget) {
    painter->setPen(QPen(QColor("#94A3B8"), 2));
    painter->setBrush(Qt::NoBrush);
    painter->drawPath(path_);
}