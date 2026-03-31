#include "DatabaseManager.h"
#include "../../third_party/sqlite3/sqlite3.h"
#include <QJsonDocument>
#include <QDebug>

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager inst;
    return inst;
}

DatabaseManager::~DatabaseManager() {
    close();
}

bool DatabaseManager::open(const QString &dbPath) {
    int rc = sqlite3_open(dbPath.toUtf8().constData(), &m_db);
    if (rc != SQLITE_OK) {
        qWarning() << "Cannot open database:" << sqlite3_errmsg(m_db);
        return false;
    }
    return initSchema();
}

void DatabaseManager::close() {
    if (m_db) {
        sqlite3_close(m_db);
        m_db = nullptr;
    }
}

bool DatabaseManager::isOpen() const {
    return m_db != nullptr;
}

bool DatabaseManager::execSQL(const QString &sql) {
    char *errMsg = nullptr;
    int rc = sqlite3_exec(m_db, sql.toUtf8().constData(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        qWarning() << "SQL error:" << errMsg;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

bool DatabaseManager::initSchema() {
    const QString createTemplates = R"(
        CREATE TABLE IF NOT EXISTS exam_templates (
            id          INTEGER PRIMARY KEY AUTOINCREMENT,
            name        TEXT NOT NULL,
            subject     TEXT,
            duration    INTEGER DEFAULT 120,
            description TEXT,
            checkpoints TEXT
        );
    )";
    const QString createSessions = R"(
        CREATE TABLE IF NOT EXISTS exam_sessions (
            id           INTEGER PRIMARY KEY AUTOINCREMENT,
            template_id  INTEGER,
            template_name TEXT,
            subject      TEXT,
            room         TEXT,
            start_time   TEXT,
            end_time     TEXT,
            status       INTEGER DEFAULT 0,
            checkpoints  TEXT
        );
    )";
    return execSQL(createTemplates) && execSQL(createSessions);
}

// ---- 模板 ----
bool DatabaseManager::saveTemplate(ExamTemplate &tmpl) {
    QJsonDocument doc(tmpl.toJson());
    QString cpJson = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    if (tmpl.id == 0) {
        // INSERT
        QString sql = QString("INSERT INTO exam_templates (name, subject, duration, description, checkpoints) "
                              "VALUES ('%1','%2',%3,'%4','%5');")
                          .arg(tmpl.name.replace("'","''"))
                          .arg(tmpl.subject.replace("'","''"))
                          .arg(tmpl.durationMinutes)
                          .arg(tmpl.description.replace("'","''"))
                          .arg(cpJson.replace("'","''"));
        if (!execSQL(sql)) return false;
        tmpl.id = static_cast<int>(sqlite3_last_insert_rowid(m_db));
    } else {
        // UPDATE
        QString sql = QString("UPDATE exam_templates SET name='%1', subject='%2', duration=%3, "
                              "description='%4', checkpoints='%5' WHERE id=%6;")
                          .arg(tmpl.name.replace("'","''"))
                          .arg(tmpl.subject.replace("'","''"))
                          .arg(tmpl.durationMinutes)
                          .arg(tmpl.description.replace("'","''"))
                          .arg(cpJson.replace("'","''"))
                          .arg(tmpl.id);
        if (!execSQL(sql)) return false;
    }
    return true;
}

bool DatabaseManager::deleteTemplate(int id) {
    return execSQL(QString("DELETE FROM exam_templates WHERE id=%1;").arg(id));
}

QList<ExamTemplate> DatabaseManager::loadAllTemplates() {
    QList<ExamTemplate> list;
    const char *sql = "SELECT id, name, subject, duration, description, checkpoints FROM exam_templates ORDER BY id;";
    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) != SQLITE_OK) return list;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        ExamTemplate t;
        t.id              = sqlite3_column_int(stmt, 0);
        t.name            = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        t.subject         = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
        t.durationMinutes = sqlite3_column_int(stmt, 3);
        t.description     = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
        QString cpJson    = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
        // 解析 checkpoints
        QJsonDocument doc = QJsonDocument::fromJson(cpJson.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonArray arr = doc.object()["checkpoints"].toArray();
            for (const auto &v : arr)
                t.checkpoints.append(Checkpoint::fromJson(v.toObject()));
        }
        list.append(t);
    }
    sqlite3_finalize(stmt);
    return list;
}

ExamTemplate DatabaseManager::loadTemplate(int id) {
    ExamTemplate t;
    QString sql = QString("SELECT id, name, subject, duration, description, checkpoints FROM exam_templates WHERE id=%1;").arg(id);
    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sql.toUtf8().constData(), -1, &stmt, nullptr) != SQLITE_OK) return t;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        t.id              = sqlite3_column_int(stmt, 0);
        t.name            = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        t.subject         = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
        t.durationMinutes = sqlite3_column_int(stmt, 3);
        t.description     = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
        QString cpJson    = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
        QJsonDocument doc = QJsonDocument::fromJson(cpJson.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonArray arr = doc.object()["checkpoints"].toArray();
            for (const auto &v : arr)
                t.checkpoints.append(Checkpoint::fromJson(v.toObject()));
        }
    }
    sqlite3_finalize(stmt);
    return t;
}

