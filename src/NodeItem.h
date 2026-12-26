#pragma once
#include <QGraphicsObject>
#include <QString>
#include <QPointF>

class NodeItem : public QGraphicsObject {
    Q_OBJECT
    private:
        int id_;
        QString text_;
        static constexpr qreal kWidth = 160.0;
        static constexpr qreal kHeight = 50.0;

    public:
        explicit NodeItem(int id, const QString& text, QGraphicsItem* parent = nullptr);

        int id() const { return id_; }
        const QString& text() const { return text_; }

        QRectF boundingRect() const override;
        void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
                   QWidget* widget) override;

        void setText(const QString& text);
    
    signals:
        void positionChanged(int id, const QPointF& newPos);
        void doubleClicked(int id);
    
    protected:
        QVariant itemChange(GraphicsItemChange change, const QVariant& value) override;

        void mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) override;
};