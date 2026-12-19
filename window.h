#pragma once

#include "openglwidget.h"
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QPointF>
#include <memory>

class Window : public OpenGLWidget
{
    Q_OBJECT
public:
    Window();
    ~Window() override;
    void onInit() override;
    void onRender() override;
    void onResize(size_t width, size_t height) override;
    void setIterations(int value);
    void setPalette(int value);
    void resetView();
protected:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
private:
    QPointF offset(const QPointF &position, double span) const;
    QPointF center_{-0.65, 0.0};
    QPointF lastPosition_;
    double span_ = 3.2;
    int iterations_ = 200;
    int palette_ = 0;
    bool dragging_ = false;
    QOpenGLBuffer vbo_{QOpenGLBuffer::VertexBuffer};
    QOpenGLVertexArrayObject vao_;
    std::unique_ptr<QOpenGLShaderProgram> program_;
};