// ---- 场次 ----
bool DatabaseManager::saveSession(ExamSession &session) {
    QJsonDocument doc(session.toJson());
    QString cpJson = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    if (session.id == 0) {
        QString sql = QString("INSERT INTO exam_sessions (template_id, template_name, subject, room, start_time, end_time, status, checkpoints) "
                              "VALUES (%1,'%2','%3','%4','%5','%6',%7,'%8');")
                          .arg(session.templateId)
                          .arg(session.templateName.replace("'","''"))
                          .arg(session.subject.replace("'","''"))
                          .arg(session.room.replace("'","''"))
                          .arg(session.startTime.toString(Qt::ISODate))
                          .arg(session.endTime.toString(Qt::ISODate))
                          .arg(static_cast<int>(session.status))
                          .arg(cpJson.replace("'","''"));
        if (!execSQL(sql)) return false;
        session.id = static_cast<int>(sqlite3_last_insert_rowid(m_db));
    } else {
        QString sql = QString("UPDATE exam_sessions SET template_id=%1, template_name='%2', subject='%3', room='%4', "
                              "start_time='%5', end_time='%6', status=%7, checkpoints='%8' WHERE id=%9;")
                          .arg(session.templateId)
                          .arg(session.templateName.replace("'","''"))
                          .arg(session.subject.replace("'","''"))
                          .arg(session.room.replace("'","''"))
                          .arg(session.startTime.toString(Qt::ISODate))
                          .arg(session.endTime.toString(Qt::ISODate))
                          .arg(static_cast<int>(session.status))
                          .arg(cpJson.replace("'","''"))
                          .arg(session.id);
        if (!execSQL(sql)) return false;
    }
    return true;
}

bool DatabaseManager::deleteSession(int id) {
    return execSQL(QString("DELETE FROM exam_sessions WHERE id=%1;").arg(id));
}

bool DatabaseManager::updateSessionStatus(int id, SessionStatus status) {
    return execSQL(QString("UPDATE exam_sessions SET status=%1 WHERE id=%2;")
                       .arg(static_cast<int>(status)).arg(id));
}

QList<ExamSession> DatabaseManager::loadAllSessions() {
    QList<ExamSession> list;
    const char *sql = "SELECT id, template_id, template_name, subject, room, start_time, end_time, status, checkpoints FROM exam_sessions ORDER BY start_time;";
    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) != SQLITE_OK) return list;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        ExamSession s;
        s.id           = sqlite3_column_int(stmt, 0);
        s.templateId   = sqlite3_column_int(stmt, 1);
        s.templateName = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
        s.subject      = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
        s.room         = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
        s.startTime    = QDateTime::fromString(QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5))), Qt::ISODate);
        s.endTime      = QDateTime::fromString(QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6))), Qt::ISODate);
        s.status       = static_cast<SessionStatus>(sqlite3_column_int(stmt, 7));
        QString cpJson = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)));
        QJsonDocument doc = QJsonDocument::fromJson(cpJson.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonArray arr = doc.object()["checkpoints"].toArray();
            for (const auto &v : arr)
                s.checkpoints.append(Checkpoint::fromJson(v.toObject()));
        }
        list.append(s);
    }
    sqlite3_finalize(stmt);
    return list;
}

ExamSession DatabaseManager::loadSession(int id) {
    ExamSession s;
    QString sql = QString("SELECT id, template_id, template_name, subject, room, start_time, end_time, status, checkpoints FROM exam_sessions WHERE id=%1;").arg(id);
    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sql.toUtf8().constData(), -1, &stmt, nullptr) != SQLITE_OK) return s;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        s.id           = sqlite3_column_int(stmt, 0);
        s.templateId   = sqlite3_column_int(stmt, 1);
        s.templateName = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
        s.subject      = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
        s.room         = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
        s.startTime    = QDateTime::fromString(QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5))), Qt::ISODate);
        s.endTime      = QDateTime::fromString(QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6))), Qt::ISODate);
        s.status       = static_cast<SessionStatus>(sqlite3_column_int(stmt, 7));
        QString cpJson = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)));
        QJsonDocument doc = QJsonDocument::fromJson(cpJson.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonArray arr = doc.object()["checkpoints"].toArray();
            for (const auto &v : arr)
                s.checkpoints.append(Checkpoint::fromJson(v.toObject()));
        }
    }
    sqlite3_finalize(stmt);
    return s;
}
