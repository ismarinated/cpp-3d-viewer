#include "tests.h"

#define INP 0.2, 0.3, 0.5

TEST(CubeTest, Normal) {
  s21::Controller ctrl;

  s21::NormalizationParameters params;

  ctrl.InputScene("./object_files/cube.obj", params);

  auto scene = ctrl.GetScene();

  EXPECT_EQ((int)scene.GetFigures().size(), 1);
  EXPECT_EQ((int)scene.GetFigures()[0].GetVertices().size(), 8);
  EXPECT_EQ((int)scene.GetFigures()[0].GetVertsArr().size(), 24);
  EXPECT_EQ((int)scene.GetFigures()[0].GetPolygons().size(), 10);
  EXPECT_EQ((int)scene.GetFigures()[0].GetElementsArr().size(), 60);
  EXPECT_TRUE(scene.IsSuccess());
  EXPECT_EQ(scene.GetErrorMessage(), "");

  int size = (int)scene.GetFigures()[0].GetPolygons()[0].GetIndices().size();
  for (auto i : scene.GetFigures()[0].GetPolygons())
    EXPECT_EQ((int)i.GetIndices().size(), size);

  for (auto i : scene.GetFigures()[0].GetVertices()) {
    bool check = (abs(i.GetPosition().X) <= params.DxStep &&
                  abs(i.GetPosition().Y) < params.DyStep &&
                  abs(i.GetPosition().Z) < params.DzStep);
    EXPECT_TRUE(check);
  }
}

TEST(CubeTest, NoFile) {
  s21::Controller ctrl;

  s21::NormalizationParameters params;

  ctrl.InputScene("./object_files/cube_bad_10.obj", params);

  auto scene = ctrl.GetScene();

  EXPECT_EQ((int)scene.GetFigures().size(), 0);
  EXPECT_FALSE(scene.IsSuccess());
  EXPECT_EQ(scene.GetErrorMessage(), "Invalid file.");
}

TEST(CubeTest, NoPolygons) {
  s21::Controller ctrl;

  s21::NormalizationParameters params;

  ctrl.InputScene("./object_files/cube_bad_1.obj", params);

  auto scene = ctrl.GetScene();

  EXPECT_EQ((int)scene.GetFigures().size(), 0);
  EXPECT_FALSE(scene.IsSuccess());
  EXPECT_EQ(scene.GetErrorMessage(), "Invalid file content.");
}

TEST(CubeTest, NoVertices) {
  s21::Controller ctrl;

  s21::NormalizationParameters params;

  ctrl.InputScene("./object_files/cube_bad_2.obj", params);

  auto scene = ctrl.GetScene();

  EXPECT_EQ((int)scene.GetFigures().size(), 0);
  EXPECT_FALSE(scene.IsSuccess());
  EXPECT_EQ(scene.GetErrorMessage(), "Invalid figure.");
}

TEST(CubeTest, NoVerticesAndPolygons) {
  s21::Controller ctrl;

  s21::NormalizationParameters params;

  ctrl.InputScene("./object_files/cube_bad_3.obj", params);

  auto scene = ctrl.GetScene();

  EXPECT_EQ((int)scene.GetFigures().size(), 0);
  EXPECT_FALSE(scene.IsSuccess());
  EXPECT_EQ(scene.GetErrorMessage(), "Invalid file content.");
}

TEST(CubeTest, InvalidVertexIndex) {
  s21::Controller ctrl;

  s21::NormalizationParameters params;

  ctrl.InputScene("./object_files/cube_bad_4.obj", params);

  auto scene = ctrl.GetScene();

  EXPECT_EQ((int)scene.GetFigures().size(), 0);
  EXPECT_FALSE(scene.IsSuccess());
  EXPECT_EQ(scene.GetErrorMessage(), "Invalid vertex index.");
}

TEST(CubeTest, InvalidVertexLess) {
  s21::Controller ctrl;

  s21::NormalizationParameters params;

  ctrl.InputScene("./object_files/cube_bad_5.obj", params);

  auto scene = ctrl.GetScene();

  EXPECT_EQ((int)scene.GetFigures().size(), 0);
  EXPECT_FALSE(scene.IsSuccess());
  EXPECT_EQ(scene.GetErrorMessage(), "Invalid vertex.");
}

