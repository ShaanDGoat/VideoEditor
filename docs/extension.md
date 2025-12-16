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
    - Switch Between Themes: press the toggle theme button to switch between a predefined dark and light theme, as well as any custom themes you have created with the theme manager. New themes are NOT saved when the program is closed.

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

Keyboard Shortcuts
    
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
    
Theme Manager
    The theme manager consists of 
    