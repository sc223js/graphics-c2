#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <functional>

#include "../third_party/fontstash/include/fontstash.h"
#include "../vmlib/vec4.hpp"
#include "../vmlib/mat44.hpp"

struct UIVertex {
    float x, y;
    float r, g, b, a;
};

struct Rect {
    float x;
    float y;
    float width;
    float height;

    // hit test: is point in rectangle??
    bool contains(float pointX, float pointY) const {
        if (pointX < x) return false;
        if (pointX > x + width) return false;
        if (pointY < y) return false;
        if (pointY > y + height) return false;
        return true;
    }
};

class UIManager {
public:
// GL parts and state
    GLuint prog;
    GLuint vao;
    GLuint vbo;
    float width;
    float height;
    float mouseX;
    float mouseY;
    bool mouseDown;
    bool mouseClick;
    bool mouseRelease;
    FONScontext* fs;
    int font;

    UIManager() {
        prog = 0;
        vao = 0;
        vbo = 0;
        width = 1280.f;
        height = 720.f;
        mouseX = 0;
        mouseY = 0;
        mouseDown = false;
        mouseClick = false;
        mouseRelease = false;
        fs = nullptr;
        font = -1;
    }

    // shaders and buffers
    void initialise(GLuint shader) {
        prog = shader;
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);
        glGenBuffers(1, &vbo);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(UIVertex), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(UIVertex), (void*)(2 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glBindVertexArray(0);
    }

    void beginFrame() {
        glUseProgram(prog);
        Mat44f p = make_orthographic_projection(0.0f, width, height, 0.0f, -1.0f, 1.0f);
        glUniformMatrix4fv(glGetUniformLocation(prog, "projection"), 1, GL_TRUE, p.v);
    }

    // draw the rectangle
    void drawRect(float x, float y, float width, float height, Vec4f column) {
        UIVertex v[6];
        v[0].x = x;     v[0].y = y;     v[0].r = column.x; v[0].g = column.y; v[0].b = column.z; v[0].a = column.w;
        v[1].x = x + width; v[1].y = y;     v[1].r = column.x; v[1].g = column.y; v[1].b = column.z; v[1].a = column.w;
        v[2].x = x + width; v[2].y = y + height; v[2].r = column.x; v[2].g = column.y; v[2].b = column.z; v[2].a = column.w;
        v[3].x = x;     v[3].y = y;     v[3].r = column.x; v[3].g = column.y; v[3].b = column.z; v[3].a = column.w;
        v[4].x = x + width; v[4].y = y + height; v[4].r = column.x; v[4].g = column.y; v[4].b = column.z; v[4].a = column.w;
        v[5].x = x;     v[5].y = y + height; v[5].r = column.x; v[5].g = column.y; v[5].b = column.z; v[5].a = column.w;

        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_DYNAMIC_DRAW);
        glDrawArrays(GL_TRIANGLES, 0, 6);
    }

    // use the same text writing method as in text.hpp
    void drawText(const std::string& txt, float x, float y, float size, Vec4f column) {
        if (!fs) return;
        fonsSetFont(fs, font);
        fonsSetSize(fs, size);
        unsigned int r = (unsigned int)(column.x * 255);
        unsigned int g = (unsigned int)(column.y * 255);
        unsigned int b = (unsigned int)(column.z * 255);
        unsigned int a = (unsigned int)(column.w * 255);
        unsigned int c = (a << 24) | (b << 16) | (g << 8) | r;
        fonsSetColor(fs, c);
        fonsDrawText(fs, x, y, txt.c_str(), nullptr);
    }

    // place the text in the middle of the box
    float measureText(const std::string& txt, float size) {
        if (!fs) return 0.f;
        fonsSetFont(fs, font);
        fonsSetSize(fs, size);
        return fonsTextBounds(fs, 0, 0, txt.c_str(), nullptr, nullptr);
    }
};

// base class
class Widget {
public:
    Rect bounds;
    bool visible;

    Widget() {
        bounds.x = 0;
        bounds.y = 0;
        bounds.width = 100;
        bounds.height = 40;
        visible = true;
    }
    virtual ~Widget() {}

    // will be different for each widget
    virtual void update(UIManager& ctx) = 0;
    virtual void render(UIManager& ctx) = 0;

    bool isMouseOver(UIManager& ctx) {
        return bounds.contains(ctx.mouseX, ctx.mouseY);
    }

    void setPosition(float x, float y) {
        bounds.x = x;
        bounds.y = y;
    }

    void setSize(float width, float height) {
        bounds.width = width;
        bounds.height = height;
    }
};

// button inherits from widget
class Button : public Widget {
public:
    std::string label;
    std::function<void()> onClick;
    int state;

    Vec4f normal;
    Vec4f hover;
    Vec4f pressed;
    Vec4f border;
    Vec4f text;

    // defining colours
    Button(const std::string& lbl) {
        label = lbl;
        onClick = nullptr;
        state = 0;
        normal = Vec4f{0.2f, 0.2f, 0.3f, 0.7f};
        hover = Vec4f{0.2f, 0.6f, 0.2f, 0.8f};
        pressed = Vec4f{0.15f, 0.15f, 0.25f, 0.9f};
        border = Vec4f{0.8f, 0.8f, 0.8f, 1.0f};
        text = Vec4f{1.f, 1.f, 1.f, 1.f};
    }

    // if the mouse is over the button or pressing the button
    void update(UIManager& ui) override {
        if (!visible) return;
        bool over = isMouseOver(ui);
        if (over) {
            if (ui.mouseDown) {
                state = 2;
            } else {
                if (state == 2 && onClick) onClick();
                state = 1;
            }
        } else {
            state = 0;
        }
    }

    // draw the button and text
    void render(UIManager& ui) override {
        if (!visible) return;

        Vec4f column = normal;
        if (state == 1) column = hover;
        if (state == 2) column = pressed;

        float b = 3.f;
        ui.drawRect(bounds.x, bounds.y, bounds.width, bounds.height, border);
        ui.drawRect(bounds.x + b, bounds.y + b, bounds.width - b * 2.f, bounds.height - b * 2.f, column);
        glBindVertexArray(0);

        float textWidth = ui.measureText(label, 20.f);
        float textX = bounds.x + (bounds.width - textWidth) / 2.f;
        float textY = bounds.y + bounds.height / 2.f + 7.f;
        ui.drawText(label, textX, textY, 20.f, text);
        ui.beginFrame();
    }
};