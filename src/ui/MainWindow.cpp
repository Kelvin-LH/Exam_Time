#include "MainWindow.h"
#include "MonitorWidget.h"
#include "SessionManagerWidget.h"
#include "TemplateManagerWidget.h"
#include "SettingsWidget.h"
#include "DatabaseManager.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStatusBar>
#include <QLabel>
#include <QListWidgetItem>
#include <QDateTime>
#include <QMessageBox>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Exam_Time — 考试时间语音播报管理系统");
    setMinimumSize(1100, 720);
    resize(1280, 800);

    m_scheduler    = new ExamScheduler(this);
    m_audioManager = new AudioManager(this);

    setupUI();
    setupConnections();
    applyStyleSheet();

    // 状态栏时钟
    m_clockTimer = new QTimer(this);
    connect(m_clockTimer, &QTimer::timeout, this, &MainWindow::updateStatusBar);
    m_clockTimer->start(1000);
    updateStatusBar();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);

    // 左侧导航
    m_navList = new QListWidget(this);
    m_navList->setFixedWidth(160);
    m_navList->setObjectName("navList");

    auto addNavItem = [&](const QString &icon, const QString &text) {
        auto *item = new QListWidgetItem(icon + "  " + text, m_navList);
        item->setSizeHint(QSize(160, 52));
        item->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft);
    };
    addNavItem("📊", "监控大屏");
    addNavItem("📋", "考试场次");
    addNavItem("📝", "模板管理");
    addNavItem("⚙️", "系统设置");
    m_navList->setCurrentRow(0);

    // 右侧内容区
    m_stackedWidget = new QStackedWidget(this);

    m_monitorWidget  = new MonitorWidget(this);
    m_sessionWidget  = new SessionManagerWidget(this);
    m_templateWidget = new TemplateManagerWidget(this);
    m_settingsWidget = new SettingsWidget(m_audioManager, this);

    m_stackedWidget->addWidget(m_monitorWidget);
    m_stackedWidget->addWidget(m_sessionWidget);
    m_stackedWidget->addWidget(m_templateWidget);
    m_stackedWidget->addWidget(m_settingsWidget);

    // 主布局
    auto *mainLayout = new QHBoxLayout(m_centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    mainLayout->addWidget(m_navList);
    mainLayout->addWidget(m_stackedWidget);

    // 状态栏
    m_statusLabel = new QLabel(this);
    statusBar()->addPermanentWidget(m_statusLabel);
    statusBar()->showMessage("系统就绪");
}

void MainWindow::setupConnections() {
    connect(m_navList, &QListWidget::currentRowChanged,
            this, &MainWindow::onNavItemClicked);

    connect(m_scheduler, &ExamScheduler::checkpointTriggered,
            this, &MainWindow::onCheckpointTriggered);
    connect(m_scheduler, &ExamScheduler::sessionFinished,
            this, &MainWindow::onSessionFinished);
    connect(m_scheduler, &ExamScheduler::tick,
            this, &MainWindow::onTick);

    connect(m_monitorWidget, &MonitorWidget::startSessionRequested,
            this, &MainWindow::onStartSession);
    connect(m_monitorWidget, &MonitorWidget::forceFinishRequested,
            this, &MainWindow::onForceFinish);

    connect(m_sessionWidget, &SessionManagerWidget::monitorSession,
            [this](const ExamSession &s) {
                m_monitorWidget->setSession(s);
                m_navList->setCurrentRow(0);
            });
}

void MainWindow::onNavItemClicked(int index) {
    m_stackedWidget->setCurrentIndex(index);
    if (index == 1) m_sessionWidget->refresh();
    if (index == 2) m_templateWidget->refresh();
}

void MainWindow::onCheckpointTriggered(const Checkpoint &cp) {
    m_audioManager->announce(cp);
    m_monitorWidget->markCheckpointFired(cp);
    statusBar()->showMessage(QString("播报: %1 — %2")
                                 .arg(cp.name)
                                 .arg(cp.ttsText.left(40)),
                             5000);
}

void MainWindow::onSessionFinished(int sessionId) {
    DatabaseManager::instance().updateSessionStatus(sessionId, SessionStatus::Finished);
    m_monitorWidget->clearSession();
    statusBar()->showMessage("考试已结束", 8000);
    QMessageBox::information(this, "考试结束", "本场考试已结束！");
}

void MainWindow::onTick(const QDateTime &now, int remainingSecs) {
    m_monitorWidget->updateTick(now, remainingSecs);
}

void MainWindow::onStartSession(const ExamSession &session) {
    m_scheduler->startSession(session);
    DatabaseManager::instance().updateSessionStatus(session.id, SessionStatus::Running);
    statusBar()->showMessage(QString("考试已开始监控: %1").arg(session.subject));
}

