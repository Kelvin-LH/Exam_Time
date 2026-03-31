#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include <QListWidget>
#include <QLabel>
#include <QTimer>
#include "DataModels.h"
#include "ExamScheduler.h"
#include "AudioManager.h"

class MonitorWidget;
class SessionManagerWidget;
class TemplateManagerWidget;
class SettingsWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onNavItemClicked(int index);
    void onCheckpointTriggered(const Checkpoint &cp);
    void onSessionFinished(int sessionId);
    void onTick(const QDateTime &now, int remainingSecs);
    void onStartSession(const ExamSession &session);
    void onForceFinish();
    void updateStatusBar();

private:
    void setupUI();
    void setupConnections();
    void applyStyleSheet();

    QWidget             *m_centralWidget  = nullptr;
    QListWidget         *m_navList        = nullptr;
    QStackedWidget      *m_stackedWidget  = nullptr;
    QLabel              *m_statusLabel    = nullptr;
    QTimer              *m_clockTimer     = nullptr;

    MonitorWidget       *m_monitorWidget  = nullptr;
    SessionManagerWidget *m_sessionWidget = nullptr;
    TemplateManagerWidget *m_templateWidget = nullptr;
    SettingsWidget      *m_settingsWidget = nullptr;

    ExamScheduler       *m_scheduler      = nullptr;
    AudioManager        *m_audioManager   = nullptr;
};
