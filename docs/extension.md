## Keyboard Shortcuts & Theme Manager

### Authors

LockedIn

* Shaan Sidhu
* Grant Howett
* Adil Arya
* Nithin Monni

### Overview

We made 2 extensions to the original project. One being many keyboard shortcuts and the other was a theme manager.



### User Documentation

Theme Manager:
    - Create new theme: Create your own custom colored theme by pressing on the theme manager button. A new interface will pop up, in which you click on an RGB value to change, delete the current value using backspace, and type in your own value. The RGB values range between and including 0 - 255.
    - Switch Between Themes: press the toggle theme button to switch between a predefined dark and light theme, as well as any custom themes you have created with the theme manager.

Keyboard Shortcuts:
    - Play/Pause: use spacebar to play or pause the video playback
    - New Track: use the 'N' key to create a new track
    - Skip Forward/Backward: left arrow key to skip backward, right arrow key to skip forward
    - Jump to beginning: reset playback to the beginning using 'O' key
    - Jump to end: move playback to end of the video using 'P' key
    - Add to Track: select a video or image and press 'enter' key to add it to the track
    - Remove from track: select a track with a video or image loaded into it, and press 'backspace' key to remove it from the track
    - switch selected track: press the '[' key to swap which track is selected

### Developer Documentation

#### UML
```mermaid
classDiagram
    Application *-- ThemeManager
    Application *-- CustomThemePanel

    Theme --> ThemeType
    Theme --> ColorRole
    
    ThemeManager "1" o-- "many" Theme
    ThemeManager "1" o-- "many" IThemeObserver
    
    IThemeObserver <|.. Label
    IThemeObserver <|.. ButtonPanel
    IThemeObserver <|.. ExportMenuView
    
    Glyph <|-- Label
    Button <|-- TextInput
    
    CustomThemePanel "1" *-- "1" Container
    CustomThemePanel "1" *-- "12" TextInput
    CustomThemePanel "1" *-- "many" Button
    CustomThemePanel "1" *-- "many" Label
    CustomThemePanel "1" *-- "2" TextButton
    
    class Application {
        -Window* window
        -ThemeManager* themeManager
        -ButtonPanel* assetActionsPanel
        -ButtonPanel* trackActionsPanel
        -ButtonPanel* filterPanel
        -CustomThemePanel* customThemePanel
        +onKeyPress(int key, int scancode, int action, int mods)
        +onChar(unsigned int codepoint)
        -createNewTrack()
        -addSelectedAssetToSelectedTrack()
        -removeAssetFromSelectedTrack()
        -togglePlayPause()
        -skipForward()
        -skipBackward()
        -jumpToStart()
        -jumpToEnd()
        -nextTrack()
        -previousTrack()
    }

    class Theme {
        <<enumeration>>
        ThemeType type
        Map~ColorRole, Color~ colors
        +Theme(ThemeType type)
        +Theme(Map~ColorRole, Color~ customColors)
        +getColor(ColorRole role) Color
        +getType() ThemeType
    }
    
    class ThemeType {
        <<enumeration>>
        DARK
        LIGHT
        CUSTOM
    }
    
    class ColorRole {
        <<enumeration>>
        WINDOW_BACKGROUND
        PANEL_BACKGROUND
        CONTAINER_BACKGROUND
        TEXT_PRIMARY
    }

    class ThemeManager {
        -vector~Theme*~ themes
        -int currentThemeIndex
        -vector~IThemeObserver*~ observers
        +setTheme(ThemeType type)
        +addCustomTheme(Map~ColorRole, Color~ colors)
        +toggleTheme()
        +getCurrentTheme() Theme&
        +getColor(ColorRole role) Color
        +addObserver(IThemeObserver* observer)
        +removeObserver(IThemeObserver* observer)
        -notifyObservers()
    }
    
    class IThemeObserver {
        <<interface>>
        +onThemeChanged(Theme& newTheme)*
    }
    
    
    class Label {
        -Text* textRenderer
        -Image* textImage
        -Texture* labelTexture
        -ColorRole colorRole
        -string text
        -int fontSize
        +setText(string text)
        +onThemeChanged(Theme& newTheme)
        -updateImage(Color& color)
    }
    
    
    class TextInput {
        -string currentText
        -Color textColor
        -Text* textRenderer
        -Image* textImage
        -bool focused
        +setText(string text)
        +getText() string
        +setFocused(bool focused)
        +onChar(char c)
        +onBackspace()
        -updateTextTexture()
    }
    
    class CustomThemePanel {
        -float x, y, w, h
        -bool visible
        -Container* background
        -vector~TextInput*~ inputs
        -vector~Button*~ colorPreviews
        -vector~Label*~ labels
        -TextButton* applyBtn
        -TextButton* cancelBtn
        -function~void(Map~ColorRole,Color~)~ onApplyCallback
        -function~void()~ onCancelCallback
        +draw()
        +onMouseClick(float x, float y)
        +onChar(char c)
        +onKeyPress(int key)
        -updatePreviews()
        -getColorFromInputs(int roleIndex) Color
    }
    
    class ButtonPanel {
        +onThemeChanged(Theme& newTheme)
    }
    
    class Container {
        +setBackgroundColor(Color& newColor)
    }
```