void MainWindow::onForceFinish() {
    auto ret = QMessageBox::question(this, "确认提前结束",
        "确定要提前结束当前考试吗？\n系统将立即触发"考试结束"播报并停止所有定时任务。",
        QMessageBox::Yes | QMessageBox::No);
    if (ret == QMessageBox::Yes) {
        m_scheduler->forceFinish();
    }
}

void MainWindow::updateStatusBar() {
    m_statusLabel->setText(QDateTime::currentDateTime().toString("yyyy-MM-dd  HH:mm:ss"));
}

void MainWindow::applyStyleSheet() {
    qApp->setStyle("Fusion");
    setStyleSheet(R"(
        QMainWindow {
            background-color: #1e2130;
        }
        QListWidget#navList {
            background-color: #252a3d;
            color: #c0c8e8;
            border: none;
            font-size: 14px;
            outline: none;
        }
        QListWidget#navList::item {
            padding: 8px 12px;
            border-left: 3px solid transparent;
        }
        QListWidget#navList::item:selected {
            background-color: #3a4060;
            color: #7eb8f7;
            border-left: 3px solid #7eb8f7;
        }
        QListWidget#navList::item:hover:!selected {
            background-color: #2e3450;
        }
        QStackedWidget {
            background-color: #1e2130;
        }
        QWidget {
            background-color: #1e2130;
            color: #d0d8f0;
        }
        QGroupBox {
            border: 1px solid #3a4060;
            border-radius: 6px;
            margin-top: 8px;
            font-size: 13px;
            color: #8899cc;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 4px;
        }
        QPushButton {
            background-color: #3a4a7a;
            color: #d0e0ff;
            border: none;
            border-radius: 5px;
            padding: 7px 18px;
            font-size: 13px;
        }
        QPushButton:hover {
            background-color: #4a5a9a;
        }
        QPushButton:pressed {
            background-color: #2a3a6a;
        }
        QPushButton#dangerBtn {
            background-color: #7a2a3a;
            color: #ffd0d8;
        }
        QPushButton#dangerBtn:hover {
            background-color: #9a3a4a;
        }
        QPushButton#startBtn {
            background-color: #2a6a4a;
            color: #d0ffd8;
            font-size: 15px;
            font-weight: bold;
            padding: 10px 30px;
        }
        QPushButton#startBtn:hover {
            background-color: #3a8a5a;
        }
        QTableWidget {
            background-color: #252a3d;
            color: #c0c8e8;
            gridline-color: #3a4060;
            border: 1px solid #3a4060;
            border-radius: 4px;
            selection-background-color: #3a4a7a;
        }
        QTableWidget::item {
            padding: 4px 8px;
        }
        QHeaderView::section {
            background-color: #2e3450;
            color: #8899cc;
            border: none;
            padding: 6px 8px;
            font-size: 12px;
        }
        QLineEdit, QTextEdit, QDateTimeEdit, QSpinBox, QComboBox {
            background-color: #2a2f45;
            color: #d0d8f0;
            border: 1px solid #3a4060;
            border-radius: 4px;
            padding: 5px 8px;
            font-size: 13px;
        }
        QLineEdit:focus, QTextEdit:focus, QDateTimeEdit:focus,
        QSpinBox:focus, QComboBox:focus {
            border: 1px solid #7eb8f7;
        }
        QComboBox::drop-down {
            border: none;
        }
        QComboBox QAbstractItemView {
            background-color: #2a2f45;
            color: #d0d8f0;
            selection-background-color: #3a4a7a;
        }
        QSlider::groove:horizontal {
            height: 6px;
            background: #3a4060;
            border-radius: 3px;
        }
        QSlider::handle:horizontal {
            background: #7eb8f7;
            width: 16px;
            height: 16px;
            margin: -5px 0;
            border-radius: 8px;
        }
        QSlider::sub-page:horizontal {
            background: #7eb8f7;
            border-radius: 3px;
        }
        QStatusBar {
            background-color: #252a3d;
            color: #8899cc;
            font-size: 12px;
        }
        QMessageBox {
            background-color: #252a3d;
        }
        QListWidget {
            background-color: #252a3d;
            border: 1px solid #3a4060;
            border-radius: 4px;
        }
        QListWidget::item:selected {
            background-color: #3a4a7a;
        }
        QScrollBar:vertical {
            background: #252a3d;
            width: 8px;
        }
        QScrollBar::handle:vertical {
            background: #3a4a7a;
            border-radius: 4px;
        }
        QProgressBar {
            background-color: #2a2f45;
            border: 1px solid #3a4060;
            border-radius: 4px;
            text-align: center;
            color: #d0d8f0;
        }
        QProgressBar::chunk {
            background-color: #3a7a5a;
            border-radius: 3px;
        }
        QCheckBox {
            color: #c0c8e8;
        }
        QCheckBox::indicator:checked {
            background-color: #7eb8f7;
        }
        QLabel {
            color: #c0c8e8;
        }
    )");
}
