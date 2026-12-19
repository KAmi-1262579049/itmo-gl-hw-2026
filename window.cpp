#include "window.h"
#include <QMouseEvent>
#include <QWheelEvent>
#include <QVector2D>
#include <QDebug>
#include <algorithm>
#include <cmath>

Window::Window()
{
    setCursor(Qt::OpenHandCursor);
}

Window::~Window()
{
    if (context()) {
        makeCurrent();
        program_.reset();
        vao_.destroy();
        vbo_.destroy();
        doneCurrent();
    }
}

void Window::onInit()
{
    glClearColor(0, 0, 0, 1);
    program_ = std::make_unique<QOpenGLShaderProgram>();
    if (!program_->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/template.vs") ||
        !program_->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/template.fs") ||
        !program_->link()) {
        qCritical() << program_->log();
        program_.reset();
        return;
    }
    const GLfloat vertices[] = {-1,-1, 1,-1, -1,1, 1,1};
    vao_.create();
    vao_.bind();
    vbo_.create();
    vbo_.bind();
    vbo_.allocate(vertices, sizeof(vertices));
    program_->bind();
    program_->enableAttributeArray(0);
    program_->setAttributeBuffer(0, GL_FLOAT, 0, 2, 2 * sizeof(GLfloat));
    vao_.release();
    vbo_.release();
    program_->release();
}

void Window::onRender()
{
    glClear(GL_COLOR_BUFFER_BIT);
    if (!program_) return;
    program_->bind();
    program_->setUniformValue("center", QVector2D(center_));
    program_->setUniformValue("span", float(span_));
    program_->setUniformValue("aspect", float(width()) / std::max(1, height()));
    program_->setUniformValue("iterations", iterations_);
    program_->setUniformValue("palette", float(palette_) / 100.0f);
    vao_.bind();
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    vao_.release();
    program_->release();
}

void Window::onResize(size_t, size_t)
{
    // QOpenGLWidget sets the framebuffer viewport before paintGL.
}

QPointF Window::offset(const QPointF &p, double span) const
{
    const double h = std::max(1, height());
    return QPointF((p.x() - width() / 2.0) / h * span,
                   (height() / 2.0 - p.y()) / h * span);
}

void Window::wheelEvent(QWheelEvent *event)
{
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
    const QPointF p = event->position();
#else
    const QPointF p = event->posF();
#endif
    const double next = std::clamp(span_ * std::exp(-event->angleDelta().y() / 600.0), 0.0001, 20.0);
    center_ += offset(p, span_) - offset(p, next);
    span_ = next;
    update();
    event->accept();
}

void Window::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dragging_ = true;
        lastPosition_ = event->pos();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
    }
}

void Window::mouseMoveEvent(QMouseEvent *event)
{
    if (!dragging_) return;
    const QPointF p = event->pos();
    center_ += offset(lastPosition_, span_) - offset(p, span_);
    lastPosition_ = p;
    update();
}

void Window::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dragging_ = false;
        setCursor(Qt::OpenHandCursor);
    }
}

void Window::setIterations(int value) { iterations_ = value; update(); }
void Window::setPalette(int value) { palette_ = value; update(); }
void Window::resetView() { center_ = QPointF(-0.65, 0); span_ = 3.2; update(); }
