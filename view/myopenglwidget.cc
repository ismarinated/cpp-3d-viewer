#include "myopenglwidget.h"

#include "../3dPartyLib/gif-h/gif.h"

namespace s21 {

MyOpenGLWidget::MyOpenGLWidget(QWidget *parent)
    : QOpenGLWidget(parent),
      m_transform(),
      m_vbo(QOpenGLBuffer::VertexBuffer),
      m_ebo(QOpenGLBuffer::IndexBuffer),
      vertex_size_(7.0f),
      vertex_mode_(true),
      vertecies_count_(0),
      polygons_count_(0),
      background_color_("#2e2e2e"),
      vertex_color_(Qt::green),
      line_color_(Qt::red),
      projection_mode_(0) {
  QSurfaceFormat format;
  format.setRenderableType(QSurfaceFormat::OpenGL);
  format.setProfile(QSurfaceFormat::CoreProfile);
  format.setVersion(3, 3);
  setFormat(format);

  try {
    getSettings();
  } catch (const std::exception &e) {
    setProjectionMode(0);
    setVertexColor(Qt::green);
    setVertexSize(7.0f);
    setVertexMode(true);
    setLineColor(Qt::red);
    setBackgroundColor("#2e2e2e");

    QMessageBox messageBox;
    messageBox.setText("Invalid settings file.");
    messageBox.exec();
  }

  connect(&m_captureFrameTimer, &QTimer::timeout, this,
          &MyOpenGLWidget::captureFrame);
}

MyOpenGLWidget::~MyOpenGLWidget() {
  makeCurrent();
  doneCurrent();

  writeSettings();
}

void MyOpenGLWidget::writeSettings() {
  std::ofstream stream("settings.txt");
  if (stream.is_open()) {
    stream << projectionMode() << '\n';
    stream << vertexColor().rgba() << '\n';
    stream << vertexSize() << '\n';
    stream << vertexMode() << '\n';
    stream << lineColor().rgba() << '\n';
    stream << backgroundColor().rgba() << '\n';

    stream.close();
  }
}

void MyOpenGLWidget::getSettings() {
  std::ifstream stream("settings.txt");
  std::string line{};
  if (stream.is_open()) {
    getline(stream, line);
    setProjectionMode(std::stoi(line));

    getline(stream, line);
    QRgb rgb_v = QString::fromStdString(line).toUInt();
    QColor color_v = QColor::fromRgba(rgb_v);
    setVertexColor(color_v);

    getline(stream, line);
    setVertexSize(std::stof(line));

    getline(stream, line);
    if (line == "1")
      setVertexMode(true);
    else if (line == "0")
      setVertexMode(false);
    else
      throw std::exception();

    getline(stream, line);
    QRgb rgb_l = QString::fromStdString(line).toUInt();
    QColor color_l = QColor::fromRgba(rgb_l);
    setLineColor(color_l);

    getline(stream, line);
    QRgb rgb_b = QString::fromStdString(line).toUInt();
    QColor color_b = QColor::fromRgba(rgb_b);
    setBackgroundColor(color_b);

    stream.close();
  }
}

void MyOpenGLWidget::setBackgroundColor(QColor color) {
  if (background_color_ != color) {
    background_color_ = color;
    emit backgroundColorChanged();
    update();
  }
}

void MyOpenGLWidget::setVertexSize(float size) {
  if (vertex_size_ != size) {
    vertex_size_ = size;
    emit vertexSizeChanged();
    update();
  }
}

void MyOpenGLWidget::setVertexMode(bool mode) {
  if (vertex_mode_ != mode) {
    vertex_mode_ = mode;
    emit vertexModeChanged();
    update();
  }
}

void MyOpenGLWidget::setVertexColor(QColor color) {
  if (vertex_color_ != color) {
    vertex_color_ = color;
    emit vertexColorChanged();
    update();
  }
}

void MyOpenGLWidget::setLineColor(QColor color) {
  if (line_color_ != color) {
    line_color_ = color;
    emit lineColorChanged();
    update();
  }
}

void MyOpenGLWidget::setProjection() {
  m_projection.setToIdentity();

  float relation = float(width()) / float(height());
  float size = 1.0f;

  if (projectionMode() == 0) {
    m_projection.perspective(45.0f, relation, 0.1f, 100.0f);
  } else {
    m_projection.ortho(-size * relation, size * relation, -size * relation,
                       size * relation, 0.1f, 100.0f);
  }
}

void MyOpenGLWidget::setProjectionMode(int option) {
  if (projection_mode_ != option) {
    projection_mode_ = option;
    emit projectionModeChanged();

    setProjection();
    update();
  }
}

void MyOpenGLWidget::setVerteciesCount(unsigned count) {
  if (vertecies_count_ != count) {
    vertecies_count_ = count;
    emit verteciesCountChanged();
    update();
  }
}

void MyOpenGLWidget::setPolygonsCount(unsigned count) {
  if (polygons_count_ != count) {
    polygons_count_ = count;
    emit polygonsCountChanged();
    update();
  }
}

void MyOpenGLWidget::setFileName(QString file_name) {
  if (file_name_ != file_name) {
    file_name_ = file_name;
    emit fileNameChanged();
    update();
  }
}

void MyOpenGLWidget::setFilePath(QString file_path) {
  if (file_path_ != file_path) {
    file_path_ = file_path;
    emit filePathChanged();
    update();
  }
}

void MyOpenGLWidget::openFileDialog() {
  QString path = QFileDialog::getOpenFileName(this, "Choose .obj file", "",
                                              "Object file (*.obj)");

  if (path != "") {
    makeCurrent();
    if (initCubeGeometry(path)) {
      setFilePath(path);
      setFileName(QString(filePath().split("/").last()));
    }
    doneCurrent();

    update();
  }
}

void MyOpenGLWidget::saveJPEG() {
  QImage image =
      this->grabFramebuffer()
          .convertToFormat(QImage::Format_RGBA8888)
          .scaled(640, 480, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

  QDateTime datetime = datetime.currentDateTime();
  QString datetime_string = datetime.toString("yyyy-MM-dd HHmmss");
  datetime_string.append(".jpeg");

  QString path = QFileDialog::getSaveFileName(
      this, "Create file", datetime_string, "Images (*.jpeg)");

  if (path != "") image.save(path, "JPEG");
}

void MyOpenGLWidget::saveBMP() {
  QImage image =
      this->grabFramebuffer()
          .convertToFormat(QImage::Format_RGBA8888)
          .scaled(640, 480, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

  QDateTime datetime = datetime.currentDateTime();
  QString datetime_string = datetime.toString("yyyy-MM-dd HHmmss");
  datetime_string.append(".bmp");

  QString path = QFileDialog::getSaveFileName(
      this, "Create file", datetime_string, "Images (*.bmp)");

  if (path != "") image.save(path, "BMP");
}

void MyOpenGLWidget::captureFrames() {
  m_frames.clear();
  m_captureFrameTimer.start(100);

  m_progressDialog =
      new QProgressDialog("Frame capturing in progress.", nullptr, 0, 100);
}

void MyOpenGLWidget::writeGIF(QString path) {
  GifWriter gw;
  GifBegin(&gw, path.toStdString().data(), 640, 480, 10);

  for (auto i : m_frames) {
    GifWriteFrame(&gw, i.data(), 640, 480, 10);
  }

  GifEnd(&gw);
}

void MyOpenGLWidget::captureFrame() {
  QImage frame =
      this->grabFramebuffer()
          .convertToFormat(QImage::Format_RGBA8888)
          .scaled(640, 480, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
  const uint8_t *ptr = frame.bits();

  (void)std::async(std::launch::async, [this, &ptr, &frame] {
    m_frames.emplace_back(ptr, ptr + frame.sizeInBytes());
  });

  m_progressDialog->setValue(m_frames.size() * 2);

  if (m_frames.size() >= 50) {
    m_captureFrameTimer.stop();

    QDateTime datetime = datetime.currentDateTime();
    QString datetime_string = datetime.toString("yyyy-MM-dd HHmmss");
    datetime_string.append(".gif");

    QString path = QFileDialog::getSaveFileName(
        this, "Create file", datetime_string, "Gifs (*.gif)");

    if (path != "")
      (void)std::async(std::launch::async, [this, path] { writeGIF(path); });
  }
}

void MyOpenGLWidget::saveGIF() {
  if (filePath() != "") captureFrames();
}

void MyOpenGLWidget::setTransform(int move, float value) {
  m_transform.changeDataField(static_cast<SceneMove>(move), value);
  update();
}

void MyOpenGLWidget::initializeGL() {
  initializeOpenGLFunctions();
  glEnable(GL_DEPTH_TEST);

  if (!m_program.addShaderFromSourceFile(QOpenGLShader::Vertex,
                                         "./view/shaders/shad.vert"))
    qDebug() << "Vertex shader error:" << m_program.log();

  if (!m_program.addShaderFromSourceFile(QOpenGLShader::Fragment,
                                         "./view/shaders/shad.frag"))
    qDebug() << "Fragment shader error:" << m_program.log();

  if (!m_program.link()) qDebug() << "Shader program error:" << m_program.log();
}

bool MyOpenGLWidget::initCubeGeometry(QString path) {
  auto future = std::async(std::launch::async, [this, path] {
    NormalizationParameters params;

    Controller ctrl;
    ctrl.InputScene(path.toStdString(), params);

    Scene scene = ctrl.GetScene();
    return scene;
  });
  Scene scene = future.get();

  if (scene.IsSuccess()) {
    setVerteciesCount(
        static_cast<unsigned>(scene.GetFigures()[0].GetVertsArr().size() / 3));
    setPolygonsCount(
        static_cast<unsigned>(scene.GetFigures()[0].GetElementsArr().size()));

    if (!m_vao.isCreated()) m_vao.create();
    m_vao.bind();

    if (!m_vbo.isCreated()) m_vbo.create();
    m_vbo.bind();
    m_vbo.allocate(&(scene.GetFigures()[0].GetVertsArr()[0]),
                   sizeof(float) * vertecies_count_ * 3);

    if (!m_ebo.isCreated()) m_ebo.create();
    m_ebo.bind();
    m_ebo.allocate(&(scene.GetFigures()[0].GetElementsArr()[0]),
                   sizeof(unsigned) * polygons_count_);

    m_program.setAttributeBuffer(0, GL_FLOAT, 0, 3, 3 * sizeof(GLfloat));
    m_program.enableAttributeArray(0);

    m_vao.release();
    m_vbo.release();
    m_ebo.release();
  } else {
    QMessageBox messageBox;
    messageBox.setText(QString::fromStdString(scene.GetErrorMessage()));
    messageBox.exec();
  }

  return scene.IsSuccess();
}

void MyOpenGLWidget::resizeGL(int w, int h) {
  glViewport(0, 0, w, h);
  setProjection();
}

void MyOpenGLWidget::paintGL() {
  glClearColor(background_color_.redF(), background_color_.greenF(),
               background_color_.blueF(), 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  QMatrix4x4 view;
  view.lookAt(QVector3D(0.0f, 0.0f, 3.0f), QVector3D(0.0f, 0.0f, 0.0f),
              QVector3D(0.0f, 1.0f, 0.0f));

  QMatrix4x4 transform_qmatrix;
  for (int i{}; i < 4; ++i) {
    for (int j{}; j < 4; ++j) {
      transform_qmatrix(i, j) =
          m_transform.getTransformMatrix().getMatrix()[i][j];
    }
  }

  m_program.bind();

  m_program.setUniformValue("projection", m_projection);
  m_program.setUniformValue("view", view);
  m_program.setUniformValue("transform", transform_qmatrix);

  m_vao.bind();

  m_program.setUniformValue("Color", line_color_);
  glDrawElements(GL_LINES, polygons_count_, GL_UNSIGNED_INT, 0);

  if (vertexMode() == true) {
    m_program.setUniformValue("Color", vertex_color_);
    glPointSize(vertex_size_);
    glDrawArrays(GL_POINTS, 0, vertecies_count_);
  }

  m_vao.release();
  m_program.release();
}

}  // namespace s21