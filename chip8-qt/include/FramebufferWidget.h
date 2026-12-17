#ifndef FRAMEBUFFERWIDGET_H
#define FRAMEBUFFERWIDGET_H

#include <QWidget>
#include <QFocusEvent>
#include <QKeyEvent>
#include <array>

class EmulatorController;

enum class ColorTheme
{
    Midnight,
    Matrix,
    Amber,
    Ocean
};

struct ThemeColors
{
    QRgb foreground;
    QRgb background;
};

class FramebufferWidget : public QWidget
{
    Q_OBJECT
public:
    explicit FramebufferWidget(
        const EmulatorController* controller,
        QWidget* parent = nullptr
        );

    QSize sizeHint() const override;

    void setColorTheme(ColorTheme theme);

signals:
    void keyChanged(int key, bool pressed);

protected:
    void paintEvent(QPaintEvent* event) override;

    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;

private:
    const EmulatorController* m_controller;
    std::array<bool, 16> m_pressed{};
    ColorTheme m_theme = ColorTheme::Midnight;
};

#endif