# My_ENet

My_ENet packages the `growtopia enet` implementation as a small reusable library. Its ENet wire behavior is kept from that source; the build layout and the SOCKS5 configuration helper are additive.

## Build

### Windows

With CMake and a C++ compiler installed:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```

### Linux

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

### Android (NDK)

Use the CMake toolchain file included with the Android NDK. This example targets Android API 21 and arm64; change the ABI as needed.

```sh
cmake -S . -B build-android \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a \
  -DANDROID_PLATFORM=android-21 \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build-android -j
```

## Connection example

Direct connection:

```text
enet_connect <server-host> <server-port>
```

SOCKS5 UDP associate without authentication:

```text
enet_connect <server-host> <server-port> <proxy-host> <proxy-port>
```

SOCKS5 username/password:

```text
enet_connect <server-host> <server-port> <proxy-host> <proxy-port> <username> <password>
```

The example opens an ENet connection and exits after the connection event. Application-level Growtopia packets must be supplied by the calling program.

## Library use

Include `<enet/enet.h>` and link the `MyENet::MyENet` CMake target. Call `enet_initialize()` once before creating hosts and `enet_deinitialize()` after destroying them. Configure SOCKS5 before calling `enet_host_connect()`:

```cpp
ENetHost *host = enet_host_create(nullptr, 1, 2, 0, 0);
enet_host_set_socks5_proxy(host, proxyHost, proxyPort, nullptr, nullptr);
```

When authentication is used, pass both username and password. The strings passed to the SOCKS5 helper must remain valid until the host is destroyed. SOCKS5 authentication does not encrypt the TCP control connection.

## Wire compatibility

This library preserves the `enet_1` packet implementation. The helper only fills the SOCKS5 proxy fields already used by that implementation. ENet options such as checksum and compression remain controlled by the application, so set them to match the working client configuration.
