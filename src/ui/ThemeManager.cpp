#include "ui/ThemeManager.h"
#include <algorithm>

namespace csci3081 {

ThemeManager::ThemeManager() { currentTheme = new Theme(ThemeType::DARK); }

ThemeManager::~ThemeManager() { delete currentTheme; }

void ThemeManager::setTheme(ThemeType type) {
  if (currentTheme->getType() != type) {
    delete currentTheme;
    currentTheme = new Theme(type);
    notifyObservers();
  }
}

void ThemeManager::setCustomTheme(const std::map<ColorRole, Color>& colors) {
  delete currentTheme;
  currentTheme = new Theme(colors);
  notifyObservers();
}

void ThemeManager::toggleTheme() {
  ThemeType currentType = currentTheme->getType();
  ThemeType newType;

  if (currentType == ThemeType::DARK) {
    newType = ThemeType::LIGHT;
  } else {
    newType = ThemeType::DARK;
  }

  setTheme(newType);
}

Color ThemeManager::getColor(ColorRole role) const {
  return currentTheme->getColor(role);
}

void ThemeManager::addObserver(IThemeObserver *observer) {
  if (observer != nullptr) {
    observers.push_back(observer);
  }
}

void ThemeManager::removeObserver(IThemeObserver *observer) {
  observers.erase(std::remove(observers.begin(), observers.end(), observer),
                  observers.end());
}

void ThemeManager::notifyObservers() {
  for (auto observer : observers) {
    observer->onThemeChanged(*currentTheme);
  }
}

} // namespace csci3081
