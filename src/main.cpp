#include <QGuiApplication>
#include <QEvent>
#include <QKeyEvent>
#include <QQuickWindow>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QList>
#include <QString>
#include <QThread>
#include <QTimer>
#include <QWindow>

#include <atomic>

#include "popupcontroller.h"

QList<QString> createFakePathNames();

class QuitKeyFilter : public QObject
{
public:
    using QObject::QObject;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        Q_UNUSED(watched)

        if (event->type() != QEvent::KeyPress) {
            return false;
        }

        const auto *keyEvent = static_cast<QKeyEvent *>(event);
        const bool quitModifier = keyEvent->modifiers().testFlag(Qt::ControlModifier)
            || keyEvent->modifiers().testFlag(Qt::MetaModifier);

        if (quitModifier && keyEvent->key() == Qt::Key_Q) {
            QCoreApplication::quit();
            return true;
        }

        return false;
    }
};

int main(int argc, char *argv[])
{
    QQuickWindow::setDefaultAlphaBuffer(true);

    QGuiApplication app(argc, argv);
    QuitKeyFilter quitKeyFilter;
    app.installEventFilter(&quitKeyFilter);

  
    // Create a fake list of names
    QList<QString> fakePathNames = createFakePathNames();
    std::atomic<int> fakePathIndex = 0;


    // The PopupController (this one needs to go in the application)
    PopupController popupController;

    //TIC TOC, simulate switching from sync to unsync
    QTimer m_timer;
    m_timer.setInterval(5000);
    m_timer.setTimerType(Qt::CoarseTimer);
    QObject::connect(&m_timer, &QTimer::timeout, &popupController, &PopupController::toggleNow);
    m_timer.start();
    // Fake file sync
    QThread *fakePathIndexThread = QThread::create([&fakePathIndex, &popupController, &fakePathNames]() {
        while (!QThread::currentThread()->isInterruptionRequested()) {
            fakePathIndex.store((fakePathIndex.load(std::memory_order_relaxed) + 1), std::memory_order_relaxed);
            QThread::msleep(100);
            auto fpIndex = fakePathIndex.load(std::memory_order_acquire);
            fpIndex %= 100;
            popupController.setSpinMsg(fakePathNames[fpIndex]);
        }
    });
    fakePathIndexThread->start();
    
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("popupController", &popupController);
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("QMLQount", "Main");

    if (!engine.rootObjects().isEmpty()) {
        if (auto *window = qobject_cast<QWindow *>(engine.rootObjects().constFirst())) {
            QTimer::singleShot(0, window, [window]() {
                window->show();
                window->raise();
                window->requestActivate();
            });
        }
    }
    

    const int result = app.exec();

    fakePathIndexThread->requestInterruption();
    fakePathIndexThread->wait();
    delete fakePathIndexThread;

    return result;
}

