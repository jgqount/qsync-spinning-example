#pragma once

#include <QtQmlIntegration/qqmlintegration.h>
#include <QBindable>
#include <QObject>
#include <QTimer>

class PopupController : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(bool spinning READ spinning NOTIFY spinningChanged)
    Q_PROPERTY(QString spinMsg READ spinMsg WRITE setSpinMsg BINDABLE bindedSpinMsg)
    Q_PROPERTY(QString idleMsg READ idleMsg WRITE setIdleMsg BINDABLE bindedIdleMsg)

public:
    explicit PopupController(QObject *parent = nullptr);

    bool spinning() const;

    Q_INVOKABLE void toggleNow();

    /*  The getter/setter/bindable allows to bind C++<-> QML properties in such way
    *   we only need to change the values in C++ code and  downstream propagation is
    *   "given" in a declarative way */
    QString spinMsg() const { return m_spinMsg; }
    void setSpinMsg(const QString& msg) { m_spinMsg = msg; }
    QBindable<QString> bindedSpinMsg() { return pm_spinMsg; }

    QString idleMsg() const { return m_idleMsg; }
    void setIdleMsg(const QString& msg) { m_idleMsg = msg; }
    QBindable<QString> bindedIdleMsg() { return pm_idleMsg; }

signals:
    // Emitted every time the timer or toggleNow() flips the spinner state.
    // The argument is the new state that QML should render.
    void toggle(bool spinning);

    // Emitted when the spinning property changes so QML bindings can refresh.
    void spinningChanged();


private:
    void setSpinning(bool spinning);

    bool m_spinning = true;
    QProperty<QString> m_spinMsg {"Syncing files"};
    QProperty<QString>* pm_spinMsg = &m_spinMsg;
    QProperty<QString> m_idleMsg {"File sync is done!"};
    QProperty<QString>* pm_idleMsg = & m_idleMsg;
};