#### Keyboard Shortcuts
    
    How shortcuts work:
        only a few things are needed for our implementation of keyboard shortcuts:
            - A key callback that communicates with the instance of the running application (found below include statements in Application.cpp)
            - A function that handles all key callbacks (onKeyPress() in Application.cpp)
            - Functions for all shortcuts defining what each should do (togglePlayPause(), skipForward() createNewTrack() etc.)

    Adding a new shortcut:
        1. must define a function in Application.cpp, that tells how to handle a certain key press.
        
        2a. if the shortcut is for functionality that came with your install, you may need to comment out some code within application.cpp to avoid duplicate definitions and unintedned calls. 
        If you did have to comment out or remove some code, replace that code with a call to the function you defined that handles the function of the keyboard shortcut.
        
        2b. if the shortcut is for some functionality you added yourself, you can likely skip this step.
        If your shortcut does not interact with any existing buttons, you can likely skip this step
        
        3. Add an if statement to the onKeyPress() function in Application.cpp, below the run() method.
        To figure out the correct keybind, run the program, press the key you want to use, and check the terminal for the integer that is associated with it.
    
#### Themes
##### 1. Theme Manager
    The theme manager consists of several additional new files/classes including:
    - `Theme.h`: for mapping 4 RGB values to their respective parts of the editor
    - `ThemeManager.h`: which also includes the IThemeObserver interface
    - `CustomThemePanel.h`: a new window to add custom themes which also depends on the files below
    - `TextInput.h`: self explanatory
    - `Label.h`: to abstract away logic for reloading text when colors are changed

While the system starts off with two themes: dark and light, the theme manager system allows for users to create as many custom themes as desired by using a dynamic array (vector) and appending newly created themes to the end. The Theme Manager also contains the `IThemeObserver` interface which, as the name suggests, allows inhereting components to be observers to the Theme Manager. As we can see in the UML diagram, we have 3 observers `ButtonPanel.h`, `ExportMenuPreview.h`, and `Label.h`. Some background rendering is still handled within `Application.cpp`

---

The theme manager depends on `Theme.h` which provides a structure for the themes. We include 2 enums, `ThemeType` and `ColorRole`. The latter is important since each of the values in the enum will map to their respective RGB value within the theme. For example, we can see values are mapped in the light themed variant below:

```cpp
void Theme::initializeLightTheme() {
  colors.insert({ColorRole::WINDOW_BACKGROUND, Color(245, 245, 245, 255)});
  colors.insert({ColorRole::PANEL_BACKGROUND, Color(220, 220, 220, 255)});
  colors.insert({ColorRole::CONTAINER_BACKGROUND, Color(235, 235, 235, 255)});

  colors.insert({ColorRole::TEXT_PRIMARY, Color(33, 33, 33, 255)});
}
```

##### 2. Custom Theme Panel
When a user clicks the "Add Custom Theme" on the application, it opens up a window which is implemented in `CustomThemePanel.cpp`. Within the window we have 12 text inputs for 3 RGB values x 4 `ColorRoles`. Here is a look at how the `TextInput` dependency handles dynamic inputs:

