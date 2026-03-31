#pragma once
#include "DataModels.h"
#include <QObject>
#include <QTimer>
#include <QDateTime>

// ============================================================
// ExamScheduler — 考试时间调度器
// 每秒 tick 一次，检查当前运行场次的节点是否到达
// ============================================================
class ExamScheduler : public QObject {
    Q_OBJECT
public:
    explicit ExamScheduler(QObject *parent = nullptr);

    void startSession(const ExamSession &session);
    void stopSession();
    bool isRunning() const { return m_running; }
    const ExamSession& currentSession() const { return m_session; }

    // 提前结束考试
    void forceFinish();

signals:
    void checkpointTriggered(const Checkpoint &cp);
    void sessionFinished(int sessionId);
    void tick(const QDateTime &now, int remainingSeconds);

private slots:
    void onTimer();

private:
    QTimer      m_timer;
    ExamSession m_session;
    bool        m_running = false;
    QList<int>  m_firedCheckpointIds; // 已触发的节点 id，避免重复
};
