/*!
 * \file model.h
 * \brief Содержит бизнес-логику работы с 3D-объектами, фигурами и
 * преобразованиями.
 *
 * Файл реализует:
 * - классы для хранения 3D-вершин, полигонов и фигур;
 * - класс Scene для управления коллекцией фигур;
 * - механизмы трансформации через матрицы преобразований;
 * - чтение и нормализацию 3D-объектов из OBJ-файлов.
 */

#ifndef MODEL_H
#define MODEL_H

#include <algorithm>
#include <cmath>
#include <fstream>
#include <string>
#include <vector>

namespace s21 {

/*!
 * \brief Класс 3D-точки, характеризующей вершину.
 */
class Point3D {
 public:
  float X;
  float Y;
  float Z;

  ~Point3D() = default;
};

class TransformMatrixBuilder;

/*!
 * \brief Класс матрицы преобразования.
 *
 * Используется при перемещении, масштабировании и вращении фигуры.
 */
class TransformMatrix {
  friend class TransformMatrixBuilder;

 private:
  std::vector<std::vector<float>> _matr{4, std::vector<float>(4, 0.0f)};

 public:
  TransformMatrix() {
    for (int i{0}; i < 4; ++i) _matr[i][i] = 1.0f;
  }
  TransformMatrix(std::vector<std::vector<float>> values) {
    for (int i{0}; i < 4; ++i) {
      for (int j{0}; j < 4; ++j) {
        _matr[i][j] = values[i][j];
      }
    }
  }

  std::vector<std::vector<float>> getMatrix() { return _matr; }

  TransformMatrix operator*(const TransformMatrix &other) {
    TransformMatrix result;

    for (int i = 0; i < 4; i++)
      for (int j = 0; j < 4; j++) result._matr[i][j] = 0.0f;

    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        for (int k = 0; k < 4; k++) {
          result._matr[i][j] += _matr[i][k] * other._matr[k][j];
        }
      }
    }
    return result;
  }

  Point3D TransformPoint(const Point3D &point) {
    Point3D resultPoint{};

    float *ptr_res{&(resultPoint.X)};
    for (int i = 0; i < 3; ++i, ++ptr_res) {
      *ptr_res = _matr[i][0] * point.X + _matr[i][1] * point.Y +
                 _matr[i][2] * point.Z + _matr[i][3];
    }

    return resultPoint;
  }
};

/*!
 * \brief Класс строителя матриц преобразования.
 *
 * Реализует паттерн проектирования строитель.
 */
class TransformMatrixBuilder {
 public:
  TransformMatrix CreateMoveMatrix(float x, float y, float z) {
    TransformMatrix matrix{};

    matrix._matr[0][3] = x;
    matrix._matr[1][3] = y;
    matrix._matr[2][3] = z;

    return matrix;
  }
  TransformMatrix CreateRotationMatrix(float x, float y, float z) {
    const double rodian{3.14159265359 / 180.0f};
    TransformMatrix matrix_x{{{1, 0, 0, 0},
                              {0, cosf(x * rodian), -sinf(x * rodian), 0},
                              {0, sinf(x * rodian), cosf(x * rodian), 0},
                              {0, 0, 0, 1}}};

    TransformMatrix matrix_y{{{cosf(y * rodian), 0, sinf(y * rodian), 0},
                              {0, 1, 0, 0},
                              {-sinf(y * rodian), 0, cosf(y * rodian), 0},
                              {0, 0, 0, 1}}};

    TransformMatrix matrix_z{{{cosf(z * rodian), -sinf(z * rodian), 0, 0},
                              {sinf(z * rodian), cosf(z * rodian), 0, 0},
                              {0, 0, 1, 0},
                              {0, 0, 0, 1}}};

    TransformMatrix matrix = matrix_x * matrix_y * matrix_z;

    return matrix;
  }
  TransformMatrix CreateScaleMatrix(float x, float y, float z) {
    TransformMatrix matrix{};

    matrix._matr[0][0] = x;
    matrix._matr[1][1] = y;
    matrix._matr[2][2] = z;

    return matrix;
  }
};

/*!
 * \brief Интерфейс объекта сцены.
 *
 * Компонент реализации паттерна фабричный метод.
 */
class SceneObject {
 public:
  virtual ~SceneObject() {}
  virtual void Transform(TransformMatrix &matrix) = 0;
};

/*!
 * \brief Класс вершины фигуры.
 *
 * Реализует интерфейс SceneObject, является компонентом реализации паттерна
 * фабричный метод.
 */
class Vertex : public SceneObject {
 private:
  Point3D _position;