TEST(CubeTest, InvalidVertexMore) {
  s21::Controller ctrl;

  s21::NormalizationParameters params;

  ctrl.InputScene("./object_files/cube_bad_6.obj", params);

  auto scene = ctrl.GetScene();

  EXPECT_EQ((int)scene.GetFigures().size(), 0);
  EXPECT_FALSE(scene.IsSuccess());
  EXPECT_EQ(scene.GetErrorMessage(), "Invalid vertex.");
}

TEST(TetraHedronTest, Normal) {
  s21::Controller ctrl;

  s21::NormalizationParameters params;

  ctrl.InputScene("./object_files/tetrahedron.obj", params);

  auto scene = ctrl.GetScene();

  EXPECT_EQ((int)scene.GetFigures().size(), 1);
  EXPECT_EQ((int)scene.GetFigures()[0].GetVertices().size(), 38);
  EXPECT_EQ((int)scene.GetFigures()[0].GetVertsArr().size(), 114);
  EXPECT_EQ((int)scene.GetFigures()[0].GetPolygons().size(), 84);
  EXPECT_EQ((int)scene.GetFigures()[0].GetElementsArr().size(), 504);
  EXPECT_TRUE(scene.IsSuccess());
  EXPECT_EQ(scene.GetErrorMessage(), "");

  int size = (int)scene.GetFigures()[0].GetPolygons()[0].GetIndices().size();
  for (auto i : scene.GetFigures()[0].GetPolygons())
    EXPECT_EQ((int)i.GetIndices().size(), size);

  for (auto i : scene.GetFigures()[0].GetVertices()) {
    bool check = (abs(i.GetPosition().X) <= params.DxStep &&
                  abs(i.GetPosition().Y) < params.DyStep &&
                  abs(i.GetPosition().Z) < params.DzStep);
    EXPECT_TRUE(check);
  }
}

TEST(SkullTest, Normal) {
  s21::Controller ctrl;

  s21::NormalizationParameters params;

  ctrl.InputScene("./object_files/skull.obj", params);

  auto scene = ctrl.GetScene();

  EXPECT_EQ((int)scene.GetFigures().size(), 1);
  EXPECT_EQ((int)scene.GetFigures()[0].GetVertices().size(), 6122);
  EXPECT_EQ((int)scene.GetFigures()[0].GetVertsArr().size(), 18366);
  EXPECT_EQ((int)scene.GetFigures()[0].GetPolygons().size(), 9537);
  EXPECT_EQ((int)scene.GetFigures()[0].GetElementsArr().size(), 57222);
  EXPECT_TRUE(scene.IsSuccess());
  EXPECT_EQ(scene.GetErrorMessage(), "");

  int size = (int)scene.GetFigures()[0].GetPolygons()[0].GetIndices().size();
  for (auto i : scene.GetFigures()[0].GetPolygons())
    EXPECT_EQ((int)i.GetIndices().size(), size);

  for (auto i : scene.GetFigures()[0].GetVertices()) {
    bool check = (abs(i.GetPosition().X) <= params.DxStep &&
                  abs(i.GetPosition().Y) < params.DyStep &&
                  abs(i.GetPosition().Z) < params.DzStep);
    EXPECT_TRUE(check);
  }
}

TEST(AmongUsTest, Normal) {
  s21::Controller ctrl;

  s21::NormalizationParameters params;

  ctrl.InputScene("./object_files/among_us.obj", params);

  auto scene = ctrl.GetScene();

  EXPECT_EQ((int)scene.GetFigures().size(), 1);
  EXPECT_EQ((int)scene.GetFigures()[0].GetVertices().size(), 6401);
  EXPECT_EQ((int)scene.GetFigures()[0].GetVertsArr().size(), 19203);
  EXPECT_EQ((int)scene.GetFigures()[0].GetPolygons().size(), 6368);
  EXPECT_EQ((int)scene.GetFigures()[0].GetElementsArr().size(), 50944);
  EXPECT_TRUE(scene.IsSuccess());
  EXPECT_EQ(scene.GetErrorMessage(), "");

  int size = (int)scene.GetFigures()[0].GetPolygons()[0].GetIndices().size();
  for (auto i : scene.GetFigures()[0].GetPolygons())
    EXPECT_EQ((int)i.GetIndices().size(), size);

  for (auto i : scene.GetFigures()[0].GetVertices()) {
    bool check = (abs(i.GetPosition().X) <= params.DxStep &&
                  abs(i.GetPosition().Y) < params.DyStep &&
                  abs(i.GetPosition().Z) < params.DzStep);
    EXPECT_TRUE(check);
  }
}

