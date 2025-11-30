#ifndef MYOPENGLWIDGET_H
#define MYOPENGLWIDGET_H

#include <QColor>
#include <QDebug>
#include <QFileDialog>
#include <QKeyEvent>
#include <QMatrix4x4>
#include <QMessageBox>
#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLWidget>
#include <QProgressDialog>
#include <QTimer>
#include <QVector3D>
#include <cstdint>
#include <future>

#include "../controller/controller.h"
#include "../model/model.h"
#include "../model/transformations.h"

namespace s21 {

class MyOpenGLWidget : public QOpenGLWidget, protected QOpenGLFunctions {
  Q_OBJECT

  Q_PROPERTY(float vertexSize READ vertexSize WRITE setVertexSize NOTIFY
                 vertexSizeChanged)
  Q_PROPERTY(bool vertexMode READ vertexMode WRITE setVertexMode NOTIFY
                 vertexModeChanged)
  Q_PROPERTY(QColor backgroundColor READ backgroundColor WRITE
                 setBackgroundColor NOTIFY backgroundColorChanged)
  Q_PROPERTY(QColor vertexColor READ vertexColor WRITE setVertexColor NOTIFY
                 vertexColorChanged)
  Q_PROPERTY(QColor lineColor READ lineColor WRITE setLineColor NOTIFY
                 lineColorChanged)
  Q_PROPERTY(int projectionMode READ projectionMode WRITE setProjectionMode
                 NOTIFY projectionModeChanged)
  Q_PROPERTY(unsigned verteciesCount READ verteciesCount WRITE setVerteciesCount
                 NOTIFY verteciesCountChanged)
  Q_PROPERTY(unsigned polygonsCount READ polygonsCount WRITE setPolygonsCount
                 NOTIFY polygonsCountChanged)
  Q_PROPERTY(
      QString fileName READ fileName WRITE setFileName NOTIFY fileNameChanged)

 public:
  explicit MyOpenGLWidget(QWidget *parent = nullptr);
  ~MyOpenGLWidget() override;

 public:
  MoveTransformatrions transform() const { return m_transform; }
  float vertexSize() const { return vertex_size_; }
  bool vertexMode() const { return vertex_mode_; }
  QColor backgroundColor() const { return background_color_; }
  QColor vertexColor() const { return vertex_color_; }
  QColor lineColor() const { return line_color_; }
  int projectionMode() const { return projection_mode_; }

  unsigned verteciesCount() const { return vertecies_count_; }
  unsigned polygonsCount() const { return polygons_count_; }

  QString filePath() const { return file_path_; }
  QString fileName() const { return file_name_; }

 public slots:
  void setVertexSize(float size);
  void setVertexMode(bool mode);
  void setBackgroundColor(QColor color);
  void setVertexColor(QColor color);
  void setLineColor(QColor color);
  void setProjectionMode(int option);
  Q_INVOKABLE void setTransform(int move, float value);

  void setVerteciesCount(unsigned count);
  void setPolygonsCount(unsigned count);

  void setFilePath(QString file_path);
  void setFileName(QString file_name);

  void openFileDialog();

  void saveJPEG();
  void saveBMP();
  void saveGIF();

 protected:
  void initializeGL() override;
  void resizeGL(int w, int h) override;
  void paintGL() override;

 private:
  bool initCubeGeometry(QString path);
  void captureFrames();
  void writeGIF(QString path);
  void setProjection();
  void writeSettings();
  void getSettings();

 private:
  QOpenGLShaderProgram m_program;
  QOpenGLVertexArrayObject m_vao;
  QOpenGLBuffer m_vbo;
  QOpenGLBuffer m_ebo;

  QMatrix4x4 m_projection;
  MoveTransformatrions m_transform;

  QTimer m_captureFrameTimer;
  std::vector<std::vector<uint8_t>> m_frames;

  QProgressDialog *m_progressDialog;

  unsigned vertecies_count_;
  unsigned polygons_count_;

  float vertex_size_;
  bool vertex_mode_;
  QColor background_color_;
  QColor vertex_color_;
  QColor line_color_;

  QString file_path_;
  QString file_name_;

  int projection_mode_;

 private slots:
  void captureFrame();

 signals:
  void vertexSizeChanged();
  void vertexModeChanged();
  void backgroundColorChanged();
  void vertexColorChanged();
  void lineColorChanged();
  void projectionModeChanged();

  void verteciesCountChanged();
  void polygonsCountChanged();

  void fileNameChanged();
  void filePathChanged();
};

}  // namespace s21

#endif  // MYOPENGLWIDGET_H