QList<QString> createFakePathNames()
{
    return {
        QStringLiteral("/fake/path/project_001/document_001.qml"),
        QStringLiteral("/fake/path/project_002/document_002.qml"),
        QStringLiteral("/fake/path/project_003/document_003.qml"),
        QStringLiteral("/fake/path/project_004/document_004.qml"),
        QStringLiteral("/fake/path/project_005/document_005.qml"),
        QStringLiteral("/fake/path/project_006/document_006.qml"),
        QStringLiteral("/fake/path/project_007/document_007.qml"),
        QStringLiteral("/fake/path/project_008/document_008.qml"),
        QStringLiteral("/fake/path/project_009/document_009.qml"),
        QStringLiteral("/fake/path/project_010/document_010.qml"),
        QStringLiteral("/fake/path/project_011/document_011.qml"),
        QStringLiteral("/fake/path/project_012/document_012.qml"),
        QStringLiteral("/fake/path/project_013/document_013.qml"),
        QStringLiteral("/fake/path/project_014/document_014.qml"),
        QStringLiteral("/fake/path/project_015/document_015.qml"),
        QStringLiteral("/fake/path/project_016/document_016.qml"),
        QStringLiteral("/fake/path/project_017/document_017.qml"),
        QStringLiteral("/fake/path/project_018/document_018.qml"),
        QStringLiteral("/fake/path/project_019/document_019.qml"),
        QStringLiteral("/fake/path/project_020/document_020.qml"),
        QStringLiteral("/fake/path/project_021/document_021.qml"),
        QStringLiteral("/fake/path/project_022/document_022.qml"),
        QStringLiteral("/fake/path/project_023/document_023.qml"),
        QStringLiteral("/fake/path/project_024/document_024.qml"),
        QStringLiteral("/fake/path/project_025/document_025.qml"),
        QStringLiteral("/fake/path/project_026/document_026.qml"),
        QStringLiteral("/fake/path/project_027/document_027.qml"),
        QStringLiteral("/fake/path/project_028/document_028.qml"),
        QStringLiteral("/fake/path/project_029/document_029.qml"),
        QStringLiteral("/fake/path/project_030/document_030.qml"),
        QStringLiteral("/fake/path/project_031/document_031.qml"),
        QStringLiteral("/fake/path/project_032/document_032.qml"),
        QStringLiteral("/fake/path/project_033/document_033.qml"),
        QStringLiteral("/fake/path/project_034/document_034.qml"),
        QStringLiteral("/fake/path/project_035/document_035.qml"),
        QStringLiteral("/fake/path/project_036/document_036.qml"),
        QStringLiteral("/fake/path/project_037/document_037.qml"),
        QStringLiteral("/fake/path/project_038/document_038.qml"),
        QStringLiteral("/fake/path/project_039/document_039.qml"),
        QStringLiteral("/fake/path/project_040/document_040.qml"),
        QStringLiteral("/fake/path/project_041/document_041.qml"),
        QStringLiteral("/fake/path/project_042/document_042.qml"),
        QStringLiteral("/fake/path/project_043/document_043.qml"),
        QStringLiteral("/fake/path/project_044/document_044.qml"),
        QStringLiteral("/fake/path/project_045/document_045.qml"),
        QStringLiteral("/fake/path/project_046/document_046.qml"),
        QStringLiteral("/fake/path/project_047/document_047.qml"),
        QStringLiteral("/fake/path/project_048/document_048.qml"),
        QStringLiteral("/fake/path/project_049/document_049.qml"),
        QStringLiteral("/fake/path/project_050/document_050.qml"),
        QStringLiteral("/fake/path/project_051/document_051.qml"),
        QStringLiteral("/fake/path/project_052/document_052.qml"),
        QStringLiteral("/fake/path/project_053/document_053.qml"),
        QStringLiteral("/fake/path/project_054/document_054.qml"),
        QStringLiteral("/fake/path/project_055/document_055.qml"),
        QStringLiteral("/fake/path/project_056/document_056.qml"),
        QStringLiteral("/fake/path/project_057/document_057.qml"),
        QStringLiteral("/fake/path/project_058/document_058.qml"),
        QStringLiteral("/fake/path/project_059/document_059.qml"),
        QStringLiteral("/fake/path/project_060/document_060.qml"),
        QStringLiteral("/fake/path/project_061/document_061.qml"),
        QStringLiteral("/fake/path/project_062/document_062.qml"),
        QStringLiteral("/fake/path/project_063/document_063.qml"),
        QStringLiteral("/fake/path/project_064/document_064.qml"),
        QStringLiteral("/fake/path/project_065/document_065.qml"),
        QStringLiteral("/fake/path/project_066/document_066.qml"),
        QStringLiteral("/fake/path/project_067/document_067.qml"),
        QStringLiteral("/fake/path/project_068/document_068.qml"),
        QStringLiteral("/fake/path/project_069/document_069.qml"),
        QStringLiteral("/fake/path/project_070/document_070.qml"),
        QStringLiteral("/fake/path/project_071/document_071.qml"),
        QStringLiteral("/fake/path/project_072/document_072.qml"),
        QStringLiteral("/fake/path/project_073/document_073.qml"),
        QStringLiteral("/fake/path/project_074/document_074.qml"),
        QStringLiteral("/fake/path/project_075/document_075.qml"),
        QStringLiteral("/fake/path/project_076/document_076.qml"),
        QStringLiteral("/fake/path/project_077/document_077.qml"),
        QStringLiteral("/fake/path/project_078/document_078.qml"),
        QStringLiteral("/fake/path/project_079/document_079.qml"),
        QStringLiteral("/fake/path/project_080/document_080.qml"),
        QStringLiteral("/fake/path/project_081/document_081.qml"),
        QStringLiteral("/fake/path/project_082/document_082.qml"),
        QStringLiteral("/fake/path/project_083/document_083.qml"),
        QStringLiteral("/fake/path/project_084/document_084.qml"),
        QStringLiteral("/fake/path/project_085/document_085.qml"),
        QStringLiteral("/fake/path/project_086/document_086.qml"),
        QStringLiteral("/fake/path/project_087/document_087.qml"),
        QStringLiteral("/fake/path/project_088/document_088.qml"),
        QStringLiteral("/fake/path/project_089/document_089.qml"),
        QStringLiteral("/fake/path/project_090/document_090.qml"),
        QStringLiteral("/fake/path/project_091/document_091.qml"),
        QStringLiteral("/fake/path/project_092/document_092.qml"),
        QStringLiteral("/fake/path/project_093/document_093.qml"),
        QStringLiteral("/fake/path/project_094/document_094.qml"),
        QStringLiteral("/fake/path/project_095/document_095.qml"),
        QStringLiteral("/fake/path/project_096/document_096.qml"),
        QStringLiteral("/fake/path/project_097/document_097.qml"),
        QStringLiteral("/fake/path/project_098/document_098.qml"),
        QStringLiteral("/fake/path/project_099/document_099.qml"),
        QStringLiteral("/fake/path/project_100/document_100.qml"),
    };
}
