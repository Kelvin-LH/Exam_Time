#pragma once
#include <QString>
#include <QDateTime>
#include <QList>
#include <QJsonObject>
#include <QJsonArray>

// ============================================================
// 时间节点类型枚举
// ============================================================
enum class AnchorType {
    RelativeBefore,   // 相对开考时间之前（如 -15 分钟）
    ExamStart,        // 开考时刻
    RelativeAfter,    // 相对开考时间之后（如 +90 分钟）
    ExamEnd,          // 考试结束时刻
    AbsoluteTime      // 绝对时刻
};

// ============================================================
// 时间节点（Checkpoint）
// ============================================================
struct Checkpoint {
    int         id          = 0;
    QString     name;               // 节点名称，如"考试开始"
    AnchorType  anchorType  = AnchorType::RelativeBefore;
    int         offsetMinutes = 0;  // 相对偏移分钟（负数=开考前，正数=开考后）
    QString     ttsText;            // TTS 播报文本
    QString     audioFilePath;      // 绑定的音频文件路径（优先使用）
    bool        enabled     = true;

    QJsonObject toJson() const;
    static Checkpoint fromJson(const QJsonObject &obj);
};

// ============================================================
// 考试模板（ExamTemplate）
// ============================================================
struct ExamTemplate {
    int             id          = 0;
    QString         name;           // 模板名称，如"标准笔试流程"
    int             durationMinutes = 120; // 考试时长（分钟）
    QString         subject;        // 科目名称
    QString         description;
    QList<Checkpoint> checkpoints;  // 该模板下的所有时间节点

    QJsonObject toJson() const;
    static ExamTemplate fromJson(const QJsonObject &obj);
};

// ============================================================
// 考试场次状态枚举
// ============================================================
enum class SessionStatus {
    Pending,    // 待开始
    Running,    // 进行中
    Finished,   // 已结束
    Cancelled   // 已取消
};

// ============================================================
// 考试场次（ExamSession）
// ============================================================
struct ExamSession {
    int             id              = 0;
    int             templateId      = 0;    // 关联模板 ID
    QString         templateName;           // 冗余存储，方便显示
    QString         subject;
    QString         room;                   // 考场/教室
    QDateTime       startTime;             // 开考时间
    QDateTime       endTime;               // 结束时间（由模板时长推算）
    SessionStatus   status          = SessionStatus::Pending;
    QList<Checkpoint> checkpoints;          // 从模板复制并计算绝对时间

    // 计算所有节点的绝对触发时间
    void computeAbsoluteTimes();

    QJsonObject toJson() const;
    static ExamSession fromJson(const QJsonObject &obj);

    QString statusText() const {
        switch (status) {
            case SessionStatus::Pending:   return "待开始";
            case SessionStatus::Running:   return "进行中";
            case SessionStatus::Finished:  return "已结束";
            case SessionStatus::Cancelled: return "已取消";
        }
        return "";
    }
};
