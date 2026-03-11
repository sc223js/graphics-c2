#include "ui.hpp"
#include <string>

UIManager* g_ui = nullptr;

void init_ui(
    textRenderer& renderer,
    FONScontext*& fs,
    int& fontNormal,
    UIManager& ui,
    GLuint fontProgId,
    GLuint uiProgId,
    int width,
    int height
) {
    // initialize text renderer
    renderer.shaderProgram = fontProgId;
    renderer.screenWidth = static_cast<float>(width);
    renderer.screenHeight = static_cast<float>(height);
    renderer.initialise();

    // initialize fontstash
    FONSparams params{};
    params.width = 512;
    params.height = 512;
    params.flags = FONS_ZERO_TOPLEFT;
    params.userPtr = &renderer;
    params.renderCreate = &createText;
    params.renderDraw = &drawText;
    params.renderUpdate = &updateText;
    params.renderDelete = &deleteText;

    fs = fonsCreateInternal(&params);
    fontNormal = fonsAddFont(fs, "sans", "assets/cw2/DroidSansMonoDotted.ttf");

    // initialize ui context
    ui.initialise(uiProgId);
    ui.fs = fs;
    ui.font = fontNormal;
    ui.width = static_cast<float>(width);
    ui.height = static_cast<float>(height);
    g_ui = &ui;
}

void render_ui(
    FONScontext* fs,
    int fontNormal,
    UIManager& ui,
    Button& launchButton,
    Button& resetButton,
    float fbwidth,
    float fbheight,
    float altitude
) {
    // draw altitude text
    fonsSetSize(fs, 24.0f);
    fonsSetFont(fs, fontNormal);
    fonsSetColor(fs, 0xff0000ff);

    std::string altitudeText = "Altitude: " + std::to_string(int(altitude)) + " m";
    fonsDrawText(fs, 20.0f, 20.0f, altitudeText.c_str(), nullptr);

    // update button positions
    float spacing = 20.f;
    float totalWidth = launchButton.bounds.width + spacing + resetButton.bounds.width;
    float buttonY = fbheight - launchButton.bounds.height - 20.f;
    launchButton.setPosition((fbwidth - totalWidth) / 2.f, buttonY);
    resetButton.setPosition((fbwidth - totalWidth) / 2.f + launchButton.bounds.width + spacing, buttonY);

    // render buttons
    ui.beginFrame();
    launchButton.update(ui);
    resetButton.update(ui);
    launchButton.render(ui);
    resetButton.render(ui);
}