TEST(Transformations, Start) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};

  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X, res.X);
  EXPECT_EQ(point.Y, res.Y);
  EXPECT_EQ(point.Z, res.Z);
}

TEST(Transformations, XMove) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{2.0f};

  transform.changeDataField(s21::SceneMove::XMove, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X + change / 10, res.X);
  EXPECT_EQ(point.Y, res.Y);
  EXPECT_EQ(point.Z, res.Z);
}

TEST(Transformations, XMoveMinus) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{-2.0f};

  transform.changeDataField(s21::SceneMove::XMove, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X + change / 10, res.X);
  EXPECT_EQ(point.Y, res.Y);
  EXPECT_EQ(point.Z, res.Z);
}

TEST(Transformations, YMove) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{2.0f};

  transform.changeDataField(s21::SceneMove::YMove, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X, res.X);
  EXPECT_EQ(point.Y + change / 10, res.Y);
  EXPECT_EQ(point.Z, res.Z);
}

TEST(Transformations, YMoveMinus) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{-2.0f};

  transform.changeDataField(s21::SceneMove::YMove, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X, res.X);
  EXPECT_EQ(point.Y + change / 10, res.Y);
  EXPECT_EQ(point.Z, res.Z);
}

TEST(Transformations, ZMove) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{2.0f};

  transform.changeDataField(s21::SceneMove::ZMove, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X, res.X);
  EXPECT_EQ(point.Y, res.Y);
  EXPECT_EQ(point.Z + change / 10, res.Z);
}

TEST(Transformations, ZMoveMinus) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{-2.0f};

  transform.changeDataField(s21::SceneMove::ZMove, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X, res.X);
  EXPECT_EQ(point.Y, res.Y);
  EXPECT_EQ(point.Z + change / 10, res.Z);
}

TEST(Transformations, Scale2) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{2.0f};

  transform.changeDataField(s21::SceneMove::Scale, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X * change, res.X);
  EXPECT_EQ(point.Y * change, res.Y);
  EXPECT_EQ(point.Z * change, res.Z);
}

TEST(Transformations, Scale05) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{0.5f};

  transform.changeDataField(s21::SceneMove::Scale, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X * change, res.X);
  EXPECT_EQ(point.Y * change, res.Y);
  EXPECT_EQ(point.Z * change, res.Z);
}

TEST(Transformations, RotateX0) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{0.0f};

  transform.changeDataField(s21::SceneMove::XRotation, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};

  EXPECT_FLOAT_EQ(0.2f, res.X);
  EXPECT_FLOAT_EQ(0.3f, res.Y);
  EXPECT_FLOAT_EQ(0.5f, res.Z);
}

TEST(Transformations, RotateY0) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{0.0f};

  transform.changeDataField(s21::SceneMove::YRotation, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};

  EXPECT_FLOAT_EQ(0.2f, res.X);
  EXPECT_FLOAT_EQ(0.3f, res.Y);
  EXPECT_FLOAT_EQ(0.5f, res.Z);
}

TEST(Transformations, RotateZ0) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{0.0f};

  transform.changeDataField(s21::SceneMove::ZRotation, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};

  EXPECT_FLOAT_EQ(0.2f, res.X);
  EXPECT_FLOAT_EQ(0.3f, res.Y);
  EXPECT_FLOAT_EQ(0.5f, res.Z);
}

TEST(Transformations, RotateX90) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{90.0f};

  transform.changeDataField(s21::SceneMove::XRotation, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};

  EXPECT_FLOAT_EQ(0.2f, res.X);
  EXPECT_FLOAT_EQ(-0.5f, res.Y);
  EXPECT_FLOAT_EQ(0.3f, res.Z);
}

TEST(Transformations, RotateY90) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{90.0f};

  transform.changeDataField(s21::SceneMove::YRotation, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};

  EXPECT_FLOAT_EQ(0.5f, res.X);
  EXPECT_FLOAT_EQ(0.3f, res.Y);
  EXPECT_FLOAT_EQ(-0.2f, res.Z);
}

