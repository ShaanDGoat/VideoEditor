#include "Application.h"
#include "Image.h"
#include "Video.h"
#include "assets/CompositeAssetFactory.h"
#include "assets/DefaultAssetFactory.h"
#include "assets/ImageAssetFactory.h"
#include "assets/TextAssetFactory.h"
#include "assets/VideoAssetFactory.h"
#include "graphics/Glyph.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Text.h"
#include "ui/Button.h"
#include "ui/IconButton.h"
#include "ui/Label.h"
#include "ui/ThemeManager.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>

// Include glad and glfw for graphics and windowing
#include <GLFW/glfw3.h>
#include <glad/glad.h>

static csci3081::Application *g_app_instance = nullptr;

static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (g_app_instance) {
        g_app_instance->onKeyPress(key, scancode, action, mods);
    }
}

static void char_callback(GLFWwindow* window, unsigned int codepoint) {
    if (g_app_instance) {
        g_app_instance->onChar(codepoint);
    }
}


namespace csci3081 {

Application::Application()
    : blank(10, 10), lowFilter(0.25 * 255), highFilter(0.75 * 255) {

  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

  window = new Window();
  window->addObserver(*this);

  // NEW: register this Application as the global instance
  g_app_instance = this;

  // NEW: tell GLFW to send key events to our callback
  glfwSetKeyCallback(window->getWindow(), key_callback);

  // Similar to the above, but for character input (numbers in this case)
  glfwSetCharCallback(window->getWindow(), char_callback);


  themeManager = new ThemeManager();

  // Initialize new components
  timeline = nullptr;
  assetActionsPanel = nullptr;
  trackActionsPanel = nullptr;
  filterPanel = nullptr;
  trackVisualization = nullptr;
  exportFacade = nullptr;
  exportMenuModel = nullptr;
  exportMenuView = nullptr;
  exportMenuController = nullptr;

  // Panel to add custom theme
  float pW = 0.6f;
  float pH = 0.7f;
  customThemePanel = new CustomThemePanel((1.0f - pW)/2.0f, (1.0f - pH)/2.0f, pW, pH, 
      [this](const std::map<ColorRole, Color>& colors) {
          themeManager->addCustomTheme(colors);
      },
      []() {
          // Cancel callback does nothing
      }
  );

  for (int y = 0; y < blank.getHeight(); y++) {
    for (int x = 0; x < blank.getWidth(); x++) {
      // blank.setPixel(x, y, Color(32, 32, 32, 255));
      blank.setPixel(x, y, Color(255, 255, 255, 0));
    }
  }
}

Application::~Application() {
  // Delete assets
  for (IAsset *asset : assets) {
    delete asset;
  }

  delete timeline;
  delete assetFactory;
  delete exportMenuController;
  delete exportMenuView;
  delete exportMenuModel;
  delete exportFacade;
  delete trackVisualization;
  delete assetActionsPanel;
  delete trackActionsPanel;
  delete window;
  delete themeManager;
  glfwTerminate();
}

void Application::addFilters() {

  // The following filters are run on the GPU to make them lightning fast.
  // Remember that on the GPU calculations are done on a per pixel basis.
  // Here are some variables that are available for you to use:
  //
  // * time - a floating point value between 0 and 1 that represents the current
  // time on a track. (See gradient filter)
  // * pos - the x,y position on the screen (See gradient filter)
  // * aggregateColor - the color (RGBA) that has been aggregated from all
  // previous tracks (See Bright filter)
  // * trackColor -  the color (RGBA) of the current track texture (See Low
  // threshold filter)

  filterPanel->addTextButton("None", [this]() {
    // Reset the filter
    Track *track = this->timeline->getTrack(this->trackSelected);
    track->setFilter(NoFilter::instance());
    this->updateFilters();
  });

  filterPanel->addTextButton("Bright", [this]() {
    std::string code = "aggregateColor *= vec4(2.0, 2.0, 2.0, 1);\n"
                       "trackColor *= vec4(2.0, 2.0, 2.0, 1);\n";

    Track *track = this->timeline->getTrack(this->trackSelected);
    static GpuOnlyFilter filter(code);
    track->setFilter(filter);
    this->updateFilters();
  });

  filterPanel->addTextButton("Gradient", [this]() {
    // Draw a color gradient
    std::string code = "trackColor *= vec4(pos.x , pos.y, time, 1.0);\n";

    Track *track = this->timeline->getTrack(this->trackSelected);
    static GpuOnlyFilter filter(code);
    track->setFilter(filter);
    this->updateFilters();
  });

  filterPanel->addTextButton("Low", [this]() {
    // Calculate a low threshold
    Track *track = this->timeline->getTrack(this->trackSelected);
    track->setFilter(this->lowFilter);
    this->updateFilters();
  });

  filterPanel->addTextButton("High", [this]() {
    // Calculate a high threshold
    Track *track = this->timeline->getTrack(this->trackSelected);
    track->setFilter(this->highFilter);
    this->updateFilters();
  });

  filterPanel->addTextButton("Greyscale", [this]() {
    // Greyscale the image
    std::string code =
        "float grey = (trackColor.r + trackColor.g + trackColor.b) / 3.0;\n"
        "trackColor = vec4(grey, grey, grey, trackColor.a);\n";
    Track *track = this->timeline->getTrack(this->trackSelected);
    static GpuOnlyFilter filter(code);
    track->setFilter(filter);
    this->updateFilters();
  });

  filterPanel->addTextButton("Red", [this]() {
    // Only show the red channel
    Track *track = this->timeline->getTrack(this->trackSelected);
    track->setFilter(this->redFilter);
    this->updateFilters();
  });

  filterPanel->addTextButton("Chroma", [this]() {
    // Green screen effect
    std::string code = "float greenThreshold = 0.6;\n"
                       "if (trackColor.g > greenThreshold && trackColor.r < "
                       "greenThreshold && trackColor.b < greenThreshold) {\n"
                       "  trackColor.a = 0.0;\n"
                       "}\n";
    Track *track = this->timeline->getTrack(this->trackSelected);
    static GpuOnlyFilter filter(code);
    track->setFilter(filter);
    this->updateFilters();
  });

  filterPanel->addTextButton("Circle", [this]() {
    // Set the transparency the the trackColor to 0 if it is outside of the
    // circle
    std::string code = "float dist = distance(pos, vec2(0.5,0.5));\n"
                       "if (dist > 0.5) {\n"
                       "  trackColor.a = 0.0;\n"
                       "}\n";

    Track *track = this->timeline->getTrack(this->trackSelected);
    static GpuOnlyFilter filter(code);
    track->setFilter(filter);
    this->updateFilters();
  });

  filterPanel->addTextButton("Disolve", [this]() {
    // Set the transparency of the trackColor to disolve over time

    std::string code = "trackColor.a *= (1.0 - time);\n";

    Track *track = this->timeline->getTrack(this->trackSelected);
    static GpuOnlyFilter filter(code);
    track->setFilter(filter);
    this->updateFilters();
  });

  filterPanel->addTextButton("Special", [this]() {
    // Come up with your own filter.
    // warm temperature filter (like red, but many colors)
    std::string code = "trackColor.r += 0.1;\n"
                       "trackColor.g += 0.05;\n"
                       "trackColor.b -= 0.05;\n";
    Track *track = this->timeline->getTrack(this->trackSelected);
    static GpuOnlyFilter filter(code);
    track->setFilter(filter);
    this->updateFilters();
  });
}

void Application::updateFilters() {
  std::vector<std::string> trackFilters;
  for (int i = 0; i < this->timeline->getTrackCount(); i++) {
    Track *track = this->timeline->getTrack(i);
    trackFilters.push_back(track->getFilter().GetGPUCode());
  }
  this->trackShader->update(trackFilters);
}

int Application::run(int argc, char *argv[]) {

  // --------------------------------------------------------------------
  // Setup composite factory with all asset types
  // --------------------------------------------------------------------

  // Create composite factory and add all factories
  CompositeAssetFactory *compositeFactory = new CompositeAssetFactory();
  compositeFactory->add(new TextAssetFactory());
  compositeFactory->add(new ImageAssetFactory());
  compositeFactory->add(new VideoAssetFactory());
  compositeFactory->add(new DefaultAssetFactory());
  assetFactory = compositeFactory;

  // Loops through command line arguments and create assets using factory
  for (int i = 1; i < argc; i++) {
    assets.push_back(assetFactory->create(argv[i]));
  }

  if (assets.size() == 0) {
    assets.push_back(assetFactory->create("default"));
  }

  // --------------------------------------------------------------------
  // Setup Timeline with initial track
  // --------------------------------------------------------------------
  timeline = new Timeline();
  trackSelected = timeline->addTrack("Video Layer 1");
  this->trackTextures.push_back(new Texture(blank));

  std::cout << "Timeline created with " << timeline->getTrackCount()
            << " track(s)" << std::endl;

  // --------------------------------------------------------------------
  // Initialize selection state
  // --------------------------------------------------------------------
  assetSelected = (assets.size() > 0) ? 0 : -1;
  entrySelected = -1;

  // -------------------------------------
  // Create User Interface - NEW LAYOUT
  // -------------------------------------

  // Layout constants for new design
  const float TITLE_HEIGHT = 0.035f;         // Title space at top
  const float ASSET_AREA_WIDTH = 0.12f;      // Left side for assets (35%)
  const float ASSET_THUMBNAIL_HEIGHT = 0.5f; // Height for thumbnails
  const float ASSET_ACTIONS_HEIGHT = 0.06f;  // Height for asset action buttons
  const float VIEWPORT_X = 0.35f;            // Viewport starts at 35%
  const float VIEWPORT_WIDTH = 0.57;         // Viewport width (50%)
  const float VIEWPORT_HEIGHT = 0.57;        // Viewport height (50%)
  const float EXPORT_MENU_WIDTH = 0.08f;     // Right side export menu (15%)
  const float EXPORT_MENU_X = 0.92f;         // Export menu X position
  const float TRACK_ACTIONS_WIDTH = 0.08f;   // Left fuschia section (10%)
  const float TRACKS_Y = 0.62f;              // Tracks start at 62%
  const float TRACKS_HEIGHT = 0.38f;         // Tracks section height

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

  // Create thumbnail buttons in ASSET AREA (blue section)
  for (int i = 0; i < assets.size(); i++) {
    float buttonX = 0.02 + 0.11 * (i % 3);                // 3 columns
    float buttonY = TITLE_HEIGHT + 0.01 + 0.11 * (i / 3); // Multiple rows

    // Determine badge icon based on asset type
    std::string badgeIconPath;
    switch (assets[i]->getAssetType()) {
    case AssetType::VIDEO:
      badgeIconPath = "assets/icons/movie.png";
      break;
    case AssetType::IMAGE:
      badgeIconPath = "assets/icons/image.png";
      break;
    case AssetType::TEXT:
      badgeIconPath = "assets/icons/text_fields_alt.png";
      break;
    default:
      badgeIconPath = ""; // No badge for default assets
      break;
    }

    // Create IconButton with badge
    IconButton *button = new IconButton(
        buttonX, buttonY, 0.1, 0.1, assets[i]->getThumbnail(),
        [this, i]() {
          this->assetSelected = i;
          this->is_playing = false;
          std::cout << "Selected asset " << i << std::endl;
        },
        badgeIconPath, 0.025f);

    buttons.push_back(button);
  }

  // Create ASSET ACTIONS panel (yellow section) - now HORIZONTAL for
  // side-by-side buttons
  assetActionsPanel = new ButtonPanel(
      0.0f, TITLE_HEIGHT + ASSET_THUMBNAIL_HEIGHT, ASSET_AREA_WIDTH,
      ASSET_ACTIONS_HEIGHT, themeManager->getColor(ColorRole::PANEL_BACKGROUND),
      ButtonPanel::LayoutDirection::HORIZONTAL);

  themeManager->addObserver(assetActionsPanel);

  // Calculate explicit button width for 2 buttons side-by-side
  // Width = (total_width - 2*padding - spacing) / 2
  float padding = 0.01f;
  float spacing = 0.005f;
  float buttonWidth = (ASSET_AREA_WIDTH - 2 * padding - spacing) / 2.0f;

  assetActionsPanel->setButtonSize(buttonWidth, ASSET_ACTIONS_HEIGHT * 0.7);
  assetActionsPanel->setButtonSpacing(spacing);

  // Add action buttons for assets - with color-coded text
  assetActionsPanel->addTextButton("+ Add", [this]() {
    // std::cout << "Add to Track clicked" << std::endl;

    // if (assetSelected < 0 || assetSelected >= assets.size()) {
    //   std::cerr << "No asset selected" << std::endl;
    //   return;
    // }

    // if (trackSelected < 0 || trackSelected >= timeline->getTrackCount()) {
    //   std::cerr << "No valid track selected" << std::endl;
    //   return;
    // }

    // // Get selected asset
    // IAsset *asset = assets[assetSelected];

    // // Get the selected track to calculate start time
    // Track *track = timeline->getTrack(trackSelected);
    // double startTime = track->getTotalDuration(); // Add at end of this track

    // // Get duration from asset
    // double duration = asset->getDuration();

    // // Create timeline entry
    // TimelineEntry entry(asset, startTime, duration);

    // // Add to selected track
    // bool success = timeline->addEntryToTrack(trackSelected, entry);

    // if (success) {
    //   std::cout << "Added asset " << assetSelected << " to track "
    //             << trackSelected << " at time " << startTime
    //             << "s (duration: " << duration << "s)" << std::endl;
    // } else {
    //   std::cerr << "Failed to add asset to track (may overlap)" << std::endl;
    // }
    addSelectedAssetToSelectedTrack();
  });

  assetActionsPanel->addTextButton("- Remove", [this]() {
    // std::cout << "Remove from Track clicked" << std::endl;

    // if (entrySelected < 0) {
    //   std::cerr << "No timeline entry selected" << std::endl;
    //   return;
    // }

    // if (trackSelected < 0 || trackSelected >= timeline->getTrackCount()) {
    //   std::cerr << "No valid track selected" << std::endl;
    //   return;
    // }

    // Track *track = timeline->getTrack(trackSelected);
    // if (entrySelected >= track->getEntryCount()) {
    //   std::cerr << "Invalid entry index" << std::endl;
    //   return;
    // }

    // bool success = track->removeEntry(entrySelected);
    // if (success) {
    //   std::cout << "Removed entry " << entrySelected << " from track "
    //             << trackSelected << std::endl;
    //   entrySelected = -1; // Clear selection
    // } else {
    //   std::cerr << "Failed to remove entry" << std::endl;
    // }
    removeAssetFromSelectedTrack();
  });

  filterPanel = new ButtonPanel(
      VIEWPORT_X, TITLE_HEIGHT + VIEWPORT_HEIGHT, VIEWPORT_WIDTH,
      ASSET_ACTIONS_HEIGHT, themeManager->getColor(ColorRole::PANEL_BACKGROUND),
      ButtonPanel::LayoutDirection::HORIZONTAL);
  themeManager->addObserver(filterPanel);

  filterPanel->setButtonSize(buttonWidth / 1.2, ASSET_ACTIONS_HEIGHT * 0.7);
  filterPanel->setButtonSpacing(spacing);

  addFilters();

  // Create play button (centered below viewport)
  Button *play =
      new Button(VIEWPORT_X + VIEWPORT_WIDTH / 2 - 0.025f, // Centered
                 TITLE_HEIGHT + VIEWPORT_HEIGHT - 0.12f,   // Bottom of viewport
                 0.05, 0.1, Image("assets/images/play.png"), [this]() {
                //    this->is_playing = !this->is_playing;
                //    if (this->is_playing) {
                //      startPlayTime = std::chrono::steady_clock::now();
                //    }
                togglePlayPause();
                 });
  play->setBorder(false);

  buttons.push_back(play);

  // Create TRACK ACTIONS panel (fuschia section)
  trackActionsPanel =
      new ButtonPanel(0.0f,
                      TRACKS_Y + 0.05f, // Leave room for Tracks label
                      TRACK_ACTIONS_WIDTH, TRACKS_HEIGHT - 0.05f,
                      themeManager->getColor(ColorRole::PANEL_BACKGROUND),
                      ButtonPanel::LayoutDirection::VERTICAL);
  themeManager->addObserver(trackActionsPanel);

  // Make buttons have spacing and reasonable size
  trackActionsPanel->setButtonSpacing(0.01f);
  trackActionsPanel->setButtonSize(-1, 0.04f);

  // add theme toggle button to action panel
  trackActionsPanel->addTextButton("Toggle Theme",
                                   [this]() { themeManager->toggleTheme(); });
  
  trackActionsPanel->addTextButton("Add Custom Theme",
                                   [this]() { customThemePanel->setVisible(true); });

  // Add action buttons for tracks with symbols
  trackActionsPanel->addTextButton("+ New Track", [this]() {
    // std::cout << "New Track clicked" << std::endl;

    // // Create a new track
    // size_t trackIndex = timeline->addTrack();

    // // Switch to the new track
    // trackSelected = trackIndex;
    // entrySelected = -1; // Clear entry selection

    // std::cout << "Created track " << trackIndex << ", now using track "
    //           << trackSelected << std::endl;

    // this->trackTextures.push_back(new Texture(blank));
    // this->video->setTextures(trackTextures);
    // this->updateFilters();
    createNewTrack();
  });

  trackActionsPanel->addTextButton("X Clear All", [this]() {
    std::cout << "Clear Tracks clicked" << std::endl;

    // Clear all tracks and create a new one
    timeline->clearTracks();
    trackSelected = timeline->addTrack("Video Layer 1");
    entrySelected = -1; // Clear entry selection

    std::cout << "Cleared all tracks, created new track 0" << std::endl;

    this->trackTextures.clear();
    this->trackTextures.push_back(new Texture(blank));
    this->video->setTextures(trackTextures);
    this->updateFilters();
  });

  trackActionsPanel->addTextButton("< Prev Track", [this]() {
    std::cout << "Previous Track clicked" << std::endl;

    if (timeline->getTrackCount() == 0) {
      std::cerr << "No tracks available" << std::endl;
      return;
    }

    // Move to previous track (with wrapping)
    if (trackSelected > 0) {
      trackSelected--;
    } else {
      trackSelected = timeline->getTrackCount() - 1; // Wrap to last track
    }

    entrySelected = -1; // Clear entry selection when switching tracks
    std::cout << "Selected track " << trackSelected << std::endl;
  });

  trackActionsPanel->addTextButton("> Next Track", [this]() {
    std::cout << "Next Track clicked" << std::endl;

    if (timeline->getTrackCount() == 0) {
      std::cerr << "No tracks available" << std::endl;
      return;
    }

    // Move to next track (with wrapping)
    if (trackSelected < timeline->getTrackCount() - 1) {
      trackSelected++;
    } else {
      trackSelected = 0; // Wrap to first track
    }

    entrySelected = -1; // Clear entry selection when switching tracks
    std::cout << "Selected track " << trackSelected << std::endl;
  });

  // Create EXPORT MENU (MVC pattern on right side)
  exportFacade = new ExportFacade();
  exportMenuModel = new ExportMenuModel();
  exportMenuView =
      new ExportMenuView(EXPORT_MENU_X, TITLE_HEIGHT, EXPORT_MENU_WIDTH,
                         VIEWPORT_HEIGHT, exportMenuModel);
  themeManager->addObserver(exportMenuView);

  exportMenuController =
      new ExportMenuController(exportMenuModel, exportMenuView, exportFacade);
  exportMenuView->setController(exportMenuController);

  // Set initial asset for export
  if (assets.size() > 0) {
    exportMenuModel->setAsset(assets[0]);
    exportMenuModel->setFilename("export.png");
  }

  // Set timeline for video export
  exportMenuModel->setTimeline(timeline);

  // Update view to create UI buttons now that controller is set
  exportMenuView->update();

  // Create video frame (viewport - red section)
  const Image &image = assets[0]->getFrame();
  // Texture videoTexture(image);
  trackShader = new TrackShader();
  updateFilters();
  video = new Glyph(VIEWPORT_X, TITLE_HEIGHT, VIEWPORT_WIDTH, VIEWPORT_HEIGHT,
                    trackShader);
  video->setTextures(trackTextures);
  // video.addTexture(videoTexture);

  // video.addTexture(imageTexture);

  // Create the track panel background (dark gray, no asset overlay)
  /*ColorRect trackPanelBg(10, 10, Color(30, 30, 30, 255));
  Glyph trackPanel(TRACK_ACTIONS_WIDTH, TRACKS_Y + 0.05f,
                   1.0f - TRACK_ACTIONS_WIDTH, TRACKS_HEIGHT - 0.05f,
                   trackPanelBg.getImage());*/

  // Create track visualization
  trackVisualization = new TrackVisualization(
      TRACK_ACTIONS_WIDTH, TRACKS_Y + 0.05f, 1.0f - TRACK_ACTIONS_WIDTH,
      TRACKS_HEIGHT - 0.05f, timeline);

  // Set the window drawing area
  glViewport(0, 0, image.getWidth(), image.getHeight());

  // -------------------------------------
  // Window operations
  // -------------------------------------
  while (!glfwWindowShouldClose(window->getWindow())) {
    if (glfwGetKey(window->getWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS) {
      glfwSetWindowShouldClose(window->getWindow(), true);
    }


    double timeSinceStart = timeline->getCurrentTime(); // added here ======================================================================================

    double timeSinceStart = 0.0;
    /*if (!is_playing) {
      startPlayTime = std::chrono::steady_clock::now();
      is_playing = true;
    }*/

    if (is_playing) {
      std::chrono::steady_clock::time_point currentTime =
          std::chrono::steady_clock::now();
      timeSinceStart =
          std::chrono::duration<double>(currentTime - startPlayTime).count();

      // Update timeline time
      timeline->setCurrentTime(timeSinceStart);

      // Loop playback if we reach the end
      double totalDuration = timeline->getTotalDuration();
      if (totalDuration > 0 && timeSinceStart >= totalDuration) {
        startPlayTime = std::chrono::steady_clock::now();
        timeSinceStart = 0.0;
        timeline->setCurrentTime(0.0);
      }
    }

    // Render the timeline composite at current time
    // If timeline is empty, show the currently selected asset
    const Image *current_image = nullptr;
    Image *timeline_image = nullptr;

    trackShader->use();
    trackShader->setFloat("duration", timeline->getTotalDuration());
    trackShader->setFloat("timeSinceStart", timeSinceStart);
    //std::cout << timeSinceStart << std::endl;

    if (timeline->getTrackCount() > 0 && timeline->getTotalDuration() > 0) {
      // Render timeline composite
      // timeline_image = timeline->renderFrameAt(timeSinceStart,
      // image.getWidth(),
      // image.getHeight());
      // current_image = timeline_image;
      const std::vector<Track *> &tracks = timeline->getTracks();

      for (int i = 0; i < tracks.size(); i++) {
        const Track *track = tracks[i];

        if (!track->isVisible()) {
          trackTextures[i]->copyToGPU(blank);
          continue;
        }

        // Get the active entry at this time
        const TimelineEntry *entry = track->getEntryAt(timeSinceStart);
        if (!entry) {
          // Uncomment for verbose debugging:
          // std::cout << "Track " << i << " (" << track->getName() << ") has no
          // entry at time " << time << "s" << std::endl;
          trackTextures[i]->copyToGPU(blank);
          continue; // No entry active on this track at this time
        }

        // Uncomment for debugging:
        // std::cout << "Rendering track " << i << " (" << track->getName() <<
        // ") at time " << time << "s" << std::endl;

        // Get the frame from the entry
        const Image &layerImage = entry->getFrameAt(timeSinceStart);

        //(*result) = layerImage;
        // return result;

        // Composite this layer onto the result
        trackTextures[i]->copyToGPU(layerImage);
      }

    } else {
      // No timeline content, show selected asset
      if (assetSelected >= 0 && assetSelected < assets.size()) {
        current_image = &(assets[assetSelected]->getFrame(timeSinceStart));
      } else {
        // Fallback to first asset if selection invalid
        current_image = &(assets[0]->getFrame(timeSinceStart));
      }
    }
    

    // videoTexture.copyToGPU(*current_image);
    // trackPanel.update(*current_image);

    // Clean up timeline rendered image
    if (timeline_image) {
      delete timeline_image;
    }


    
    // -------------------------------------
    // Render Graphics - NEW LAYOUT
    // -------------------------------------
    {
      Color bgColor = themeManager->getColor(ColorRole::WINDOW_BACKGROUND);
      glClearColor(bgColor.red() / 255.0f, bgColor.green() / 255.0f,
                   bgColor.blue() / 255.0f, bgColor.alpha() / 255.0f);
      glClear(GL_COLOR_BUFFER_BIT);

      // Draw viewport (red section)
      video->draw();

      // Draw asset thumbnail buttons (first N buttons are asset thumbnails)
      for (int i = 0; i < buttons.size(); i++) {
        // Set selected state for asset thumbnail buttons
        if (i < assets.size()) {
          buttons[i]->setSelected(i == assetSelected);
        }
        buttons[i]->draw();
      }

      // Draw section labels
      for (int i = 0; i < labels.size(); i++) {
        labels[i]->draw();
      }

      // Draw track panel background (green section)
      // trackPanel.draw();

      // Draw track visualization on top
      if (trackVisualization) {
        trackVisualization->draw(trackSelected, entrySelected,
                                 timeline->getCurrentTime());
      }
      
      // Draw asset actions panel (yellow section)
      if (assetActionsPanel) {
        assetActionsPanel->draw();
      }

      // Draw asset actions panel (yellow section)
      if (filterPanel) {
        filterPanel->draw();
      }

      // Draw track actions panel (fuschia section)
      if (trackActionsPanel) {
        trackActionsPanel->draw();
      }

      // Draw export menu (right side)
      if (exportMenuView) {
        exportMenuView->draw();
      }

      if (customThemePanel) {
        customThemePanel->draw();
      }
    }

    window->swapBuffers();
    glfwPollEvents();
  }

  // Clean up labels (assets cleaned up in destructor)
  for (int i = 0; i < labels.size(); i++) {
    delete labels[i];
  }

  return 0;
}

// keyboard shortcuts
void Application::onKeyPress(int key, int scancode, int action, int mods) {
  if (action != GLFW_PRESS && action != GLFW_REPEAT) { return; }

  // Handle deletion for RGB inputs (backspace)
  if (customThemePanel && customThemePanel->isVisible()) {
      customThemePanel->onKeyPress(key);
      if (key == 259) return;
  }

  if (action != GLFW_PRESS) return;

  std::cout << "[onKeyPress] key = " << key << std::endl;

  if (key == 78) {
    std::cout << "[newTrack]" << std::endl;
    createNewTrack();
    return;
  }
  else if (key == 259) {
    std::cout << "[removeAsset]" << std::endl;
    removeAssetFromSelectedTrack();
    return;
  } 
  else if (key == 257) {
    std::cout << "[addAsset] key" << std::endl;
    addSelectedAssetToSelectedTrack();
    return;
  }
  else if (key == 32) {
    std::cout << "[pause/play] key" << std::endl;
    togglePlayPause();
    return;
  } else if (key == 263) { // left
    std::cout << "[skipBackward]" << std::endl;
    skipBackward();
  } else if (key == 262) { // left
    std::cout << "[skipForward]" << std::endl;
    skipForward();
  }
  else if (key == 79){ // O
    std::cout << "[jumpToStart]" << std::endl;
    jumpToStart();
  }
  else if (key == 80){ // P
    std::cout << "[jumpToEnd]" << std::endl;
    jumpToEnd();
  }
  else if (key == 91){
    std::cout << "[previousTrack]" << std::endl;
    previousTrack();
  }
  else if (key == 93){
    std::cout << "[nextTrack]" << std::endl;
    nextTrack();
  }
  else {
    std::cout << "No shortcut found" << std::endl;
    return;
  }
}

void Application::previousTrack() {
    std::cout << "Previous Track" << std::endl;
    if (timeline->getTrackCount() == 0) {
        std::cerr << "No tracks available" << std::endl;
        return;
    }

    if (this->trackSelected > 0) {
        this->trackSelected--;
    } else {
        this->trackSelected = timeline->getTrackCount() - 1;
    }
    this->entrySelected = -1;
    std::cout << "Selected track " << this->trackSelected << std::endl;
}


void Application::nextTrack() {
    std::cout << "Next Track" << std::endl;
    if (timeline->getTrackCount() == 0) {
        std::cerr << "No tracks available" << std::endl;
        return;
    }

    if (this->trackSelected < timeline->getTrackCount() - 1) {
        this->trackSelected++;
    } else {
        this->trackSelected = 0;
    }
    this->entrySelected = -1;
    std::cout << "Selected track " << this->trackSelected << std::endl;
}

void Application::jumpToStart() {
  timeline->setCurrentTime(0.0);
}
 
// Pipe character input to custom theme panel
void Application::onChar(unsigned int codepoint) {
    if (customThemePanel && customThemePanel->isVisible()) {
        customThemePanel->onChar(static_cast<char>(codepoint));
    }
}

void Application::jumpToEnd() {
  timeline->setCurrentTime(timeline->getTotalDuration());
}

void Application::createNewTrack() {
  std::cout << "New Track action" << std::endl;

  // Create a new track
  size_t trackIndex = timeline->addTrack();

  // Switch to the new track
  trackSelected = trackIndex;
  entrySelected = -1;

  std::cout << "Created track " << trackIndex << ", now using track "
            << trackSelected << std::endl;

  this->trackTextures.push_back(new Texture(blank));
  this->video->setTextures(trackTextures);
  this->updateFilters();
}

void Application::togglePlayPause() {
  this->is_playing = !this->is_playing;
  if (this->is_playing) {
    startPlayTime = std::chrono::steady_clock::now();
  }
}

void Application::skipForward() {
  double step = 1.0 / frame_rate;
  double current = timeline->getCurrentTime();
  double maxTime = timeline->getTotalDuration();

  if (maxTime <= 0.0) {
    if (assetSelected >= 0 && assetSelected < (int)assets.size()) {
      maxTime = assets[assetSelected]->getDuration();
    }
  }
  double newTime = current + step;

  if (maxTime > 0.0 && newTime > maxTime) {
    newTime = maxTime;
  }

  timeline->setCurrentTime(newTime);
  std::cout << "[skipForward] time = " << newTime << "s, max = " << maxTime
            << "s\n";
}

void Application::skipBackward() {
  double step = 1.0 / frame_rate; // ~one frame
  double current = timeline->getCurrentTime();

  double newTime = current - step;
  if (newTime < 0.0) {
    newTime = 0.0;
  }

  timeline->setCurrentTime(newTime);
  std::cout << "[skipBackward] time = " << newTime << "s" << std::endl;
}

void Application::addSelectedAssetToSelectedTrack() {
  std::cout << "Add to Track clicked" << std::endl;

  if (assetSelected < 0 || assetSelected >= assets.size()) {
    std::cerr << "No asset selected" << std::endl;
    return;
  }

  if (trackSelected < 0 || trackSelected >= timeline->getTrackCount()) {
    std::cerr << "No valid track selected" << std::endl;
    return;
  }

  // Get selected asset
  IAsset *asset = assets[assetSelected];

  // Get the selected track to calculate start time
  Track *track = timeline->getTrack(trackSelected);
  double startTime = track->getTotalDuration(); // Add at end of this track

  // Get duration from asset
  double duration = asset->getDuration();

  // Create timeline entry
  TimelineEntry entry(asset, startTime, duration);

  // Add to selected track
  bool success = timeline->addEntryToTrack(trackSelected, entry);

  if (success) {
    std::cout << "Added asset " << assetSelected << " to track "
              << trackSelected << " at time " << startTime
              << "s (duration: " << duration << "s)" << std::endl;
  } else {
    std::cerr << "Failed to add asset to track (may overlap)" << std::endl;
  }
}

void Application::removeAssetFromSelectedTrack() {
  std::cout << "Remove from Track clicked" << std::endl;

  if (entrySelected < 0) {
    std::cerr << "No timeline entry selected" << std::endl;
    return;
  }

  if (trackSelected < 0 || trackSelected >= timeline->getTrackCount()) {
    std::cerr << "No valid track selected" << std::endl;
    return;
  }

  Track *track = timeline->getTrack(trackSelected);
  if (entrySelected >= track->getEntryCount()) {
    std::cerr << "Invalid entry index" << std::endl;
    return;
  }

  bool success = track->removeEntry(entrySelected);
  if (success) {
    std::cout << "Removed entry " << entrySelected << " from track "
              << trackSelected << std::endl;
    entrySelected = -1; // Clear selection
  } else {
    std::cerr << "Failed to remove entry" << std::endl;
  } 
}

void Application::onMouseMove(float x, float y) {
  // Handle entry resizing
  if (isResizingEntry && trackVisualization) {
    Track *track = timeline->getTrack(trackSelected);
    if (track && entrySelected >= 0 && entrySelected < track->getEntryCount()) {
      const TimelineEntry &entry = track->getEntries()[entrySelected];

      // Calculate new duration based on mouse position
      double clickTime = trackVisualization->getTimeAtPosition(x);
      double newDuration = clickTime - entry.getStartTime();

      // Update entry duration
      bool success = track->updateEntryDuration(entrySelected, newDuration);
      if (success) {
        resizeStartDuration = newDuration;
      }
    }
  }

  // Handle entry dragging
  if (isDraggingEntry && trackVisualization) {
    // Calculate time offset based on mouse movement
    double deltaX = x - dragStartX;
    double timeOffset =
        trackVisualization->getTimeAtPosition(x + 0.001f) -
        trackVisualization->getTimeAtPosition(dragStartX + 0.001f);

    double newStartTime = dragStartTime + timeOffset;

    // Update entry position
    Track *track = timeline->getTrack(trackSelected);
    if (track && entrySelected >= 0 && entrySelected < track->getEntryCount()) {
      bool success = track->updateEntryStartTime(entrySelected, newStartTime);
      if (success) {
        // Update drag start for next frame
        dragStartX = x;
        dragStartTime = newStartTime;
      }
      // If failed (would overlap), just don't update
    }
  }

  // Handle asset thumbnail buttons
  for (int i = 0; i < buttons.size(); i++) {
    Button *button = buttons[i];
    if (button->contains(x, y)) {
      button->setHighlighted(true);
    } else {
      button->setHighlighted(false);
    }
  }

  // Handle asset actions panel buttons
  if (assetActionsPanel) {
    for (Button *btn : assetActionsPanel->getButtons()) {
      if (btn->contains(x, y)) {
        btn->setHighlighted(true);
      } else {
        btn->setHighlighted(false);
      }
    }
  }

  // Handle asset actions panel buttons
  if (filterPanel) {
    for (Button *btn : filterPanel->getButtons()) {
      if (btn->contains(x, y)) {
        btn->setHighlighted(true);
      } else {
        btn->setHighlighted(false);
      }
    }
  }

  // Handle track actions panel buttons
  if (trackActionsPanel) {
    for (Button *btn : trackActionsPanel->getButtons()) {
      if (btn->contains(x, y)) {
        btn->setHighlighted(true);
      } else {
        btn->setHighlighted(false);
      }
    }
  }

  // Handle export menu mouse move
  if (exportMenuController) {
    exportMenuController->onMouseMove(x, y);
  }
}

void Application::onMouseClick(int button, int action, int mods) {
  if (button != GLFW_MOUSE_BUTTON_LEFT) {
    return;
  }

  // Get mouse position from window
  double xpos, ypos;
  glfwGetCursorPos(window->getWindow(), &xpos, &ypos);

  int width, height;
  glfwGetWindowSize(window->getWindow(), &width, &height);

  float x = xpos / width;
  float y = ypos / height;

  // Handle mouse release - stop dragging/resizing
  if (action == GLFW_RELEASE) {
    if (isDraggingEntry) {
      isDraggingEntry = false;
      std::cout << "Finished dragging entry" << std::endl;
    }
    if (isResizingEntry) {
      isResizingEntry = false;
      std::cout << "Finished resizing entry" << std::endl;
    }
  }

  // Pipe click actions to the custom theme panel
  if (customThemePanel && customThemePanel->isVisible()) {
      if (action == GLFW_PRESS) {
          customThemePanel->onMouseClick(x, y);
      }
      return;
  }

  // Handle track visualization clicks for track/entry selection, dragging, and
  // resizing
  if (action == GLFW_PRESS && trackVisualization) {
    int clickedTrack, clickedEntry;

    // Check if clicking near right edge of entry (resize handle)
    if (trackVisualization->isNearEntryRightEdge(x, y, clickedTrack,
                                                 clickedEntry)) {
      trackSelected = clickedTrack;
      entrySelected = clickedEntry;

      // Start resizing this entry
      Track *track = timeline->getTrack(trackSelected);
      if (track && entrySelected >= 0 &&
          entrySelected < track->getEntryCount()) {
        const TimelineEntry &entry = track->getEntries()[entrySelected];
        resizeStartDuration = entry.getDuration();
        isResizingEntry = true;
        std::cout << "Started resizing entry " << clickedEntry << " on track "
                  << clickedTrack << std::endl;
      }
      return; // Don't process other clicks
    }

    // Otherwise check if clicking on entry body (drag handle)
    if (trackVisualization->getEntryAtPosition(x, y, clickedTrack,
                                               clickedEntry)) {
      // Clicked on an entry
      trackSelected = clickedTrack;
      entrySelected = clickedEntry;

      // Start dragging this entry
      Track *track = timeline->getTrack(trackSelected);
      if (track && entrySelected >= 0 &&
          entrySelected < track->getEntryCount()) {
        const TimelineEntry &entry = track->getEntries()[entrySelected];
        dragStartTime = entry.getStartTime();
        dragStartX = x;
        isDraggingEntry = true;
        std::cout << "Started dragging entry " << clickedEntry << " on track "
                  << clickedTrack << std::endl;
      }
      return; // Don't process other clicks
    }

    // Check if clicked on a track (but not on an entry)
    int clickedTrack2 = trackVisualization->getTrackAtPosition(x, y);
    if (clickedTrack2 >= 0) {
      trackSelected = clickedTrack2;
      entrySelected = -1;      // Deselect entry
      isDraggingEntry = false; // Cancel any drag
      isResizingEntry = false; // Cancel any resize
      std::cout << "Selected track " << clickedTrack2 << std::endl;
      return; // Don't process other clicks
    }
  }

  // Handle asset thumbnail buttons
  for (int i = 0; i < buttons.size(); i++) {
    Button *b = buttons[i];
    if (action == GLFW_PRESS) {
      if (b->isHighlighted()) {
        b->setClicked(true);
        b->onClick();
      }
    }
    if (action == GLFW_RELEASE) {
      b->setClicked(false);
    }
  }

  // Handle asset actions panel buttons
  if (assetActionsPanel) {
    for (Button *btn : assetActionsPanel->getButtons()) {
      if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        if (btn->isHighlighted()) {
          btn->setClicked(true);
          btn->onClick();
        }
      }
      if (action == GLFW_RELEASE) {
        btn->setClicked(false);
      }
    }
  }

  // Handle asset actions panel buttons
  if (filterPanel) {
    for (Button *btn : filterPanel->getButtons()) {
      if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        if (btn->isHighlighted()) {
          btn->setClicked(true);
          btn->onClick();
        }
      }
      if (action == GLFW_RELEASE) {
        btn->setClicked(false);
      }
    }
  }

  // Handle track actions panel buttons
  if (trackActionsPanel) {
    for (Button *btn : trackActionsPanel->getButtons()) {
      if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        if (btn->isHighlighted()) {
          btn->setClicked(true);
          btn->onClick();
        }
      }
      if (action == GLFW_RELEASE) {
        btn->setClicked(false);
      }
    }
  }

  // Handle export menu mouse click
  if (exportMenuController) {
    exportMenuController->onMouseClick(button, action, mods);
  }
}
} // namespace csci3081