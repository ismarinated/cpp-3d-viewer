#include <QApplication>
#include <QDebug>
#include <QHBoxLayout>
#include <QMainWindow>
#include <QQmlContext>
#include <QQuickWidget>
#include <QWidget>

#include "myopenglwidget.h"

int main(int argc, char *argv[]) {
  QApplication a{argc, argv};

  // Установка формата OpenGL
  QSurfaceFormat format;
  format.setRenderableType(QSurfaceFormat::OpenGL);
  format.setProfile(QSurfaceFormat::CoreProfile);
  format.setVersion(3, 3);
  QSurfaceFormat::setDefaultFormat(format);

  // Создаем главное окно
  QMainWindow mainWindow;
  mainWindow.setWindowTitle(QStringLiteral("3DViewer"));
  mainWindow.resize(1200, 900);

  // Создаем виджет-контейнер для компоновки
  QWidget *centralWidget = new QWidget(&mainWindow);
  QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
  centralWidget->setLayout(mainLayout);
  mainWindow.setCentralWidget(centralWidget);
  centralWidget->setMinimumSize({700, 750});
  mainLayout->setContentsMargins(0, 0, 0, 0);
  mainLayout->setSpacing(0);

  // 1. Создаем виджет с 3D-сценой (OpenGL)
  s21::MyOpenGLWidget *openGLView = new s21::MyOpenGLWidget(centralWidget);
  openGLView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  mainLayout->addWidget(openGLView, 2);  // Занимает 2/3 ширины

  // 2. Создаем виджет для QML-интерфейса
  QQuickWidget *qmlSettingsView = new QQuickWidget(centralWidget);
  qmlSettingsView->rootContext()->setContextProperty(
      "openGLView",
      openGLView);  // Делаем экземпляр MyOpenGLWidget доступным для QML
  qmlSettingsView->setSource(QUrl("qrc:/settings/qml/settings.qml"));
  qmlSettingsView->setResizeMode(QQuickWidget::SizeRootObjectToView);
  qmlSettingsView->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
  mainLayout->addWidget(qmlSettingsView, 1);  // Занимает 1/3 ширины

  mainWindow.show();

  return a.exec();
}