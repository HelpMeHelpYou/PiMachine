# PiMachine

Software for a Raspberry Pi based remote-controlled robotic car (4WD).

The repository contains:

- a C++ drive daemon that runs on the Raspberry Pi, drives the motors over GPIO
  and accepts commands over TCP;
- a Qt desktop terminal for controlling the car;
- a shared drive protocol header;
- a DHT11/DHT22 temperature and humidity reader;
- GStreamer scripts for streaming video from two cameras;
- NFS configuration used on the Pi and wiring/design documentation.

## Repository layout

| Path | Description |
| --- | --- |
| `drive_deamon/boost_asio/` | Main drive daemon (`pirobocar`): Boost.Asio TCP server + software PWM over `bcm2835` GPIO |
| `drive_deamon/` | CMake stub / NetBeans project leftovers |
| `drive_controll_terminal/` | CMake project for the Qt GUI client (`drive_terminal`) that sends drive commands |
| `drive_protocol/` | Shared protocol header `drive_proto.h` with the drive command enum |
| `project/` | Early CMake skeleton (`PiCar`) |
| `readDHT/` | DHT11/DHT22 sensor reader in C and logging shell scripts |
| `videosrv/` | GStreamer TCP video server scripts for two cameras |
| `network_fs_config/` | Example `/etc/exports` for NFS and setup notes |
| `docs/` | GPIO pinout tables, UML diagram (`drive_deamon_uml_diagram.xmi`), Raspberry Pi notes |
| `connect.sh`, `connect_local.sh` | SSH helpers to the Pi (public and local network) |
| `installete.sh` | Installs packages on the Pi and clones `raspberry-gpio-daemon` |
| `video_client.sh`, `video_client_local.sh` | GStreamer clients that display the camera stream |

## How it works

```
 Qt terminal (drive_terminal)  --TCP 1 byte-->  pirobocar daemon  --> GPIO PWM --> 4 motors
```

### Drive protocol

`drive_protocol/drive_proto.h` defines the one-byte command sent from the
terminal to the daemon:

```c
enum direction_machine_controll_t {
    machine_stop     = 0,
    machine_backward = 1,
    machine_forward  = 2,
    machine_right    = 3,
    machine_left     = 4
};
```

The daemon reads one byte per command from each client socket and replies
with `"ok"`. For every command it sets the four motors (front right, front
left, rear right, rear left) to `0` or `±100` permille of PWM.

### Drive daemon (`drive_deamon/boost_asio`)

- Entry point: `main.cpp`; listens on TCP port `2222` by default and spawns a
  thread per connected client.
- `presets.*` loads motor pin assignments from an INI file
  (`DEFAULT_CONFIG_PATH` in `config.h`, `/etc/pirobocar/config.ini`).
- `pwm_module.*` / `pwm_motor.*` implement software PWM on GPIO pins using
  the `bcm2835` library.
- `config.ini` holds the pinout for the four motors (`pin1`, `pin2`, `pine`
  per motor). Example from the repository:

```ini
[motors_pinout]
[front_right]
pin1 = 13
pin2 = 20
pine = 16

[front_left]
pin1 = 19
pin2 = 21
pine = 26

[rear_right]
pin1 = 7
pin2 = 8
pine = 9

[rear_left]
pin1 = 10
pin2 = 11
pine = 12
```

Dependencies: Boost (`asio`, `thread`, `program_options`, `property_tree`)
and the `bcm2835` library. The `boost_asio` directory contains a NetBeans
project (`nbproject/`, `Makefile`); the top-level `drive_deamon/CMakeLists.txt`
builds only a placeholder `main.cpp`.

### Qt control terminal (`drive_controll_terminal/drive_terminal`)

Qt Widgets + Network application, built with CMake
(`drive_controll_terminal/CMakeLists.txt`). The CMake project picks Qt 6 if
it is installed and otherwise falls back to Qt 5.

See [`drive_controll_terminal/README.md`](drive_controll_terminal/README.md)
for the detailed build, deployment and usage instructions.

