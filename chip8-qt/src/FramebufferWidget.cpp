#include "FramebufferWidget.h"
#include "EmulatorController.h"

#include <QImage>
#include <QPainter>
#include <QPaintEvent>

#include <algorithm>

ThemeColors colorsFor(ColorTheme theme)
{
    switch (theme)
    {
    case ColorTheme::Matrix:
        return {qRgb(74, 222, 128), qRgb(6, 26, 20)};

    case ColorTheme::Amber:
        return {qRgb(255, 180, 84), qRgb(32, 21, 6)};

    case ColorTheme::Ocean:
        return {qRgb(103, 232, 249), qRgb(9, 26, 48)};

    case ColorTheme::Midnight:
    default:
        return {qRgb(229, 231, 235), qRgb(17, 24, 39)};
    }
}

static int translateKey(int key)
{
    switch (key)
    {
    case Qt::Key_1: return 0x1;
    case Qt::Key_2: return 0x2;
    case Qt::Key_3: return 0x3;
    case Qt::Key_4: return 0xC;

    case Qt::Key_Q: return 0x4;
    case Qt::Key_W: return 0x5;
    case Qt::Key_E: return 0x6;
    case Qt::Key_R: return 0xD;

    case Qt::Key_A: return 0x7;
    case Qt::Key_S: return 0x8;
    case Qt::Key_D: return 0x9;
    case Qt::Key_F: return 0xE;

    case Qt::Key_Z: return 0xA;
    case Qt::Key_X: return 0x0;
    case Qt::Key_C: return 0xB;
    case Qt::Key_V: return 0xF;

    default: return -1;
    }
}

FramebufferWidget::FramebufferWidget(
    const EmulatorController* controller,
    QWidget* parent
    ) : QWidget(parent), m_controller(controller)
{
    setMinimumSize(320,160);
    setFocusPolicy(Qt::StrongFocus);
}

QSize FramebufferWidget::sizeHint() const
{
    return QSize(640, 320);
}

void FramebufferWidget::paintEvent(QPaintEvent* event)
{
    const ThemeColors colors = colorsFor(m_theme);
    const CHIP8& chip8 = m_controller->state();

    QImage image(
        DISPLAY_WIDTH,
        DISPLAY_HEIGHT,
        QImage::Format_RGB32
        );

    for (int y = 0; y < DISPLAY_HEIGHT; ++y)
    {
        for (int x = 0; x < DISPLAY_WIDTH; ++x)
        {
            const bool active =
                chip8.display[y * DISPLAY_WIDTH + x] != 0;

            image.setPixel(
                x,
                y,
                active ? colors.foreground : colors.background
                );
        }
    }

    QPainter painter(this);

    painter.fillRect(rect(), QColor::fromRgb(colors.background));

    const double scale = std::min(
        static_cast<double>(width()) / DISPLAY_WIDTH,
        static_cast<double>(height()) / DISPLAY_HEIGHT
    );

    const double displayWidth = DISPLAY_WIDTH * scale;
    const double displayHeight = DISPLAY_HEIGHT * scale;

    const QRectF target(
        (width() - displayWidth) / 2.0,
        (height() - displayHeight) / 2.0,
        displayWidth,
        displayHeight
        );

    painter.setRenderHint(
        QPainter::SmoothPixmapTransform,
        false
        );

    painter.drawImage(target, image);
}

void FramebufferWidget::keyPressEvent(QKeyEvent* event)
{
    const int key = translateKey(event->key());

    if (key < 0)
    {
        QWidget::keyPressEvent(event);
        return;
    }

    if (!event->isAutoRepeat() && !m_pressed[key])
    {
        m_pressed[key] = true;
        emit keyChanged(key, true);
    }

    event->accept();
}

void FramebufferWidget::keyReleaseEvent(QKeyEvent* event)
{
    const int key = translateKey(event->key());

    if (key < 0)
    {
        QWidget::keyReleaseEvent(event);
        return;
    }

    if (!event->isAutoRepeat() && m_pressed[key])
    {
        m_pressed[key] = false;
        emit keyChanged(key, false);
    }

    event->accept();
}

void FramebufferWidget::focusOutEvent(QFocusEvent* event)
{
    for (int key = 0; key < 16; ++key)
    {
        if (m_pressed[key])
        {
            m_pressed[key] = false;
            emit keyChanged(key, false);
        }
    }

    QWidget::focusOutEvent(event);
}

void FramebufferWidget::setColorTheme(ColorTheme theme)
{
    if (m_theme == theme)
        return;

    m_theme = theme;
    update();
}