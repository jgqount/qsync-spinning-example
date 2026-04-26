# QMLQount Icon Popup

Small Qt 6.10/QML example application with a reusable icon popup component. C++ owns the 10-second timer and emits the toggle signal; QML owns the rendering.

## Build

Configure with an explicit Qt path:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.10.0/macos
cmake --build build
```

Or set one of these environment variables before configuring:

```sh
export Qt6_DIR=/path/to/Qt/6.10.0/macos
cmake -S . -B build
cmake --build build
```

`QT_ROOT` and `QTDIR` are also accepted when `CMAKE_PREFIX_PATH` is not passed.

On Windows, use the matching Qt kit path, for example:

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH=C:\Qt\6.10.0\msvc2022_64
cmake --build build --config Release
```

## Reusing The Popup

Copy `qml/components/IconPopup.qml` into another QML project and instantiate it:

```qml
IconPopup {
    id: iconPopup
    parent: Overlay.overlay
    iconSource: "qrc:/assets/Icon.png"
    informationText: spinning ? "Processing..." : "Idle"
    spinning: popupController.spinning

    Component.onCompleted: open()
}
```

The example C++ `PopupController` owns a `QTimer`, toggles every 10 seconds, and emits `toggle(bool spinning)`. The component is pure QML and exposes style and sizing properties for the icon, ring, overlay, panel, and bottom information text.