- Enter IP address and port, press **Connect** / **Disconnect**. Address and
  port are validated before connecting; connection errors are shown in the
  status label.
- Direction buttons (**Forward**, **Backward**, **Left**, **Right**) send the
  corresponding command while pressed and `machine_stop` when released;
  **Stop** sends `machine_stop`. Direction controls are enabled only while
  connected.
- `tcp_client` extends `QTcpSocket` and writes a single byte
  (`send_command`); interfaces `iconnect` and `imachine_controll` decouple
  the UI from the network layer.

Build with CMake:

```sh
cmake -S drive_controll_terminal -B drive_controll_terminal/build
cmake --build drive_controll_terminal/build
```

If Qt is not installed in a standard location, pass its prefix via
`-DCMAKE_PREFIX_PATH=<path-to-qt>`, for example on Windows with the default
Qt installation:

```sh
cmake -S drive_controll_terminal -B drive_controll_terminal/build -DCMAKE_PREFIX_PATH=C:/Qt/6.8.0/msvc2022_64
cmake --build drive_controll_terminal/build --config Release
```

Target binary: `drive_terminal`.

### Temperature / humidity sensor (`readDHT`)

`readDHT.c` reads a DHT11, DHT22 or AM2302 sensor on a GPIO pin using
`bcm2835`:

```sh
./readDHT 11 4          # DHT11 on GPIO 4
./readDHT 22 4          # DHT22/AM2302 on GPIO 4
```

`get_value.sh` polls the reader every second; `script.sh` appends a timestamp
and the temperature reading to `log.txt` every 300 seconds. `log.txt` and
`1.txt` contain sample output.

### Video streaming (`videosrv`)

GStreamer-based script pair:

- `cam0.sh` – `/dev/video0`, MJPEG 1600x1200 @ 15 fps, TCP server on port `6789`.
- `cam1.sh` – `/dev/video1`, YUY2 160x120 @ 15 fps, TCP server on port `6790`.
- `videosrv.sh` – starts both scripts in the background via `start-stop-daemon`.
- `video_client*.sh` – client side:

```sh
gst-launch-1.0 tcpclientsrc host=192.168.1.38 port=6789 \
  ! videoparse height=120 width=160 format=GST_VIDEO_FORMAT_YUY2 \
  ! autovideosink
```

`video_client.sh` uses the public address, `video_client_local.sh` the local
one.

### Raspberry Pi setup helpers

- `connect.sh` – SSH to the Pi through the public address (port `22222`).
- `connect_local.sh` – SSH to `192.168.1.38` (port `22222`).
- `installete.sh` – installs `vim`, `gstreamer`, `cmake`, `telnet`, `iperf`
  and clones `raspberry-gpio-daemon`.
- `network_fs_config/exports` – sample NFS export for `192.168.67.0/24`;
  `notes.txt` lists `rpcbind` / `nfs-common` enable commands.

## Documentation

- `docs/header.txt` – Raspberry Pi header to L293 car driver pin mapping.
- `docs/header_4wd_RaspPi3.txt` – 4WD driver signals on Raspberry Pi 3 headers.
- `docs/drive_deamon_uml_diagram.xmi` – UML model of the drive daemon.
- `docs/Raspberry-Pi-GPIO-Layout-Model-B-Plus-rotated-2700x900.png` – GPIO layout.
- `docs/raspeberry_dairy.txt` – Raspberry Pi notes (Russian).

## Notes and known quirks

- The default port is defined inconsistently: `DEFAULT_PORT` in
  `drive_deamon/boost_asio/config.h` is `9001`, while `main.cpp` falls back
  to `2222` when the option is not given.
- The top-level `drive_deamon` CMake target does not build the real daemon
  sources; the full daemon lives in `drive_deamon/boost_asio/` and is built
  with the NetBeans-generated `Makefile` / `nbproject`.
- Build artifacts (CMake caches, object files, binaries, editor backups) are
  ignored by `.gitignore` and are not tracked.
- Many files are stored with different line endings, so a fresh checkout on
  Windows may show some files as modified in `git status`.
- `project/` is only a stub (`PiCar.c` returns 0).