TEST(Transformations, RotateZ90) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{90.0f};

  transform.changeDataField(s21::SceneMove::ZRotation, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};

  EXPECT_FLOAT_EQ(-0.3f, res.X);
  EXPECT_FLOAT_EQ(0.2f, res.Y);
  EXPECT_FLOAT_EQ(0.5f, res.Z);
}

TEST(Transformations, RotateX180) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{180.0f};

  transform.changeDataField(s21::SceneMove::XRotation, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};

  EXPECT_FLOAT_EQ(0.2f, res.X);
  EXPECT_FLOAT_EQ(-0.3f, res.Y);
  EXPECT_FLOAT_EQ(-0.5f, res.Z);
}

TEST(Transformations, RotateY180) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{180.0f};

  transform.changeDataField(s21::SceneMove::YRotation, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};

  EXPECT_FLOAT_EQ(-0.2f, res.X);
  EXPECT_FLOAT_EQ(0.3f, res.Y);
  EXPECT_FLOAT_EQ(-0.5f, res.Z);
}

TEST(Transformations, RotateZ180) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{180.0f};

  transform.changeDataField(s21::SceneMove::ZRotation, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};

  EXPECT_FLOAT_EQ(-0.2f, res.X);
  EXPECT_FLOAT_EQ(-0.3f, res.Y);
  EXPECT_FLOAT_EQ(0.5f, res.Z);
}

TEST(Transformations, RotateX360) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{0.0f};

  transform.changeDataField(s21::SceneMove::XRotation, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};

  EXPECT_FLOAT_EQ(0.2f, res.X);
  EXPECT_FLOAT_EQ(0.3f, res.Y);
  EXPECT_FLOAT_EQ(0.5f, res.Z);
}

TEST(Transformations, RotateY360) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{0.0f};

  transform.changeDataField(s21::SceneMove::YRotation, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};

  EXPECT_FLOAT_EQ(0.2f, res.X);
  EXPECT_FLOAT_EQ(0.3f, res.Y);
  EXPECT_FLOAT_EQ(0.5f, res.Z);
}

TEST(Transformations, RotateZ360) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{0.0f};

  transform.changeDataField(s21::SceneMove::ZRotation, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};

  EXPECT_FLOAT_EQ(0.2f, res.X);
  EXPECT_FLOAT_EQ(0.3f, res.Y);
  EXPECT_FLOAT_EQ(0.5f, res.Z);
}

TEST(TransformationsMulti, XMoveAndYMove) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{2.0f};

  transform.changeDataField(s21::SceneMove::XMove, change);
  transform.changeDataField(s21::SceneMove::YMove, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X + change / 10, res.X);
  EXPECT_EQ(point.Y + change / 10, res.Y);
  EXPECT_EQ(point.Z, res.Z);
}

TEST(TransformationsMulti, XMoveAndZMove) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{2.0f};

  transform.changeDataField(s21::SceneMove::XMove, change);
  transform.changeDataField(s21::SceneMove::ZMove, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X + change / 10, res.X);
  EXPECT_EQ(point.Y, res.Y);
  EXPECT_EQ(point.Z + change / 10, res.Z);
}

TEST(TransformationsMulti, XMoveAndYMoveAndZMove) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{2.0f};

  transform.changeDataField(s21::SceneMove::XMove, change);
  transform.changeDataField(s21::SceneMove::YMove, change);
  transform.changeDataField(s21::SceneMove::ZMove, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X + change / 10, res.X);
  EXPECT_EQ(point.Y + change / 10, res.Y);
  EXPECT_EQ(point.Z + change / 10, res.Z);
}

TEST(TransformationsMulti, XMoveAndYMoveAndScale2) {
  s21::MoveTransformatrions transform;
  s21::Point3D point{INP};
  float change{2.0f};

  transform.changeDataField(s21::SceneMove::XMove, change);
  transform.changeDataField(s21::SceneMove::YMove, change);
  transform.changeDataField(s21::SceneMove::Scale, change);
  s21::Point3D res{transform.getTransformMatrix().TransformPoint(point)};
  EXPECT_EQ(point.X * change + change / 10, res.X);
  EXPECT_EQ(point.Y * change + change / 10, res.Y);
  EXPECT_EQ(point.Z * change, res.Z);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}