 public:
  Vertex(float x, float y, float z) : _position{x, y, z} {}

  Vertex(const Vertex &) = default;
  Vertex(Vertex &&) = default;
  Vertex &operator=(const Vertex &) = default;
  Vertex &operator=(Vertex &&) = default;

  Point3D &GetPosition() { return _position; }
  const Point3D &GetPosition() const { return _position; }

  void Transform(TransformMatrix &matrix) override {
    _position = matrix.TransformPoint(_position);
  }

  ~Vertex() = default;
};

/*!
 * \brief Класс полигона - грани фигуры.
 */
class Polygon {
 private:
  std::vector<int> _indices;

 public:
  std::vector<int> &GetIndices() { return _indices; }

  ~Polygon() = default;
};

/*!
 * \brief Класс фигуры, содержащей вершины и полигоны.
 *
 * Реализует интерфейс SceneObject, является компонентом реализации паттерна
 * фабричный метод.
 */
class Figure : public SceneObject {
 private:
  std::vector<Vertex> _vertices;
  std::vector<Polygon> _polygons;

 public:
  std::vector<Vertex> &GetVertices() { return _vertices; }

  std::vector<Polygon> &GetPolygons() { return _polygons; }

  const std::vector<float> GetVertsArr() {
    std::vector<float> vertsArr;
    for (auto i : _vertices) {
      vertsArr.push_back(i.GetPosition().X);
      vertsArr.push_back(i.GetPosition().Y);
      vertsArr.push_back(i.GetPosition().Z);
    }

    return vertsArr;
  }

  const std::vector<unsigned int> GetElementsArr() {
    std::vector<unsigned int> elemetsArr;
    for (auto i : _polygons)
      for (auto j : i.GetIndices()) elemetsArr.push_back((unsigned int)j);

    return elemetsArr;
  }

  void Transform(TransformMatrix &matrix) override {
    for (auto &i : _vertices) i.Transform(matrix);
  }

  ~Figure() = default;
};

class FileReader;

/*!
 * \brief Класс сцены, содержащей несколько фигур, статус ошибки, сообщение
 * ошибки.
 */
class Scene {
  friend class FileReader;

 private:
  std::vector<Figure> _figures;
  bool _isSuccess;
  std::string _errorMessage;

  void SetStatus(bool status) { _isSuccess = status; }

  void SetErrorMessage(const std::string &message) { _errorMessage = message; }

  void ClearFigures() {
    while (!_figures.empty()) _figures.pop_back();
  }

 public:
  Scene() : _isSuccess(true), _errorMessage("") {}

  bool IsSuccess() { return _isSuccess; }

  std::string GetErrorMessage() { return _errorMessage; }

  std::vector<Figure> &GetFigures() { return _figures; }

  void TransformFigures(TransformMatrix &matrix) {
    if (_isSuccess)
      for (auto &i : _figures) i.Transform(matrix);
  }

  ~Scene() = default;
};

/*!
 * \brief Параметры нормализации фигуры, используемых при чтении файла.
 */
class NormalizationParameters {
 public:
  float DxStep;
  float DyStep;
  float DzStep;

  NormalizationParameters() : DxStep(1.0f), DyStep(1.0f), DzStep(1.0f) {}

  ~NormalizationParameters() = default;
};

/*!
 * \brief Интерфейс для чтения OBJ-файла.
 *
 * Компонент реализации паттерна стратегия.
 */
class BaseFileReader {
 public:
  virtual ~BaseFileReader() {}
  virtual Scene ReadScene(std::string path,
                          NormalizationParameters &params) = 0;
};

/*!
 * \brief Класс парсера OBJ-файла.
 *
 * Реализует интерфейс BaseFileReader, является компонентом реализации паттерна
 * стратегия.
 */
class FileReader : public BaseFileReader {
 public:
  Scene ReadScene(std::string path, NormalizationParameters &params) override {
    std::ifstream file(path);
    std::string line;

    Scene scene;

    if (file.is_open()) {
      char *ptr = nullptr;
      Figure fig;

      while (scene.IsSuccess() && std::getline(file, line)) {
        ptr = line.data();

        char arr[3];
        arr[0] = *ptr;
        ptr++;
        arr[1] = *ptr;
        arr[2] = '\0';

        if (std::string(arr) == "v ") {
          try {
            parseVertex(ptr, fig);
          } catch (const std::exception &e) {
            scene.SetStatus(false);
            scene.SetErrorMessage("Invalid vertex.");
          }
        } else if (std::string(arr) == "f ") {
          if ((int)fig.GetVertices().size() > 0) {
            try {
              parsePolygon(ptr, fig);
            } catch (const std::exception &e) {
              scene.SetStatus(false);
              scene.SetErrorMessage("Invalid vertex index.");
            }

          } else {
            scene.SetStatus(false);
            scene.SetErrorMessage("Invalid figure.");
          }
        }
      }
      file.close();

      if (scene.IsSuccess() && ((int)fig.GetVertices().size() == 0 ||
                                (int)fig.GetPolygons().size() == 0)) {
        scene.SetStatus(false);
        scene.SetErrorMessage("Invalid file content.");
      }

      if (scene.IsSuccess()) {
        normalizeVertices(fig, params);
        scene.GetFigures().push_back(std::move(fig));
      }
    } else {
      scene.SetStatus(false);
      scene.SetErrorMessage("Invalid file.");
    }

    if (!scene.IsSuccess()) scene.ClearFigures();

    return scene;
  }

