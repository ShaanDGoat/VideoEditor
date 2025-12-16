#ifndef THEME_MANAGER_H_
#define THEME_MANAGER_H_

#include <vector>
#include "ui/Theme.h"

namespace csci3081 {

// The ThemeManager follows the observer pattern
class IThemeObserver {
public:
  virtual ~IThemeObserver(){};
  virtual void onThemeChanged(const Theme &newTheme) = 0;
};

class ThemeManager {
public:
  ThemeManager();
  ~ThemeManager();

  void setTheme(ThemeType type);
  void addCustomTheme(const std::map<ColorRole, Color>& colors);
  void toggleTheme();
  const Theme &getCurrentTheme() const { return *themes[currentThemeIndex]; }
  Color getColor(ColorRole role) const;

  void addObserver(IThemeObserver *observer);
  void removeObserver(IThemeObserver *observer);

  ThemeManager(const ThemeManager &) = delete;
  ThemeManager &operator=(const ThemeManager &) = delete;

private:
  std::vector<Theme *> themes;
  int currentThemeIndex;
  std::vector<IThemeObserver *> observers;

  void notifyObservers();
};

} // namespace csci3081

#endif // THEME_MANAGER_H_