```cpp
void TextInput::onChar(char c) {
  // Only allow RGB vals
  if (currentText.length() < 3 && isdigit(c)) {
      currentText += c;
      updateTextTexture();
  }
}

void TextInput::onBackspace() {
  if (!currentText.empty()) {
      currentText.pop_back();
      updateTextTexture();
  }
}
```

---

The most technically challenging aspect of this was dynamically generating the 10x10 preview boxes when the user changes the RGB values which lets them see what the color will look like before applying the theme. The Let's see how we do this in CustomThemePanel:
```cpp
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
```

The `updatePreviews` function is triggered for every `onKeyPress` event. When the theme is applied, we set the index `currentThemeIndex` in the list of themes to `size - 1` to represent the theme we just appended to the end of the array. Even when the user toggles themes again, the custom theme will remain as it is stored in `themes`.

##### 3. Implementation in Application.cpp
We have the general structure for themes and managing them, let's see how we use them in `Application.cpp`:

```cpp
// Create UI labels at top of each section
  Label *assetsLabel = new Label(0.02, 0.0, 0.09, TITLE_HEIGHT, "Assets",
                                 ColorRole::TEXT_PRIMARY, 40);
  labels.push_back(assetsLabel);
  themeManager->addObserver(assetsLabel);

  Label *viewportLabel = new Label(VIEWPORT_X + 0.02, 0.0, 0.1, TITLE_HEIGHT,
                                   "Viewport", ColorRole::TEXT_PRIMARY, 40);
  labels.push_back(viewportLabel);
  themeManager->addObserver(viewportLabel);

  Label *exportLabel = new Label(EXPORT_MENU_X - 0.01, 0.0, 0.09, TITLE_HEIGHT,
                                 "Export", ColorRole::TEXT_PRIMARY, 40);
  labels.push_back(exportLabel);
  themeManager->addObserver(exportLabel);

  Label *tracksLabel = new Label(TRACK_ACTIONS_WIDTH + 0.02, TRACKS_Y, 0.1,
                                 0.05, "Tracks", ColorRole::TEXT_PRIMARY, 40);
  labels.push_back(tracksLabel);
  themeManager->addObserver(tracksLabel);
```

The above shows us how we take the original visual components, and then add them as observers of the theme manager. It's really that simple since we already have an `onThemeChanged` method implemented and overriden in each observer class. 


---

More about this custom `Label` class. I realized in order to change the color of text, it seems you have to rerender the texture. So, I made a class inheriting from Glyph to abstract away the rendering. Here is the main logic for changing the color:

```cpp
void Label::updateImage(const Color &color) {
  if (textRenderer) {
    textRenderer->setColor(color);
    if (textImage) {
      delete textImage;
    }
    textImage = textRenderer->renderToImage();

    // Recreate texture
    delete labelTexture;
    labelTexture = new Texture(*textImage);
    std::vector<Texture *> txs;
    txs.push_back(labelTexture);
    setTextures(txs);
  }
}
```

We can also see how `Label.cpp` implements the inherited `onThemeChanged` method:

```cpp
void Label::onThemeChanged(const Theme &newTheme) {
  updateImage(newTheme.getColor(colorRole));
}
```

#### Further Improvements

For the ThemeManager, it would be nice to also make `Application.cpp` an observer component of ThemeManager that way instead of updating certain parts of the background in the update loop, it only updates when the theme is toggled.

```cpp
// inside the update loop of Application.cpp, inefficient compared to updating only on theme toggle
Color bgColor = themeManager->getColor(ColorRole::WINDOW_BACKGROUND);
      glClearColor(bgColor.red() / 255.0f, bgColor.green() / 255.0f,
                   bgColor.blue() / 255.0f, bgColor.alpha() / 255.0f);
      glClear(GL_COLOR_BUFFER_BIT);

      // Draw viewport (red section)
      video->draw();
```

I also realized that the 10x10 preview boxes only update when hitting "Backspace" instead of also when inputting numbers. Both of the issues are pretty easy fixes and I would have done them if I realized the bugs sooner. 

---

For the shortcuts, it would be good to also have a help window/panel which shows you what all the keybinds do. There should also be some key redundancy for shortcuts like jump to start/end since different OS's have different keys representing home and end respectively.
    
