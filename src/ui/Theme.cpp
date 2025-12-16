#include "ui/Theme.h"

namespace csci3081 {

Theme::Theme(ThemeType type) : type(type) {
  if (type == ThemeType::DARK) {
    initializeDarkTheme();
  } else {
    initializeLightTheme();
  }
}

// This .at() is the same as doing color[role] in a normal hashmap/dictionary
Color Theme::getColor(ColorRole role) const { return colors.at(role); }

// Don't believe this "insert" syntax was covered in class, but I wanted to use
// a dictionary to map values of roles to associated colors. According to
// https://www.w3schools.com/cpp/cpp_maps.asp you can also use colors[role] =
// color, but this didn't work for me.
void Theme::initializeDarkTheme() {
  colors.insert({ColorRole::WINDOW_BACKGROUND, Color(0, 0, 0, 255)});
  colors.insert({ColorRole::PANEL_BACKGROUND, Color(80, 80, 80, 255)});
  colors.insert({ColorRole::CONTAINER_BACKGROUND, Color(40, 40, 40, 255)});

  // Text
  colors.insert({ColorRole::TEXT_PRIMARY, Color(255, 255, 255, 255)});
  colors.insert({ColorRole::TEXT_BUTTON, Color(255, 255, 255, 255)});
}

void Theme::initializeGrayTheme() {
  colors.insert({ColorRole::WINDOW_BACKGROUND, Color(128, 128, 128, 255)});
  colors.insert({ColorRole::PANEL_BACKGROUND, Color(150, 150, 150, 255)});
  colors.insert({ColorRole::CONTAINER_BACKGROUND, Color(140, 140, 140, 255)});

  colors.insert({ColorRole::TEXT_PRIMARY, Color(20, 20, 20, 255)});
  colors.insert({ColorRole::TEXT_BUTTON, Color(20, 20, 20, 255)});
}

void Theme::initializeLightTheme() {
  colors.insert({ColorRole::WINDOW_BACKGROUND, Color(245, 245, 245, 255)});
  colors.insert({ColorRole::PANEL_BACKGROUND, Color(220, 220, 220, 255)});
  colors.insert({ColorRole::CONTAINER_BACKGROUND, Color(235, 235, 235, 255)});

  colors.insert({ColorRole::TEXT_PRIMARY, Color(33, 33, 33, 255)});
  colors.insert({ColorRole::TEXT_BUTTON, Color(33, 33, 33, 255)});
}

} // namespace csci3081
