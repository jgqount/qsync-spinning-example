# QMLQount Splash Modal

Small Qt 6.10/QML example application with a reusable splash modal component.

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

## Reusing The Modal

Copy `qml/components/SplashModal.qml` into another QML project and instantiate it:

```qml
SplashModal {
    id: splash
    anchors.fill: parent
    iconSource: "qrc:/assets/Icon.png"
    informationText: "Loading application data..."
}

// Emits the component signal and flips visibility.
splash.toggle()
```

The component is pure QML. It exposes style and sizing properties for the icon, ring, overlay, panel, and bottom information text.
