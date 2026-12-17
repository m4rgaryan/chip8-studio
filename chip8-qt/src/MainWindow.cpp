#include "MainWindow.h"
#include "EmulatorController.h"
#include "FramebufferWidget.h"
#include "RegisterModel.h"
#include "MemoryModel.h"
#include <QMessageBox>

#include <QAction>
#include <QFileDialog>
#include <QFileInfo>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QStatusBar>
#include <QToolBar>
#include <QDockWidget>
#include <QTableView>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QSlider>
#include <QSoundEffect>
#include <QUrl>
#include <QActionGroup>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("CHIP-8 Studio");
    resize(1200, 800);

    m_controller = new EmulatorController(this);

    setupActions();
    setupConnections();
    setupMenus();
    setupToolbar();

    setupCpuSpeedControl();
    setupAudio();

    setupRegisterDock();
    setupMemoryDock();
    setupCentralWidget();
    setupDisplayThemes();

    statusBar()->showMessage("Ready - No ROM loaded");
}

void MainWindow::setupActions()
{
    openRomAction = new QAction("Open ROM...", this);
    runAction = new QAction("Run", this);
    pauseAction = new QAction("Pause", this);
    stepAction = new QAction("Step", this);
    resetAction = new QAction("Reset", this);
    exitAction = new QAction("Exit", this);

    openRomAction->setShortcut(QKeySequence::Open);

    runAction->setShortcut(QKeySequence(Qt::Key_F5));
    pauseAction->setShortcut(QKeySequence(Qt::Key_F6));
    stepAction->setShortcut(QKeySequence(Qt::Key_F10));

    runAction->setEnabled(false);
    pauseAction->setEnabled(false);
    stepAction->setEnabled(false);
    resetAction->setEnabled(false);
}

void MainWindow::setupConnections()
{
    connect(exitAction, &QAction::triggered,
            this, &QWidget::close);

    connect(openRomAction, &QAction::triggered, this, &MainWindow::openRom);

    connect(stepAction, &QAction::triggered, m_controller, &EmulatorController::step);

    connect(m_controller, &EmulatorController::romLoaded,
            this, &MainWindow::onRomLoaded);

    connect(m_controller, &EmulatorController::machineStateChanged,
            this, &MainWindow::updateMachineStatus);

    connect(m_controller, &EmulatorController::executionError,
            this, &MainWindow::showExecutionError);

    connect(runAction, &QAction::triggered,
            m_controller, &EmulatorController::run);

    connect(pauseAction, &QAction::triggered,
            m_controller, &EmulatorController::pause);

    connect(resetAction, &QAction::triggered,
            m_controller, &EmulatorController::reset);

    connect(m_controller, &EmulatorController::runningChanged,
            this, &MainWindow::updateExecutionActions);


}

