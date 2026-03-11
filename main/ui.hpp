#pragma once

#include <glad/glad.h>
#include "../third_party/fontstash/include/fontstash.h"
#include "text.hpp"
#include "button.hpp"

extern UIManager* g_ui;

// ui initialization
void init_ui(
    textRenderer& renderer,
    FONScontext*& fs,
    int& fontNormal,
    UIManager& ui,
    GLuint fontProgId,
    GLuint uiProgId,
    int width,
    int height
);

// ui rendering
void render_ui(
    FONScontext* fs,
    int fontNormal,
    UIManager& ui,
    Button& launchButton,
    Button& resetButton,
    float fbwidth,
    float fbheight,
    float altitude
);
