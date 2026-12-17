#ifndef EMULATORCONTROLLER_H
#define EMULATORCONTROLLER_H

#include <QObject>
#include <QString>
#include <QTimer>
#include <QElapsedTimer>

#include "handlers.h"

class EmulatorController : public QObject
{
    Q_OBJECT

public:
    explicit EmulatorController(QObject* parent = nullptr);

    bool loadRom(const QString& path);

    void run();
    void pause();
    void step();
    void reset();

    void setKey(int key, bool pressed);

    bool isRunning() const;
    bool hasRom() const;
    bool canExecute() const;
    const CHIP8& state() const;
    const QString& romPath() const;

    void setCpuFrequency(int hz);

signals:
    void romLoaded();
    void machineStateChanged();
    void executionError(const QString& message);
    void runningChanged(bool running);

private:
    void onTick();

    QTimer m_tickTimer;
    QElapsedTimer m_elapsedTimer;

    double m_cpuBudget = 0.0;
    double m_timerBudget = 0.0;

    int m_cpuFrequency = 600;

    bool m_running = false;
    bool m_failed = false;

    CHIP8 m_chip8{};
    QString m_romPath;
};

#endif