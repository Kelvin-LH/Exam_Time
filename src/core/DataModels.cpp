#include "DataModels.h"
#include <QJsonArray>

// ============================================================
// Checkpoint JSON 序列化
// ============================================================
QJsonObject Checkpoint::toJson() const {
    QJsonObject obj;
    obj["id"]            = id;
    obj["name"]          = name;
    obj["anchorType"]    = static_cast<int>(anchorType);
    obj["offsetMinutes"] = offsetMinutes;
    obj["ttsText"]       = ttsText;
    obj["audioFilePath"] = audioFilePath;
    obj["enabled"]       = enabled;
    return obj;
}

Checkpoint Checkpoint::fromJson(const QJsonObject &obj) {
    Checkpoint cp;
    cp.id            = obj["id"].toInt();
    cp.name          = obj["name"].toString();
    cp.anchorType    = static_cast<AnchorType>(obj["anchorType"].toInt());
    cp.offsetMinutes = obj["offsetMinutes"].toInt();
    cp.ttsText       = obj["ttsText"].toString();
    cp.audioFilePath = obj["audioFilePath"].toString();
    cp.enabled       = obj["enabled"].toBool(true);
    return cp;
}

// ============================================================
// ExamTemplate JSON 序列化
// ============================================================
QJsonObject ExamTemplate::toJson() const {
    QJsonObject obj;
    obj["id"]              = id;
    obj["name"]            = name;
    obj["durationMinutes"] = durationMinutes;
    obj["subject"]         = subject;
    obj["description"]     = description;
    QJsonArray cps;
    for (const auto &cp : checkpoints)
        cps.append(cp.toJson());
    obj["checkpoints"] = cps;
    return obj;
}

ExamTemplate ExamTemplate::fromJson(const QJsonObject &obj) {
    ExamTemplate t;
    t.id              = obj["id"].toInt();
    t.name            = obj["name"].toString();
    t.durationMinutes = obj["durationMinutes"].toInt(120);
    t.subject         = obj["subject"].toString();
    t.description     = obj["description"].toString();
    QJsonArray cps = obj["checkpoints"].toArray();
    for (const auto &v : cps)
        t.checkpoints.append(Checkpoint::fromJson(v.toObject()));
    return t;
}

// ============================================================
// ExamSession JSON 序列化
// ============================================================
void ExamSession::computeAbsoluteTimes() {
    // 节点的绝对触发时间由 startTime + offsetMinutes 决定
    // anchorType == ExamEnd 时以 endTime 为基准
    endTime = startTime.addSecs(static_cast<qint64>(
        // 从模板 durationMinutes 推算，这里 checkpoints 已含 durationMinutes 信息
        // 实际由调用方在创建 session 时设置 endTime
        startTime.secsTo(endTime)
    ));
}

QJsonObject ExamSession::toJson() const {
    QJsonObject obj;
    obj["id"]           = id;
    obj["templateId"]   = templateId;
    obj["templateName"] = templateName;
    obj["subject"]      = subject;
    obj["room"]         = room;
    obj["startTime"]    = startTime.toString(Qt::ISODate);
    obj["endTime"]      = endTime.toString(Qt::ISODate);
    obj["status"]       = static_cast<int>(status);
    QJsonArray cps;
    for (const auto &cp : checkpoints)
        cps.append(cp.toJson());
    obj["checkpoints"]  = cps;
    return obj;
}

ExamSession ExamSession::fromJson(const QJsonObject &obj) {
    ExamSession s;
    s.id           = obj["id"].toInt();
    s.templateId   = obj["templateId"].toInt();
    s.templateName = obj["templateName"].toString();
    s.subject      = obj["subject"].toString();
    s.room         = obj["room"].toString();
    s.startTime    = QDateTime::fromString(obj["startTime"].toString(), Qt::ISODate);
    s.endTime      = QDateTime::fromString(obj["endTime"].toString(), Qt::ISODate);
    s.status       = static_cast<SessionStatus>(obj["status"].toInt());
    QJsonArray cps = obj["checkpoints"].toArray();
    for (const auto &v : cps)
        s.checkpoints.append(Checkpoint::fromJson(v.toObject()));
    return s;
}
