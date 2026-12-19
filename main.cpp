#include "window.h"
#include <QApplication>
#include <QSurfaceFormat>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QPushButton>

int main(int argc, char *argv[])
{
    QApplication::setAttribute(Qt::AA_UseDesktopOpenGL);
    QSurfaceFormat format;
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(format);
    QApplication app(argc, argv);
    QWidget root;
    root.setWindowTitle("Mandelbrot | ITMO HW1");
    auto *layout = new QVBoxLayout(&root);
    auto *view = new Window;
    auto *controls = new QHBoxLayout;
    auto *iterations = new QSlider(Qt::Horizontal);
    iterations->setRange(20, 1000);
    iterations->setValue(200);
    auto *label = new QLabel("Iterations: 200");
    controls->addWidget(label);
    controls->addWidget(iterations, 1);
    auto *palette = new QSlider(Qt::Horizontal);
    palette->setRange(0, 100);
    controls->addWidget(new QLabel("Palette"));
    controls->addWidget(palette, 1);
    auto *reset = new QPushButton("Reset view");
    controls->addWidget(reset);
    layout->addLayout(controls);
    layout->addWidget(view, 1);
    QObject::connect(iterations, &QSlider::valueChanged, view, &Window::setIterations);
    QObject::connect(iterations, &QSlider::valueChanged, label, [label](int n) {
        label->setText(QString("Iterations: %1").arg(n));
    });
    QObject::connect(palette, &QSlider::valueChanged, view, &Window::setPalette);
    QObject::connect(reset, &QPushButton::clicked, view, &Window::resetView);
    root.resize(1000, 700);
    root.show();
    return app.exec();
}
