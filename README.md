# QMLQount Icon Popup

Qt 6.10/QML example application with a reusable modal icon popup. The visual control is QML, and the popup state/timer controller is C++.

## Project Layout

Example application code:

`src/main.cpp` creates the demo application, test data, demo worker thread, C++ controller instance, and QML engine.

`qml/Main.qml` is the demo QML shell. It creates the transparent application window, instantiates the popup, and binds demo values into it.

Reusable/control code:

`qml/components/IconPopup.qml` is the reusable popup control. It renders the icon, optional spinning ring, transparent modal overlay, and bottom information text.

`src/popupcontroller.h` and `src/popupcontroller.cpp` are the reusable C++ controller. They expose popup state/messages to QML and emit toggle signals for rendering updates.

## Building The Example

Configure with an explicit Qt path on macOS:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.10.0/macos -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Or set one of these environment variables before configuring:

```sh
export Qt6_DIR=/path/to/Qt/6.10.0/macos
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

`QT_ROOT` and `QTDIR` are also accepted when `CMAKE_PREFIX_PATH` is not passed.

Run on macOS:

```sh
open build/QMLQountPopup.app
```

On Windows, use the matching Qt kit path:

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH=C:\Qt\6.10.0\msvc2022_64 -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
```

For multi-config generators such as Visual Studio, `--config Debug` selects the build configuration. For single-config generators such as Unix Makefiles or Ninja, `-DCMAKE_BUILD_TYPE=Debug` selects it at configure time.

## Building The Reusable Code

To use the popup in another Qt/QML application, copy these files:

`qml/components/IconPopup.qml`

`src/popupcontroller.h`

`src/popupcontroller.cpp`

Add the C++ controller files to your executable target:

```cmake
qt_add_executable(YourApp
    src/main.cpp
    src/popupcontroller.cpp
    src/popupcontroller.h
)
```

Add the QML control to your QML module:

```cmake
qt_add_qml_module(YourApp
    URI YourApp
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/components/IconPopup.qml
    RESOURCES
        assets/Icon.png
)
```

Expose the controller to QML from your application setup:

```cpp
PopupController popupController;
QQmlApplicationEngine engine;
engine.rootContext()->setContextProperty("popupController", &popupController);
```

Instantiate the popup from QML:

```qml
IconPopup {
    id: iconPopup
    parent: Overlay.overlay
    panelWidth: 900
    panelHeight: 300
    iconSource: "qrc:/qt/qml/YourApp/assets/Icon.png"
    informationText: iconPopup.spinning ? popupController.spinMsg : popupController.idleMsg
    spinning: popupController.spinning

    Component.onCompleted: open()
}
```

If `PopupController` keeps `QML_ELEMENT`, make sure your target can include its header during Qt's generated QML type registration:

```cmake
target_include_directories(YourApp
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)
```

The reusable popup does not depend on the demo worker thread or fake path list in `main.cpp`; those are only example code.
