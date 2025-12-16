#include "ui/CustomThemePanel.h"
#include <iostream>
#include <string>

namespace csci3081 {

CustomThemePanel::CustomThemePanel(float x, float y, float w, float h,
                                   std::function<void(const std::map<ColorRole, Color>&)> onApply,
                                   std::function<void()> onCancel)
    : x(x), y(y), w(w), h(h), onApplyCallback(onApply), onCancelCallback(onCancel), visible(false) {
  
  background = new Container(x, y, w, h, Color(50, 50, 50, 240));
  
  float padding = 0.01f;
  float contentX = x + padding;
  float contentY = y + padding;
  float currentY = contentY;
  
  // Header
  float colWidth = (w - 2*padding) / 6.5f;
  float rowHeight = 0.05f;
  
  // RGB Text Labels
  labels.push_back(new Label(contentX + .8f*colWidth, currentY, colWidth, rowHeight, "R", ColorRole::TEXT_PRIMARY, 24));
  labels.push_back(new Label(contentX + 1.8f*colWidth, currentY, colWidth, rowHeight, "G", ColorRole::TEXT_PRIMARY, 24));
  labels.push_back(new Label(contentX + 2.8f*colWidth, currentY, colWidth, rowHeight, "B", ColorRole::TEXT_PRIMARY, 24));
  
  currentY += rowHeight;
  
  // Rows
  const char* roleNames[] = {"Window", "Panel", "Container", "Text"};
  
  for (int i = 0; i < 4; i++) {
      // Role Label
      labels.push_back(new Label(contentX, currentY, 1.f*colWidth, rowHeight, roleNames[i], ColorRole::TEXT_PRIMARY, 24));
      
      // 3 Inputs for RGB
      for (int c = 0; c < 3; c++) {
          TextInput* input = new TextInput(contentX + (1.f + c)*colWidth, currentY, colWidth*0.6f, rowHeight*0.6f, "255");
          inputs.push_back(input);
      }
      
      // A little preview box to serve as an indicator for the color
      Button* preview = new Button(contentX + 4.f*colWidth, currentY, colWidth*0.6f, rowHeight*0.6f, Image(10,10));
      // Set the 10x10 box to white initially
      Image white(10, 10);
      for(int a=0;a<10;a++) {
        for(int b=0;b<10;b++) {
            white.setPixel(a,b,Color(255,255,255,255));
        }
      }
      preview->update(white);
      
      colorPreviews.push_back(preview);
      
      currentY += rowHeight * 1.4f;
  }
  
  // Apply and Cancel Buttns
  float btnW = 0.15f;
  float btnH = 0.06f;
  float btnY = y + h - padding - btnH;
  
  applyBtn = new TextButton(x + w/2 - btnW, btnY, btnW, btnH, "Apply", Color(255,255,255,255), 32, "Roboto-Regular.ttf", [this]() {
       // Create theme from the colors and then apply via callback
       std::map<ColorRole, Color> themeColors;
       themeColors.insert({ColorRole::WINDOW_BACKGROUND, getColorFromInputs(0)});
       themeColors.insert({ColorRole::PANEL_BACKGROUND, getColorFromInputs(1)});
       themeColors.insert({ColorRole::CONTAINER_BACKGROUND, getColorFromInputs(2)});
       themeColors.insert({ColorRole::TEXT_PRIMARY, getColorFromInputs(3)});
       if (this->onApplyCallback) this->onApplyCallback(themeColors);
       this->setVisible(false);
  });
  
  cancelBtn = new TextButton(x + w/2, btnY, btnW, btnH, "Cancel", Color(255,255,255,255), 32, "Roboto-Regular.ttf", [this]() {
      if (this->onCancelCallback) this->onCancelCallback();
      this->setVisible(false);
  });
}

CustomThemePanel::~CustomThemePanel() {
  delete background;
  for(auto l : labels) {
    delete l;
  }
  for(auto i : inputs) {
    delete i;
  }
  for(auto p : colorPreviews) {
    delete p;
  }
  delete applyBtn;
  delete cancelBtn;
}

Color CustomThemePanel::getColorFromInputs(int roleIndex) {
    int r = 0, g = 0, b = 0;
    try {
        std::string rs = inputs[roleIndex*3 + 0]->getText();
        std::string gs = inputs[roleIndex*3 + 1]->getText();
        std::string bs = inputs[roleIndex*3 + 2]->getText();
        
        if(rs.empty()) rs = "0";
        if(gs.empty()) gs = "0";
        if(bs.empty()) bs = "0";
        
        r = std::stoi(rs);
        g = std::stoi(gs);
        b = std::stoi(bs);
    } catch (...) {
        // invalid input
    }
    
    if(r<0) r=0; if(r>255) r=255;
    if(g<0) g=0; if(g>255) g=255;
    if(b<0) b=0; if(b>255) b=255;
    
    return Color(r, g, b, 255);
}

void CustomThemePanel::updatePreviews() {
    for(int i=0; i<4; i++) {
        Color c = getColorFromInputs(i);
        Image img(10, 10);
        for(int x=0; x<10; x++) {
            for(int y=0; y<10; y++) {
                img.setPixel(x,y, c);
            }
        }
        colorPreviews[i]->update(img);
    }
}

void CustomThemePanel::draw() const {
  if (!visible) return;
  background->draw();

  // I use for each loops a lot here for simplification of iteration logic. Not sure
  // if this was covered in class, but I learned this from a tutorial online:
  // https://www.digitalocean.com/community/tutorials/foreach-loop-c-plus-plus
  for(auto l : labels) {
    l->draw();
  }
  for(auto i : inputs) {
    i->draw();
  }
  for(auto p : colorPreviews) {
    p->draw();
  }
  applyBtn->draw();
  cancelBtn->draw();
}

void CustomThemePanel::onMouseClick(float mx, float my) {
  if (!visible) return;
  
  bool inputClicked = false;
  for(TextInput* input : inputs) {
      if (input->contains(mx, my)) {
          for(auto other : inputs) {
            other->setFocused(false);
          }
          input->onClick();
          inputClicked = true;
          break;
      }
  }
  
  if (!inputClicked) {
      for(auto input : inputs) {
        input->setFocused(false);
    }
  }
  
  if (applyBtn->contains(mx, my)) {applyBtn->onClick();}
  if (cancelBtn->contains(mx, my)) {cancelBtn->onClick();}
}

void CustomThemePanel::onChar(char c) {
  if (!visible) return;
  
  for(TextInput* input : inputs) {
      if (input->isFocused()) {
          input->onChar(c);
          updatePreviews();
          break;
      }
  }
}

void CustomThemePanel::onKeyPress(int key) {
  if (!visible) return;
  
  // GLFW_KEY_BACKSPACE is 259
  if (key == 259) {
      for(TextInput* input : inputs) {
          if (input->isFocused()) {
              input->onBackspace();
              updatePreviews();
              break;
          }
      }
  }
}

} // namespace csci3081
