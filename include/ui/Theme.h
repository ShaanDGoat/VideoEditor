#ifndef THEME_H_
#define THEME_H_

#include "graphics/Color.h"
#include <map>

namespace csci3081 {

enum class ThemeType { DARK, LIGHT, CUSTOM };

enum class ColorRole {
  WINDOW_BACKGROUND,
  PANEL_BACKGROUND,
  CONTAINER_BACKGROUND,
  TEXT_PRIMARY,
};

class Theme {
public:
  Theme(ThemeType type);
  Theme(const std::map<ColorRole, Color>& customColors);
  Color getColor(ColorRole role) const;
  ThemeType getType() const { return type; }

private:
  ThemeType type;
  // using map and enums to correspond elements with respective colors. I
  // believe map wasn't covered in class but hasmaps/dictionaries seemed perfect
  // for my use case.
  std::map<ColorRole, Color> colors;
  void initializeDarkTheme();
  void initializeLightTheme();
};

} // namespace csci3081

#endif
