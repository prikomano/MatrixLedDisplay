#pragma once

#include <string>
#include <matrix/core.hh>

class TextManager : private Singleton {
  TextManager() = default;

  std::string textReference{};
  Matrix::Color color{.r = 255};
  int speed{1};

  int position{};
  int max_position{};

  public:
  static auto& instance() {
    static auto tm = TextManager{}; 
    return tm;
  }

  void renderChar(int position, char c);
  void update();

  // Setters
  void setText(std::string_view);
  void setColor(Matrix::Color c);
  void setSpeed(int s);

  // Getters
  auto getText()  const { return this->textReference; } 
  auto getColor() const { return this->color;         }
  auto getSpeed() const { return this->speed;         }
};
