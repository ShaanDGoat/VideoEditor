#include "ui/ThemeManager.h"
#include <algorithm>

namespace csci3081 {

ThemeManager::ThemeManager() {
  themes.push_back(new Theme(ThemeType::DARK));
  themes.push_back(new Theme(ThemeType::LIGHT));
  currentThemeIndex = 0;
}

ThemeManager::~ThemeManager() {
  for (Theme *theme : themes) {
    delete theme;
  }
}

void ThemeManager::setTheme(ThemeType type) {
  for (int i = 0; i < themes.size(); i++) {
    if (themes[i]->getType() == type) {
      currentThemeIndex = i;
      notifyObservers();
      return;
    }
  }
}

void ThemeManager::addCustomTheme(const std::map<ColorRole, Color>& colors) {
  themes.push_back(new Theme(colors));
  currentThemeIndex = themes.size() - 1;
  notifyObservers();
}

void ThemeManager::toggleTheme() {
  currentThemeIndex = (currentThemeIndex + 1) % themes.size();
  notifyObservers();
}

Color ThemeManager::getColor(ColorRole role) const {
  return themes[currentThemeIndex]->getColor(role);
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
    observer->onThemeChanged(*themes[currentThemeIndex]);
  }
}

} // namespace csci3081
