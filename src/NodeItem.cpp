#include "NodeItem.h"
#include <QStyleOptionGraphicsItem>
#include <QPainter>
#include <QGraphicsSceneMouseEvent>

NodeItem::NodeItem(int id, const QString& text, QGraphicsItem* parent)
: QGraphicsObject(parent), id_(id), text_(text) {
    setFlag(QGraphicsItem::ItemIsMovable, true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
}

QRectF NodeItem::boundingRect() const {
    return QRectF(-kWidth / 2, -kHeight / 2, kWidth, kHeight);
}

void NodeItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
QWidget* widget) {
    QRectF rect = boundingRect();

    QColor border = (option->state & QStyle::State_Selected)
    ? QColor("#2563EB")
    : QColor("#94A3B8");

    painter->setPen(QPen(border, 2));
    painter->setBrush(QColor("#FFFFFF"));
    painter->drawRoundedRect(rect, 12, 12);

    painter->setPen(QColor("#1E293B"));
    QFont font("Segoe UI", 11);
    painter->setFont(font);
    painter->drawText(rect, Qt::AlignCenter, text_);
}

QVariant NodeItem::itemChange(GraphicsItemChange change, const QVariant& value) {
    if (change == ItemPositionHasChanged) {
        emit positionChanged(id_, value.toPointF());
    }
    return QGraphicsObject::itemChange(change, value);
}

void NodeItem::setText(const QString& text) {
    text_ = text;
    update();
}

void NodeItem::mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) {
    emit doubleClicked(id_);
    QGraphicsObject::mouseDoubleClickEvent(event);
}