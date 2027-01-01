# drive_controll_terminal

Qt Widgets desktop client for remote-controlling the PiMachine car. The
application connects to the drive daemon (`pirobocar`) over TCP and sends
one-byte drive commands.

## Requirements

- CMake 3.16 or newer;
- a C++17 compiler;
- Qt 6 (preferred) or Qt 5 with the `Widgets` and `Network` modules installed.

## Building

From the repository root:

```sh
cmake -S drive_controll_terminal -B drive_controll_terminal/build
cmake --build drive_controll_terminal/build --config Release
```

The generated binary is `drive_terminal` (`drive_terminal.exe` on Windows). With
multi-config generators (Visual Studio, Xcode) it is placed in a configuration
subdirectory such as `drive_controll_terminal/build/Release/`.

If CMake cannot find Qt, pass the Qt installation prefix explicitly:

```sh
cmake -S drive_controll_terminal -B drive_controll_terminal/build -DCMAKE_PREFIX_PATH=C:/Qt/6.8.0/msvc2022_64
cmake --build drive_controll_terminal/build --config Release
```

The project also opens in Qt Creator as a CMake project.

## Running and deployment

| Platform | How to run |
| --- | --- |
| Linux | `./drive_controll_terminal/build/drive_terminal` (Qt libraries from the system) |
| Windows | `windeployqt --release drive_controll_terminal\build\Release\drive_terminal.exe` puts the required Qt DLLs and plugins next to the executable; copy the MSVC runtime DLLs (`vcruntime140*.dll`, `msvcp140*.dll`) there as well, or run from a Qt/Visual Studio developer prompt |
| macOS | `windeployqt --release drive_terminal.app` and open the bundle |

## Usage

1. Enter the daemon IP address and port (the daemon listens on TCP port
   `2222` in the examples) and press **Connect**. The status label shows
   `Connecting...`, then `Connected` or a connection error.
2. While connected, hold a direction button (**Forward**, **Backward**,
   **Left**, **Right**) to drive; releasing the button sends `machine_stop`.
   **Stop** sends `machine_stop` immediately.
3. Press **Disconnect** to close the connection. Direction and Stop buttons are
   disabled while there is no connection.

Invalid addresses or ports are rejected with an `Invalid address` /
`Invalid port` status message.

## Protocol

Commands are defined in `../drive_protocol/drive_proto.h` and sent as one
byte per command:

| Command | Byte |
| --- | --- |
| `machine_stop` | 0 |
| `machine_backward` | 1 |
| `machine_forward` | 2 |
| `machine_right` | 3 |
| `machine_left` | 4 |

The daemon replies with `"ok"` to every received command; the terminal does
not wait for or display the reply.

## Project layout

| Path | Description |
| --- | --- |
| `CMakeLists.txt` | CMake build definition for the `drive_terminal` target |
| `drive_terminal/main.cpp` | Application entry point, connects `tcp_client` signals and `MainWindow` slots |
| `drive_terminal/mainwindow.{h,cpp,ui}` | Main window: connection controls, direction buttons, status label |
| `drive_terminal/tcp_client.{h,cpp}` | `QTcpSocket` subclass that connects and sends drive commands |
| `drive_terminal/iconnect.h` | Interface for connection-related signals and slots |
| `drive_terminal/imachine_controll.h` | Interface for the machine direction signal |
