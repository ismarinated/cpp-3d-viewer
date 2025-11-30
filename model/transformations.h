#ifndef TRANSFORMATIONS_H
#define TRANSFORMATIONS_H

#include "model.h"

namespace s21 {

enum class SceneMove {
  XMove,
  YMove,
  ZMove,
  XRotation,
  YRotation,
  ZRotation,
  Scale
};

class MoveTransformatrions {
 private:
  float x_move{};
  float y_move{};
  float z_move{};

  float x_rotation{};
  float y_rotation{};
  float z_rotation{};

  float scale{1};

  TransformMatrix matrix{};

 public:
  TransformMatrix getTransformMatrix() { return matrix; }

  void changeDataField(SceneMove move, float value) {
    switch (move) {
      case SceneMove::XMove:
        x_move = value / 10.0f;
        break;
      case SceneMove::YMove:
        y_move = value / 10.0f;
        break;
      case SceneMove::ZMove:
        z_move = value / 10.0f;
        break;
      case SceneMove::XRotation:
        x_rotation = value;
        break;
      case SceneMove::YRotation:
        y_rotation = value;
        break;
      case SceneMove::ZRotation:
        z_rotation = value;
        break;
      case SceneMove::Scale:
        scale = value;
        break;
      default:
        break;
    }
    changeTransformMatrix();
  }

  void changeTransformMatrix() {
    TransformMatrixBuilder bd;
    matrix = bd.CreateMoveMatrix(x_move, y_move, z_move) *
             bd.CreateRotationMatrix(x_rotation, y_rotation, z_rotation) *
             bd.CreateScaleMatrix(scale, scale, scale);
  }
};

}  // namespace s21

#endif  // TRANSFORMATIONS_H
