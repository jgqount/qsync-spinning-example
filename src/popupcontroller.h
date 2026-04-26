#pragma once

#include <QObject>
#include <QTimer>

class PopupController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool spinning READ spinning NOTIFY spinningChanged)

public:
    explicit PopupController(QObject *parent = nullptr);

    bool spinning() const;

    Q_INVOKABLE void toggleNow();

signals:
    void toggle(bool spinning);
    void spinningChanged();

private:
    void setSpinning(bool spinning);

    bool m_spinning = false;
    QTimer m_timer;
};