void MainWindow::setupMenus()
{
    QMenu* fileMenu = menuBar()->addMenu("&File");

    fileMenu->addAction(openRomAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    QMenu* emulationMenu = menuBar()->addMenu("&Emulation");

    emulationMenu->addAction(runAction);
    emulationMenu->addAction(pauseAction);
    emulationMenu->addAction(stepAction);
    emulationMenu->addSeparator();
    emulationMenu->addAction(resetAction);

    m_viewMenu = menuBar()->addMenu("&View");
}

void MainWindow::setupToolbar()
{
    m_toolbar = addToolBar("Emulation");

    m_toolbar->setObjectName("EmulationToolbar");
    m_toolbar->setMovable(false);

    m_toolbar->addAction(openRomAction);
    m_toolbar->addSeparator();

    m_toolbar->addAction(runAction);
    m_toolbar->addAction(pauseAction);
    m_toolbar->addAction(stepAction);
    m_toolbar->addAction(resetAction);
}

void MainWindow::setupCentralWidget()
{
    m_display = new FramebufferWidget(m_controller, this);

    setCentralWidget(m_display);

    connect(
        m_controller,
        &EmulatorController::machineStateChanged,
        this,
        [this]() {
            m_display->update();
        }
        );

    connect(
        m_display,
        &FramebufferWidget::keyChanged,
        m_controller,
        &EmulatorController::setKey
        );
}

void MainWindow::openRom()
{
    const QString path = QFileDialog::getOpenFileName(
        this,
        "Open CHIP-8 ROM",
        QString(),
        "CHIP-8 ROMs (*.ch8 *.sc8);;All Files (*)"
        );

    if (path.isEmpty())
    {
        return;
    }

    if (!m_controller->loadRom(path))
    {
        QMessageBox::warning(
            this,
            "ROM Loading Failed",
            "Unable to load the selected ROM."
            );

        return;
    }

    const QString pcHex = QString("%1")
                              .arg(m_controller->state().pc, 4, 16, QChar('0'))
                              .toUpper();

    statusBar()->showMessage(
        QString("ROM loaded: %1 | PC: 0x%2")
            .arg(QFileInfo(path).fileName(), pcHex)
        );
}

void MainWindow::onRomLoaded()
{
    updateExecutionActions(false);
    updateMachineStatus();
    centralWidget()->setFocus();
}

void MainWindow::updateMachineStatus()
{
    const CHIP8& chip8 = m_controller->state();
    const QString pcHex = QString("%1")
                              .arg(m_controller->state().pc, 4, 16, QChar('0'))
                              .toUpper();

    statusBar()->showMessage(
        QString("ROM loaded: %1 | PC: 0x%2")
            .arg(QFileInfo(m_controller->romPath()).fileName(), pcHex)
        );
}

void MainWindow::showExecutionError(const QString& message)
{
    QMessageBox::critical(
        this,
        "CHIP-8 Execution Error",
        message
        );

    updateExecutionActions(m_controller->isRunning());
}

void MainWindow::updateExecutionActions(bool running)
{
    const bool executable = m_controller->canExecute();

    runAction->setEnabled(executable && !running);
    pauseAction->setEnabled(running);
    stepAction->setEnabled(executable && !running);
    resetAction->setEnabled(m_controller->hasRom());
}

void MainWindow::setupRegisterDock()
{
    QDockWidget* dock = new QDockWidget("Registers", this);

    dock->setObjectName("RegistersDock");

    QTableView* table = new QTableView(dock);

    RegisterModel* model = new RegisterModel(
        m_controller, table);

    table->setModel(model);

    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    table->setSelectionMode(QAbstractItemView::NoSelection);

    table->verticalHeader()->hide();
    table->horizontalHeader()->setStretchLastSection(true);
    table->setAlternatingRowColors(true);

    dock->setWidget(table);

    addDockWidget(Qt::RightDockWidgetArea, dock);

    connect(
        m_controller,
        &EmulatorController::machineStateChanged,
        model,
        &RegisterModel::refresh
        );
}

void MainWindow::setupMemoryDock()
{
    QDockWidget* dock = new QDockWidget("Memory", this);
    dock->setObjectName("MemoryDock");

    QTableView* table = new QTableView(dock);
    MemoryModel* model = new MemoryModel(
        m_controller, table);

    table->setModel(model);

    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    table->setSelectionMode(QAbstractItemView::NoSelection);

    table->verticalHeader()->hide();

    table->horizontalHeader()->setDefaultSectionSize(40);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

    table->setAlternatingRowColors(true);

    dock->setWidget(table);

    addDockWidget(Qt::BottomDockWidgetArea, dock);

    connect(
        m_controller,
        &EmulatorController::machineStateChanged,
        model,
        &MemoryModel::refresh
        );
}

void MainWindow::setupCpuSpeedControl()
{
    QLabel* label = new QLabel("CPU: 600 Hz", this);

    QSlider* slider = new QSlider(Qt::Horizontal, this);

    slider->setRange(2, 30);
    slider->setValue(12);
    slider->setFixedWidth(150);

    slider->setFocusPolicy(Qt::NoFocus);

    statusBar()->addPermanentWidget(label);
    statusBar()->addPermanentWidget(slider);

    connect(slider, &QSlider::valueChanged,
            this, [this, label](int value)
            {
                const int frequency = value * 50;

                m_controller->setCpuFrequency(frequency);

                label->setText(
                    QString("CPU: %1 Hz").arg(frequency)
                    );
            });
}

void MainWindow::setupAudio()
{
    m_buzzer = new QSoundEffect(this);

    m_buzzer->setSource(QUrl("qrc:/audio/beep.wav"));
    m_buzzer->setLoopCount(QSoundEffect::Infinite);
    m_buzzer->setVolume(0.25f);

    QLabel* volumeLabel = new QLabel("Volume: 25%", this);
    QSlider* volumeSlider = new QSlider(Qt::Horizontal, this);

    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(25);
    volumeSlider->setFixedWidth(120);
    volumeSlider->setFocusPolicy(Qt::NoFocus);

    statusBar()->addPermanentWidget(volumeLabel);
    statusBar()->addPermanentWidget(volumeSlider);

    connect(volumeSlider, &QSlider::valueChanged,
            this, [this, volumeLabel](int value)
            {
                m_buzzer->setVolume(value / 100.0f);

                volumeLabel->setText(
                    QString("Volume: %1%").arg(value)
                    );
            });
    connect(m_controller,
            &EmulatorController::machineStateChanged,
            this,
            &MainWindow::updateAudio);

    connect(m_controller,
            &EmulatorController::runningChanged,
            this,
            &MainWindow::updateAudio);
}

void MainWindow::updateAudio()
{
    const bool shouldPlay =
        m_controller->isRunning() &&
        m_controller->state().sound_timer > 0;

    if (shouldPlay && !m_buzzer->isPlaying())
    {
        m_buzzer->play();
    }
    else if (!shouldPlay && m_buzzer->isPlaying())
    {
        m_buzzer->stop();
    }
}

void MainWindow::setupDisplayThemes()
{
    QMenu* themeMenu = m_viewMenu->addMenu("Display Theme");

    QActionGroup* group = new QActionGroup(themeMenu);
    group->setExclusive(true);

    struct ThemeOption
    {
        const char* name;
        ColorTheme theme;
    };

    const ThemeOption themes[] = {
        {"Midnight", ColorTheme::Midnight},
        {"Matrix",   ColorTheme::Matrix},
        {"Amber",    ColorTheme::Amber},
        {"Ocean",    ColorTheme::Ocean}
    };

    for (const ThemeOption& option : themes)
    {
        QAction* action = themeMenu->addAction(option.name);

        action->setCheckable(true);
        action->setChecked(option.theme == ColorTheme::Midnight);
        action->setData(static_cast<int>(option.theme));

        group->addAction(action);
    }

    connect(group, &QActionGroup::triggered,
            m_display, [this](QAction* action)
            {
                const auto theme = static_cast<ColorTheme>(
                    action->data().toInt()
                    );

                m_display->setColorTheme(theme);
            });

}
