#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QAction;
class QToolBar;
class EmulatorController;
class QSoundEffect;

class QMenu;
class FramebufferWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);

private slots:
    void openRom();
    void onRomLoaded();
    void updateMachineStatus();
    void showExecutionError(const QString& message);
    void updateExecutionActions(bool running);

private:
    void setupActions();
    void setupMenus();
    void setupToolbar();
    void setupCentralWidget();
    void setupConnections();
    void setupAudio();
    void updateAudio();

    void setupCpuSpeedControl();

    void setupRegisterDock();
    void setupMemoryDock();

    void setupDisplayThemes();

    QAction* openRomAction = nullptr;
    QAction* runAction = nullptr;
    QAction* pauseAction = nullptr;
    QAction* stepAction = nullptr;
    QAction* resetAction = nullptr;
    QAction* exitAction = nullptr;

    QToolBar* m_toolbar = nullptr;
    QSoundEffect* m_buzzer = nullptr;

    EmulatorController* m_controller = nullptr;

    QMenu* m_viewMenu = nullptr;
    FramebufferWidget* m_display = nullptr;
};

#endif