#include "EmulatorController.h"

#include <QByteArray>
#include <algorithm>

EmulatorController::EmulatorController(QObject* parent)
    : QObject(parent)
{
    chip8_init(&m_chip8);

    m_tickTimer.setInterval(16);
    m_tickTimer.setTimerType(Qt::PreciseTimer);

    connect(&m_tickTimer, &QTimer::timeout,
            this, &EmulatorController::onTick);
}

const CHIP8& EmulatorController::state() const
{
    return m_chip8;
}

bool EmulatorController::loadRom(const QString& path)
{
    CHIP8 newMachine{};
    chip8_init(&newMachine);

    QByteArray pathBytes = path.toLocal8Bit();

    if (!chip8_load_rom(&newMachine, pathBytes.constData()))
    {
        return false;
    }

    pause();
    m_failed = false;

    m_chip8 = newMachine;
    m_romPath = path;

    emit romLoaded();
    emit machineStateChanged();

    return true;
}

void EmulatorController::step()
{
    if (!canExecute() || m_running)
    {
        return;
    }

    uint16_t previousPC = m_chip8.pc;

    CHIP8_STATUS status = chip8_step(&m_chip8);

    if (status == CHIP8_OK)
    {
        emit machineStateChanged();
        return;
    }

    if (status == CHIP8_WAITING_FOR_KEY)
    {
        emit machineStateChanged();
        return;
    }

    QString pcHex = QString("%1")
                        .arg(previousPC, 4, 16, QChar('0'))
                        .toUpper();

    m_failed = true;
    emit executionError(
        QString("CHIP-8 execution error %1 at PC 0x%2")
            .arg(static_cast<int>(status))
            .arg(pcHex)
        );
}

bool EmulatorController::isRunning() const
{
    return m_running;
}

bool EmulatorController::hasRom() const
{
    return !m_romPath.isEmpty();
}

bool EmulatorController::canExecute() const
{
    return hasRom() && !m_failed;
}

const QString& EmulatorController::romPath() const
{
    return m_romPath;
}

void EmulatorController::run()
{
    if (!canExecute() || m_running)
        return;

    m_cpuBudget = 0.0;
    m_timerBudget = 0.0;

    m_elapsedTimer.start();
    m_running = true;
    m_tickTimer.start();

    emit runningChanged(true);
}

void EmulatorController::pause()
{
    if (!m_running)
        return;

    m_tickTimer.stop();
    m_running = false;

    m_cpuBudget = 0.0;
    m_timerBudget = 0.0;

    emit runningChanged(false);
}

void EmulatorController::reset()
{
    if (!hasRom())
        return;

    const QString path = m_romPath;

    loadRom(path);
}

void EmulatorController::onTick()
{
    if (!m_running)
        return;

    const qint64 elapsedMs =
        std::min<qint64>(m_elapsedTimer.restart(), 100);

    m_cpuBudget += elapsedMs * m_cpuFrequency / 1000.0;
    m_timerBudget += elapsedMs * 60.0 / 1000.0;

    while (m_timerBudget >= 1.0)
    {
        chip8_tick_timers(&m_chip8);
        m_timerBudget -= 1.0;
    }

    while (m_cpuBudget >= 1.0)
    {
        m_cpuBudget -= 1.0;

        const uint16_t previousPC = m_chip8.pc;
        const CHIP8_STATUS status = chip8_step(&m_chip8);

        if (status == CHIP8_OK)
        {
            continue;
        }

        if (status == CHIP8_WAITING_FOR_KEY)
        {
            m_cpuBudget = 0.0;
            break;
        }

        m_failed = true;
        pause();

        const QString pcHex =
            QString("%1")
                .arg(previousPC, 4, 16, QChar('0'))
                .toUpper();

        emit executionError(
            QString("CHIP-8 error %1 at PC 0x%2")
                .arg(static_cast<int>(status))
                .arg(pcHex)
            );

        return;
    }

    emit machineStateChanged();
}

void EmulatorController::setKey(int key, bool pressed)
{
    if (key < 0 || key >= KEYPAD_SIZE)
        return;

    chip8_set_key(
        &m_chip8,
        static_cast<uint8_t>(key),
        pressed
        );
}

void EmulatorController::setCpuFrequency(int hz)
{
    m_cpuFrequency = std::clamp(hz, 100, 1500);
}