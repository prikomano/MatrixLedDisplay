#pragma once

#include <string>
#include <matrix/core.hh>

class TextManager : private Singleton {
  TextManager() = default;

  std::string textReference{};
  int position{};
  int max_position{};

  public:
  static auto& instance() {
    static auto tm = TextManager{}; 
    return tm;
  }

  void renderChar(int position, char c);
  void setText(std::string_view);
  void update();
};
