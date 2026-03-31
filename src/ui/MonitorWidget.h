#pragma once
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QProgressBar>
#include "DataModels.h"

class MonitorWidget : public QWidget {
    Q_OBJECT
public:
    explicit MonitorWidget(QWidget *parent = nullptr);

    void setSession(const ExamSession &session);
    void clearSession();
    void updateTick(const QDateTime &now, int remainingSecs);
    void markCheckpointFired(const Checkpoint &cp);

signals:
    void startSessionRequested(const ExamSession &session);
    void forceFinishRequested();

private slots:
    void onStartClicked();
    void onForceFinishClicked();

private:
    void setupUI();
    void refreshCheckpointTable();

    QLabel          *m_clockLabel       = nullptr;
    QLabel          *m_subjectLabel     = nullptr;
    QLabel          *m_statusLabel      = nullptr;
    QLabel          *m_countdownLabel   = nullptr;
    QProgressBar    *m_progressBar      = nullptr;
    QTableWidget    *m_checkpointTable  = nullptr;
    QPushButton     *m_startBtn         = nullptr;
    QPushButton     *m_forceFinishBtn   = nullptr;
    QLabel          *m_logLabel         = nullptr;

    ExamSession     m_session;
    bool            m_hasSession = false;
};
