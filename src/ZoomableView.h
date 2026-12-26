#pragma once
#include <QGraphicsView>
#include <QWheelEvent>

class ZoomableView : public QGraphicsView {
    public:
        using QGraphicsView::QGraphicsView;

        void resetZoom() { resetTransform(); }
    
    protected:
        void wheelEvent(QWheelEvent* e) override {
            if (!(e->modifiers() & Qt::ControlModifier)) {
                QGraphicsView::wheelEvent(e);
                return;
            }
            const double factor = e->angleDelta().y() > 0 ? 1.15 : 1.0 / 1.15;
            scale(factor, factor);
            e->accept();
        }
};