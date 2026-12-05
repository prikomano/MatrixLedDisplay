#pragma once

#include <string>
#include <matrix/core.hh>

class TextManager : private Singleton {
  TextManager() = default;

  inline static std::string textReference{};
  inline static int position{};
  inline static int max_position{};

  public:
  static void renderChar(int position, char c);
    static void setText(std::string_view);
    static void update();
};
