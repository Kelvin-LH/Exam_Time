#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QTextEdit>
#include <QPushButton>
#include <QCheckBox>
#include "DataModels.h"

class CheckpointEditDialog : public QDialog {
    Q_OBJECT
public:
    explicit CheckpointEditDialog(QWidget *parent = nullptr);
    explicit CheckpointEditDialog(const Checkpoint &cp, QWidget *parent = nullptr);

    Checkpoint getCheckpoint() const;

private slots:
    void onBrowseAudioClicked();
    void onAccepted();

private:
    void setupUI();
    void populateFromCheckpoint(const Checkpoint &cp);

    QLineEdit   *m_nameEdit         = nullptr;
    QComboBox   *m_anchorTypeCombo  = nullptr;
    QSpinBox    *m_offsetSpin       = nullptr;
    QTextEdit   *m_ttsTextEdit      = nullptr;
    QLineEdit   *m_audioPathEdit    = nullptr;
    QPushButton *m_browseBtn        = nullptr;
    QCheckBox   *m_enabledCheck     = nullptr;
    QPushButton *m_okBtn            = nullptr;
    QPushButton *m_cancelBtn        = nullptr;

    Checkpoint  m_checkpoint;
};
