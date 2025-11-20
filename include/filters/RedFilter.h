#ifndef REDFILTER_H_
#define REDFILTER_H_

#include "filters/SimpleFilter.h"

namespace csci3081 {

class RedFilter : public SimpleFilter {
protected:
<<<<<<< HEAD
  virtual Color applyAtPixel(const Color& color) override {
=======
  std::string GetGPUCode() const { 
    std::string code = "trackColor = vec4(trackColor.r, 0, 0, trackColor.a);\n";
    return code;
  }

  virtual Color applyAtPixel(const Color& color) const override {
>>>>>>> 50334c95851049b52d1fd51d52ab5977f726feb5
    return Color(color.red(), 0, 0, color.alpha());
  }
};

} // namespace csci3081

#endif // REDFILTER_H_
