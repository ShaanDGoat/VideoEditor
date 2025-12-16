#ifndef UI_CUSTOM_THEME_PANEL_H
#define UI_CUSTOM_THEME_PANEL_H

#include "ui/Container.h"
#include "ui/Button.h"
#include "ui/TextButton.h"
#include "ui/TextInput.h"
#include "ui/Label.h"
#include "ui/Theme.h"
#include <vector>
#include <functional>

namespace csci3081 {

class CustomThemePanel {
public:
  CustomThemePanel(float x, float y, float w, float h, 
                   std::function<void(const std::map<ColorRole, Color>&)> onApply,
                   std::function<void()> onCancel);
  ~CustomThemePanel();

  void draw() const;
  
  // Handling inputs
  void onMouseClick(float x, float y);
  void onChar(char c);
  void onKeyPress(int key); // Handle backspace

  bool isVisible() const { return visible; }
  void setVisible(bool v) { visible = v; }

private:
  float x, y, w, h;
  bool visible;
  
  Container *background;
  
  // We have 4 ColorRoles in a theme * 3 RGB vals = 12 inputs
  std::vector<TextInput*> inputs; 
  std::vector<Button*> colorPreviews;
  
  std::vector<Label*> labels;
  
  TextButton *applyBtn;
  TextButton *cancelBtn;
  
  // I was inspired by the callback functions from the Button class and 
  // used event-driven design principle here to handle apply/cancel actions.
  std::function<void(const std::map<ColorRole, Color>&)> onApplyCallback;
  std::function<void()> onCancelCallback;
  
  void updatePreviews();
  Color getColorFromInputs(int roleIndex);
};

} // namespace csci3081

#endif
