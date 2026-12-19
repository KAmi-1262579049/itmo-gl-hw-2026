#include "window.h"
#include <QApplication>
#include <QSurfaceFormat>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QCheckBox>
#include <QComboBox>
#include <QPushButton>
#include <QScrollArea>
#include <QGroupBox>
#include <functional>
int main(int argc,char** argv){
 QSurfaceFormat format; format.setVersion(3,3); format.setProfile(QSurfaceFormat::CoreProfile); format.setDepthBufferSize(24); QSurfaceFormat::setDefaultFormat(format);
 QApplication app(argc,argv);
 app.setStyle("Fusion");
 app.setStyleSheet(R"(
 QWidget { background:#141a24; color:#e4eaf3; font-family:'Segoe UI'; font-size:13px; }
 QLabel#title { font-size:25px; font-weight:700; color:#f5e6ca; }
 QLabel#muted { color:#9baac0; }
 QGroupBox { background:#1b2432; border:1px solid #344256; border-radius:9px; margin-top:17px; padding:14px 10px 8px; font-weight:600; }
 QGroupBox::title { subcontrol-origin:margin; left:12px; padding:0 5px; color:#e8bc78; }
 QGroupBox QLabel { background:transparent; font-weight:400; }
 QSlider::groove:horizontal { height:5px; background:#39475a; border-radius:2px; }
 QSlider::sub-page:horizontal { background:#c99b59; border-radius:2px; }
 QSlider::handle:horizontal { background:#f4d5a0; width:15px; margin:-5px 0; border-radius:7px; }
 QPushButton,QComboBox { background:#28374a; border:1px solid #43546b; border-radius:6px; padding:8px; }
 QPushButton:hover,QComboBox:hover { background:#394d65; }
 QScrollArea { border:0; } QScrollBar:vertical { background:#141a24; width:8px; } QScrollBar::handle:vertical { background:#43546b; border-radius:4px; min-height:24px; }
 )");
 QWidget root; root.setWindowTitle("Morph Lab | HW2 - OpenGL"); auto outer=new QVBoxLayout(&root); outer->setContentsMargins(14,12,14,12);
 auto header=new QHBoxLayout; auto title=new QLabel("MORPH LAB"); title->setObjectName("title"); header->addWidget(title); auto subtitle=new QLabel("  /  Geometry & ambient occlusion"); subtitle->setObjectName("muted"); header->addWidget(subtitle); header->addStretch(); auto fps=new QLabel("FPS: --"); header->addWidget(fps); outer->addLayout(header);
 auto layout=new QHBoxLayout; outer->addLayout(layout,1); auto scene=new Window; layout->addWidget(scene,1);
 auto scroll=new QScrollArea; scroll->setWidgetResizable(true); scroll->setFixedWidth(330); auto panel=new QWidget; auto controls=new QVBoxLayout(panel); controls->setContentsMargins(4,0,8,0); scroll->setWidget(panel); layout->addWidget(scroll);
 QVBoxLayout* section=nullptr; auto group=[&](QString name){auto box=new QGroupBox(name); section=new QVBoxLayout(box); controls->addWidget(box);};
 auto slider=[&](QString name,int min,int max,int value,float factor,std::function<void(float)> setter){auto label=new QLabel;auto s=new QSlider(Qt::Horizontal);s->setRange(min,max);s->setValue(value);auto change=[=](int v){label->setText(name+"   "+QString::number(v*factor,'f',factor<1? (factor<.01f?3:2):0));setter(v*factor);};QObject::connect(s,&QSlider::valueChanged,change);section->addWidget(label);section->addWidget(s);change(value);};
 group("01 / Geometry"); slider("Cube to sphere",0,100,35,.01f,[=](float v){scene->morph=v;});
 group("02 / Studio lighting"); slider("Directional",0,200,80,.01f,[=](float v){scene->directional=v;});slider("Spot",0,300,150,.01f,[=](float v){scene->spot=v;});slider("Spot cone",10,70,35,1,[=](float v){scene->cone=v;});slider("Shininess",4,128,48,1,[=](float v){scene->shininess=v;});
 group("03 / Ambient occlusion");auto check=new QCheckBox("Enable SSAO");check->setChecked(true);section->addWidget(check);QObject::connect(check,&QCheckBox::toggled,[=](bool v){scene->enabled=v;});slider("Samples",4,64,32,1,[=](float v){scene->samples=int(v);});slider("Radius",5,200,80,.01f,[=](float v){scene->radius=v;});slider("Bias",1,100,25,.001f,[=](float v){scene->bias=v;});slider("Strength",1,50,20,.1f,[=](float v){scene->strength=v;});slider("Blur radius",0,8,3,1,[=](float v){scene->blurRadius=int(v);});slider("Depth sigma",1,100,15,.01f,[=](float v){scene->depthSigma=v;});
 group("04 / View");auto mode=new QComboBox;mode->addItems({"Final scene","SSAO buffer","Depth buffer","Normal buffer"});section->addWidget(mode);QObject::connect(mode,&QComboBox::currentIndexChanged,[=](int v){scene->mode=v;});auto reset=new QPushButton("Reset camera");section->addWidget(reset);QObject::connect(reset,&QPushButton::clicked,[=]{scene->resetCamera();scene->setFocus();});controls->addStretch();
 QObject::connect(scene,&Window::fpsUpdated,[=](double v){fps->setText(QString("FPS: %1").arg(v,0,'f',0));});auto help=new QLabel("WASD  Move     |     Right mouse  Look     |     Space / Ctrl  Elevation     |     Shift  Boost     |     Wheel  FOV");help->setObjectName("muted");outer->addWidget(help);root.resize(1320,850);root.show();scene->setFocus();return app.exec();
}
