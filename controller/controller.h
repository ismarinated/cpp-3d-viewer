/*!
 * \file controller.h
 * \brief Контроллер для управления сценой.
 *
 * Этот файл реализует класс Controller, который:
 * - загружает сцену из файла через объект класса FileReader;
 * - хранит текущий объект Scene;
 * - предоставляет доступ к сцене для дальнейшей работы.
 */

#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "../model/model.h"

namespace s21 {

/*!
 * \brief Класс контроллера.
 *
 * Инкапсулирует работу с моделью сцены и предоставляет
 * методы для загрузки 3D-объекта из файла и доступа к ней.
 */

class Controller {
 private:
  Scene _scene;

 public:
  void InputScene(const std::string &path, NormalizationParameters params) {
    FileReader fr;
    _scene = fr.ReadScene(path, params);
  }

  Scene &GetScene() { return _scene; }

  ~Controller() = default;
};

}  // namespace s21

#endif  // CONTROLLER_H