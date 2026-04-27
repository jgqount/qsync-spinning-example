#include "popupcontroller.h"

PopupController::PopupController(QObject *parent)
    : QObject(parent)
{
}

bool PopupController::spinning() const
{
    return m_spinning;
}

void PopupController::toggleNow()
{
    setSpinning(!m_spinning);
    emit toggle(m_spinning);
}

void PopupController::setSpinning(bool spinning)
{
    if (m_spinning == spinning) {
        return;
    }

    m_spinning = spinning;
    emit spinningChanged();
}
