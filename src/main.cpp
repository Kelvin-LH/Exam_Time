#include <QApplication>
#include <QDir>
#include <QStandardPaths>
#include "MainWindow.h"
#include "DatabaseManager.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Exam_Time");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("ExamTime");

    // 数据库路径：程序运行目录下的 exam_time.db
    QString dbPath = QDir::currentPath() + "/exam_time.db";
    if (!DatabaseManager::instance().open(dbPath)) {
        // 降级到用户数据目录
        QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(dataDir);
        dbPath = dataDir + "/exam_time.db";
        DatabaseManager::instance().open(dbPath);
    }

    MainWindow w;
    w.show();

    return app.exec();
}
