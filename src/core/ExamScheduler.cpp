#include "ExamScheduler.h"
#include <QDebug>

ExamScheduler::ExamScheduler(QObject *parent)
    : QObject(parent)
{
    connect(&m_timer, &QTimer::timeout, this, &ExamScheduler::onTimer);
    m_timer.setInterval(1000); // 每秒检查一次
}

void ExamScheduler::startSession(const ExamSession &session) {
    m_session = session;
    m_firedCheckpointIds.clear();
    m_running = true;
    m_timer.start();
    qDebug() << "[Scheduler] Session started:" << session.subject;
}

void ExamScheduler::stopSession() {
    m_timer.stop();
    m_running = false;
    qDebug() << "[Scheduler] Session stopped.";
}

void ExamScheduler::forceFinish() {
    if (!m_running) return;
    stopSession();
    // 触发一个虚拟的"考试结束"节点
    Checkpoint finishCp;
    finishCp.id   = -1;
    finishCp.name = "提前结束";
    finishCp.ttsText = "考试提前结束，请考生立即停笔，监考老师开始收卷。";
    emit checkpointTriggered(finishCp);
    emit sessionFinished(m_session.id);
}

void ExamScheduler::onTimer() {
    QDateTime now = QDateTime::currentDateTime();

    // 计算距离结束的剩余秒数
    int remainingSecs = static_cast<int>(now.secsTo(m_session.endTime));
    emit tick(now, remainingSecs);

    // 检查是否超过结束时间
    if (now >= m_session.endTime) {
        stopSession();
        emit sessionFinished(m_session.id);
        return;
    }

    // 遍历所有节点，检查是否到达触发时间
    for (const Checkpoint &cp : m_session.checkpoints) {
        if (!cp.enabled) continue;
        if (m_firedCheckpointIds.contains(cp.id)) continue;

        // 计算该节点的绝对触发时间
        QDateTime triggerTime;
        switch (cp.anchorType) {
            case AnchorType::RelativeBefore:
            case AnchorType::RelativeAfter:
                // offsetMinutes 为负数表示开考前，正数表示开考后
                triggerTime = m_session.startTime.addSecs(
                    static_cast<qint64>(cp.offsetMinutes) * 60);
                break;
            case AnchorType::ExamStart:
                triggerTime = m_session.startTime;
                break;
            case AnchorType::ExamEnd:
                triggerTime = m_session.endTime.addSecs(
                    static_cast<qint64>(cp.offsetMinutes) * 60);
                break;
            case AnchorType::AbsoluteTime:
                // 绝对时间存储在 ttsText 中（ISO格式），或通过其他字段
                // 此处简化：offsetMinutes 存储距开考的分钟数
                triggerTime = m_session.startTime.addSecs(
                    static_cast<qint64>(cp.offsetMinutes) * 60);
                break;
        }

        // 如果当前时间已到达或超过触发时间（允许1秒误差）
        if (now >= triggerTime && now < triggerTime.addSecs(5)) {
            m_firedCheckpointIds.append(cp.id);
            qDebug() << "[Scheduler] Checkpoint triggered:" << cp.name;
            emit checkpointTriggered(cp);
        }
    }
}
