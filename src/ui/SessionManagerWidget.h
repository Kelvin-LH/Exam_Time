#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include "DataModels.h"

class SessionManagerWidget : public QWidget {
    Q_OBJECT
public:
    explicit SessionManagerWidget(QWidget *parent = nullptr);

    void refresh();

signals:
    void monitorSession(const ExamSession &session);

private slots:
    void onAddClicked();
    void onEditClicked();
    void onDeleteClicked();
    void onMonitorClicked();
    void onTableDoubleClicked(int row, int col);

private:
    void setupUI();
    void loadSessions();

    QTableWidget    *m_table        = nullptr;
    QPushButton     *m_addBtn       = nullptr;
    QPushButton     *m_editBtn      = nullptr;
    QPushButton     *m_deleteBtn    = nullptr;
    QPushButton     *m_monitorBtn   = nullptr;

    QList<ExamSession> m_sessions;
};