 private:
  void normalizeVertices(Figure &fig, NormalizationParameters &params) {
    float minX{}, minY{}, minZ{};
    float maxX{}, maxY{}, maxZ{};

    for (int i = 0; i < (int)fig.GetVertices().size(); i++) {
      auto v = fig.GetVertices().at(i);

      if (i == 0) {
        minX = v.GetPosition().X;
        maxX = v.GetPosition().X;
        minY = v.GetPosition().Y;
        maxY = v.GetPosition().Y;
        minZ = v.GetPosition().Z;
        maxZ = v.GetPosition().Z;
      }

      if (v.GetPosition().X < minX) minX = v.GetPosition().X;
      if (v.GetPosition().X > maxX) maxX = v.GetPosition().X;
      if (v.GetPosition().Y < minY) minY = v.GetPosition().Y;
      if (v.GetPosition().Y > maxY) maxY = v.GetPosition().Y;
      if (v.GetPosition().Z < minZ) minZ = v.GetPosition().Z;
      if (v.GetPosition().Z > maxZ) maxZ = v.GetPosition().Z;
    }

    float dx = maxX - minX;
    float dy = maxY - minY;
    float dz = maxZ - minZ;

    float scaleX = params.DxStep / dx;
    float scaleY = params.DyStep / dy;
    float scaleZ = params.DzStep / dz;

    float scale = std::min({scaleX, scaleY, scaleZ});

    float cx = (minX + maxX) / 2.0f;
    float cy = (minY + maxY) / 2.0f;
    float cz = (minZ + maxZ) / 2.0f;

    for (auto &v : fig.GetVertices()) {
      v.GetPosition().X = (v.GetPosition().X - cx) * scale;
      v.GetPosition().Y = (v.GetPosition().Y - cy) * scale;
      v.GetPosition().Z = (v.GetPosition().Z - cz) * scale;
    }
  }

  void parseVertex(char *ptr, Figure &fig) {
    std::vector<float> verts;

    std::string str;
    while (*ptr != '\0') {
      if (isdigit(*ptr) || *ptr == '-') {
        str = "";
        while (*ptr != '\0' && *ptr != ' ' &&
               (isdigit(*ptr) || *ptr == '.' || *ptr == '-' || *ptr == 'E' ||
                *ptr == 'e')) {
          str += *ptr;
          ptr++;
        }
        verts.push_back(std::stof(str));
      } else
        ptr++;
    }

    if (verts.size() == 3) {
      Vertex v(verts[0], verts[1], verts[2]);
      fig.GetVertices().push_back(v);
    } else
      throw std::exception();
  }

  void parsePolygon(char *ptr, Figure &fig) {
    std::vector<int> indices;

    std::string str;
    while (*ptr != '\0') {
      if (isdigit(*ptr) || *ptr == '-') {
        str = "";

        while ((*ptr != ' ') && (isdigit(*ptr) || *ptr == '-')) {
          str += *ptr;
          ptr++;
        }

        int num = std::stoi(str);
        int index = num < 0 ? (int)fig.GetVertices().size() + num : num - 1;

        if (index < 0 || index >= (int)fig.GetVertices().size())
          throw std::exception();
        else
          indices.push_back(index);

        while (*ptr != '\0' && *ptr != ' ') ptr++;

      } else
        ptr++;
    }

    Polygon p;
    for (int j = 0; j < (int)indices.size(); j++) {
      p.GetIndices().push_back(indices[j]);

      if (j == (int)indices.size() - 1) {
        p.GetIndices().push_back(indices[j]);
        p.GetIndices().push_back(indices[0]);
      } else if (j > 0)
        p.GetIndices().push_back(indices[j]);
    }
    fig.GetPolygons().push_back(p);
  }
};

}  // namespace s21

#endif  // MODEL_H
