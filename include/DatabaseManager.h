#pragma once
#include "DataModels.h"
#include <QString>
#include <QList>

struct sqlite3;

class DatabaseManager {
public:
    static DatabaseManager& instance();

    bool open(const QString &dbPath);
    void close();
    bool isOpen() const;

    // ---- 模板 CRUD ----
    bool saveTemplate(ExamTemplate &tmpl);       // insert or update
    bool deleteTemplate(int id);
    QList<ExamTemplate> loadAllTemplates();
    ExamTemplate loadTemplate(int id);

    // ---- 场次 CRUD ----
    bool saveSession(ExamSession &session);      // insert or update
    bool deleteSession(int id);
    bool updateSessionStatus(int id, SessionStatus status);
    QList<ExamSession> loadAllSessions();
    ExamSession loadSession(int id);

private:
    DatabaseManager() = default;
    ~DatabaseManager();
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    bool initSchema();
    bool execSQL(const QString &sql);

    sqlite3 *m_db = nullptr;
};
