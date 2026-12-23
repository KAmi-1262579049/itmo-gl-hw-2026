#include "window.h"
#include "gltfloader/gltfloader.h"
#include <QKeyEvent>
#include <QApplication>
#include <QComboBox>
#include <QAbstractItemView>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QFocusEvent>
#include <QTimer>
#include <QtMath>
#include <algorithm>
#include <random>
#include <QDebug>
Window::Window(){setFocusPolicy(Qt::StrongFocus);qApp->installEventFilter(this);resetCamera();auto timer=new QTimer(this);connect(timer,&QTimer::timeout,this,[this]{update();});timer->start(16);}
void Window::resetCamera(){eye=QVector3D(13,10,17);yaw=-127;pitch=-24;fov=50;keys.clear();update();}
QVector3D Window::forward() const {float y=qDegreesToRadians(yaw),p=qDegreesToRadians(pitch);return QVector3D(cos(y)*cos(p),sin(p),sin(y)*cos(p)).normalized();}
Window::~Window(){qApp->removeEventFilter(this);if(context()){makeCurrent();cube.reset();room.reset();geometry.reset();ssao.reset();blur.reset();finalPass.reset();if(ready){destroyTargets();gl.glDeleteVertexArrays(1,&vao);}doneCurrent();}}
static std::unique_ptr<QOpenGLShaderProgram> program(const char* v,const char* f){auto p=std::make_unique<QOpenGLShaderProgram>();if(!p->addShaderFromSourceFile(QOpenGLShader::Vertex,v)||!p->addShaderFromSourceFile(QOpenGLShader::Fragment,f)||!p->link())qFatal("Shader error: %s",qPrintable(p->log()));return p;}
void Window::onInit(){if(!gl.initializeOpenGLFunctions())qFatal("OpenGL 3.3 required");geometry=program(":/shaders/template.vs",":/shaders/template.fs");ssao=program(":/shaders/fullscreen.vs",":/shaders/ssao.fs");blur=program(":/shaders/fullscreen.vs",":/shaders/blur.fs");finalPass=program(":/shaders/fullscreen.vs",":/shaders/final.fs");cube=std::make_unique<GltfModel>();room=std::make_unique<GltfModel>();GltfLoader a,b;if(a.loadModel(*cube,":/models/cube.glb")||b.loadModel(*room,":/models/room.glb"))qFatal("GLTF load failed");cube->onInit(*geometry);room->onInit(*geometry);gl.glGenVertexArrays(1,&vao);std::mt19937 rng(42);std::uniform_real_distribution<float> u(0,1);for(int i=0;i<64;i++){QVector3D v(u(rng)*2-1,u(rng)*2-1,u(rng));float t=i/63.f;kernel[i]=v.normalized()*u(rng)*(.1f+.9f*t*t);}ready=true;clock.start();}
void Window::destroyTargets(){gl.glDeleteFramebuffers(3,fbo);gl.glDeleteTextures(6,tex);}
void Window::targets(int W,int H){if(w==W&&h==H)return;destroyTargets();w=W;h=H;gl.glGenFramebuffers(3,fbo);gl.glGenTextures(6,tex);for(int i=0;i<6;i++){gl.glBindTexture(GL_TEXTURE_2D,tex[i]);gl.glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);gl.glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);gl.glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);gl.glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);gl.glTexImage2D(GL_TEXTURE_2D,0,i==3?GL_DEPTH_COMPONENT24:(i>=4?GL_R16F:GL_RGBA16F),w,h,0,i==3?GL_DEPTH_COMPONENT:(i>=4?GL_RED:GL_RGBA),GL_FLOAT,nullptr);}gl.glBindFramebuffer(GL_FRAMEBUFFER,fbo[0]);for(int i=0;i<3;i++)gl.glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0+i,GL_TEXTURE_2D,tex[i],0);gl.glFramebufferTexture2D(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,tex[3],0);GLenum buffers[]={GL_COLOR_ATTACHMENT0,GL_COLOR_ATTACHMENT1,GL_COLOR_ATTACHMENT2};gl.glDrawBuffers(3,buffers);if(gl.glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE)qFatal("Geometry framebuffer incomplete");for(int i=1;i<3;i++){gl.glBindFramebuffer(GL_FRAMEBUFFER,fbo[i]);gl.glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tex[i+3],0);gl.glDrawBuffer(GL_COLOR_ATTACHMENT0);if(gl.glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE)qFatal("AO framebuffer incomplete");}gl.glBindFramebuffer(GL_FRAMEBUFFER,defaultFramebufferObject());}
void Window::bindTex(QOpenGLShaderProgram& p,const char* name,int unit,int index){gl.glActiveTexture(GL_TEXTURE0+unit);gl.glBindTexture(GL_TEXTURE_2D,tex[index]);p.setUniformValue(name,unit);}
void Window::screen(){gl.glBindVertexArray(vao);gl.glDrawArrays(GL_TRIANGLES,0,3);gl.glBindVertexArray(0);}
void Window::onResize(size_t,size_t){}
void Window::onRender(){if(!ready)return;targets(std::max(1,qRound(width()*devicePixelRatioF())),std::max(1,qRound(height()*devicePixelRatioF())));float dt=std::min(.05f,clock.restart()/1000.f);QVector3D f=forward(),right=QVector3D::crossProduct(f,QVector3D(0,1,0)).normalized(),move; if(keys.contains(Qt::Key_W))move+=f;if(keys.contains(Qt::Key_S))move-=f;if(keys.contains(Qt::Key_D))move+=right;if(keys.contains(Qt::Key_A))move-=right;if(keys.contains(Qt::Key_Space))move+=QVector3D(0,1,0);if(keys.contains(Qt::Key_Control))move-=QVector3D(0,1,0);eye+=move.normalized()*dt*(keys.contains(Qt::Key_Shift)?8:3);QMatrix4x4 view,proj,model;view.lookAt(eye,eye+f,QVector3D(0,1,0));proj.perspective(fov,float(w)/h,.1f,60);auto inv=proj.inverted();gl.glViewport(0,0,w,h);gl.glBindFramebuffer(GL_FRAMEBUFFER,fbo[0]);gl.glEnable(GL_DEPTH_TEST);gl.glDisable(GL_CULL_FACE);gl.glClearColor(0,0,0,0);gl.glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);geometry->bind();geometry->setUniformValue("view",view);geometry->setUniformValue("projection",proj);geometry->setUniformValue("lightDir",view.mapVector(QVector3D(-.6f,-1,-.4f)));geometry->setUniformValue("spotPos",view.map(QVector3D(2,9,6)));geometry->setUniformValue("spotDir",view.mapVector(QVector3D(-2,-8,-6)));geometry->setUniformValue("directional",directional);geometry->setUniformValue("spot",spot);geometry->setUniformValue("shininess",shininess);geometry->setUniformValue("cone",cone);geometry->setUniformValue("model",model);geometry->setUniformValue("morph",0.f);geometry->setUniformValue("color",QVector3D(.32f,.38f,.46f));geometry->setUniformValue("useVertexColor",true);room->onRender(*geometry);geometry->bind();model.translate(0,.65f,3.7f);model.scale(.55f);geometry->setUniformValue("useVertexColor",false);geometry->setUniformValue("model",model);geometry->setUniformValue("morph",morph);geometry->setUniformValue("color",QVector3D(.08f,.48f,.43f));cube->onRender(*geometry);gl.glDisable(GL_DEPTH_TEST);gl.glBindFramebuffer(GL_FRAMEBUFFER,fbo[1]);ssao->bind();bindTex(*ssao,"depthTex",0,3);bindTex(*ssao,"normalTex",1,2);ssao->setUniformValue("projection",proj);ssao->setUniformValue("invProjection",inv);ssao->setUniformValueArray("kernel",kernel.data(),64);ssao->setUniformValue("samples",samples);ssao->setUniformValue("radius",radius);ssao->setUniformValue("bias",bias);screen();ssao->release();gl.glBindFramebuffer(GL_FRAMEBUFFER,fbo[2]);blur->bind();bindTex(*blur,"aoTex",0,4);bindTex(*blur,"depthTex",1,3);bindTex(*blur,"normalTex",2,2);blur->setUniformValue("invProjection",inv);blur->setUniformValue("blurRadius",blurRadius);blur->setUniformValue("depthSigma",depthSigma);screen();blur->release();gl.glBindFramebuffer(GL_FRAMEBUFFER,defaultFramebufferObject());finalPass->bind();bindTex(*finalPass,"directTex",0,0);bindTex(*finalPass,"ambientTex",1,1);bindTex(*finalPass,"aoTex",2,5);bindTex(*finalPass,"depthTex",3,3);bindTex(*finalPass,"normalTex",4,2);finalPass->setUniformValue("mode",mode);finalPass->setUniformValue("enabled",enabled);finalPass->setUniformValue("strength",strength);finalPass->setUniformValue("invProjection",inv);screen();finalPass->release();}
static int cameraKey(QKeyEvent* e) {
#ifdef Q_OS_WIN
    switch (e->nativeScanCode() & 0xff) {
    case 0x11: return Qt::Key_W;
    case 0x1e: return Qt::Key_A;
    case 0x1f: return Qt::Key_S;
    case 0x20: return Qt::Key_D;
    }
#endif
    switch (e->key()) {
    case Qt::Key_W: case Qt::Key_A: case Qt::Key_S: case Qt::Key_D:
    case Qt::Key_Space: case Qt::Key_Control: case Qt::Key_Shift: return e->key();
    case 0x426: return Qt::Key_W;
    case 0x424: return Qt::Key_A;
    case 0x42b: return Qt::Key_S;
    case 0x412: return Qt::Key_D;
    default: return 0;
    }
}
bool Window::eventFilter(QObject* obj, QEvent* event) {
    if (event->type() == QEvent::ApplicationDeactivate ||
        (event->type() == QEvent::WindowDeactivate && obj == window())) {
        keys.clear(); looking=false; unsetCursor();
    }
    if (event->type() == QEvent::KeyPress || event->type() == QEvent::KeyRelease) {
        auto* e = static_cast<QKeyEvent*>(event);
        int key = cameraKey(e);
        auto* widget = qobject_cast<QWidget*>(obj);
        if (key && widget && widget->window() == window() && !QApplication::activePopupWidget()) {
            if (event->type() == QEvent::KeyRelease) {
                if (!e->isAutoRepeat()) keys.remove(key);
                return true;
            }
            if (e->modifiers() & (Qt::AltModifier | Qt::MetaModifier)) return false;
            if (key == Qt::Key_Space && widget != this) return false;
            keys.insert(key); update(); return true;
        }
    }
    return OpenGLWidget::eventFilter(obj,event);
}
void Window::keyPressEvent(QKeyEvent* e){int k=cameraKey(e);if(k){keys.insert(k);e->accept();}else OpenGLWidget::keyPressEvent(e);}
void Window::keyReleaseEvent(QKeyEvent* e){int k=cameraKey(e);if(k){if(!e->isAutoRepeat())keys.remove(k);e->accept();}else OpenGLWidget::keyReleaseEvent(e);}
void Window::mousePressEvent(QMouseEvent* e){setFocus();if(e->button()==Qt::RightButton){looking=true;last=e->position();setCursor(Qt::ClosedHandCursor);}}void Window::mouseMoveEvent(QMouseEvent* e){if(looking){auto d=e->position()-last;last=e->position();yaw+=d.x()*.2f;pitch=std::clamp(pitch-float(d.y())*.2f,-89.f,89.f);}}void Window::mouseReleaseEvent(QMouseEvent* e){if(e->button()==Qt::RightButton){looking=false;unsetCursor();}}void Window::wheelEvent(QWheelEvent* e){fov=std::clamp(fov-e->angleDelta().y()/120.f*3,20.f,85.f);}void Window::focusOutEvent(QFocusEvent* e){keys.clear();looking=false;unsetCursor();OpenGLWidget::focusOutEvent(e);}
