//
// Created by Ayaan on 2026-09-11.
//

#ifndef QTIPUIKIT_BUTTON_H
#define QTIPUIKIT_BUTTON_H
#include "QTipUIKit/UIObject.h"

#include "QTipUIKit/Internal/Helpers.h"

struct ButtonStyle {
    QTip::Color color = {20, 20, 20};
    QTip::Color hoverColor = {30, 30, 30};
    QTip::Color pressedColor = {40, 40, 40};
    QTip::Color disabledColor = {10, 10, 10};

    QTip::Font font;
    QTip::Color fontColor = QTip::Color::white;

    explicit ButtonStyle(const QTip::Font& font)
        : font(font) {}

    explicit ButtonStyle()
        : font(Detail::defaultFontPath(), 16) {}
};

enum class ButtonState {
    Normal,
    Hovered,
    Pressed,
    Disabled
};

class Button : public UIObject {
MODDABLE_DERIVED(Button, UIObject)

public:
    Button(float x, float y, float width, float height, std::string_view text, const ButtonStyle& style);
    Button(QTip::Rect rect, std::string_view text, const ButtonStyle& style);

    bool handleEvent(const QTip::Event& event) override;

    void setText(std::string text);
    [[nodiscard]] const std::string& text() const;

    [[nodiscard]] QTip::Point minimumSize() const override;
    [[nodiscard]] QTip::Point preferredSize() const override;

    void resize(QTip::Point size) override;
    void reposition(QTip::Point position) override;
    void setRect(QTip::Rect rect) override;
    [[nodiscard]] const QTip::Rect& rect() override;

    void setOnClick(std::function<void()> callback);

    void disable();
    void enable();
    void setDisabled(bool disabled);
    [[nodiscard]] bool isDisabled() const;

private:
    ButtonStyle _style;
    ButtonState _state = ButtonState::Normal;
    std::string _text;
    std::function<void()> _onClick;

    bool _disabled = false;
    
protected:
    void renderImpl(QTip::Window& window) override;
};

#endif //QTIPUIKIT_BUTTON_H
