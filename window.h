#pragma once
#include "openglwidget.h"
#include "gltfloader/gltfmodel.h"
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include <QMatrix4x4>
#include <QSet>
#include <QPointF>
#include <QElapsedTimer>
#include <memory>
#include <array>
class Window : public OpenGLWidget {
public:
 Window(); ~Window() override;
 float morph=.35f,directional=.8f,spot=1.5f,shininess=32,cone=35,radius=.8f,bias=.025f,depthSigma=.15f,strength=2;
 int samples=32,blurRadius=3,mode=0; bool enabled=true;
 void resetCamera();
 void onInit() override;void onRender() override;void onResize(size_t,size_t) override;
protected:
 bool eventFilter(QObject*, QEvent*) override;
 void keyPressEvent(QKeyEvent*) override;void keyReleaseEvent(QKeyEvent*) override;void mousePressEvent(QMouseEvent*) override;void mouseMoveEvent(QMouseEvent*) override;void mouseReleaseEvent(QMouseEvent*) override;void wheelEvent(QWheelEvent*) override;void focusOutEvent(QFocusEvent*) override;
private:
 QOpenGLFunctions_3_3_Core gl;
 std::unique_ptr<GltfModel> cube,room;
 std::unique_ptr<QOpenGLShaderProgram> geometry,ssao,blur,finalPass;
 GLuint fbo[3]{},tex[6]{},vao=0; int w=0,h=0;bool ready=false;
 QVector3D eye;float yaw,pitch,fov;QSet<int> keys;QPointF last;bool looking=false;QElapsedTimer clock;
 std::array<QVector3D,64> kernel;
 QVector3D forward() const;void targets(int,int);void destroyTargets();void bindTex(QOpenGLShaderProgram&,const char*,int,int);void screen();
};
