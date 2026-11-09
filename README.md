# ClusterHMI

## Overview

ClusterHMI is a multi-framework automotive HMI workspace.

Supported HMI implementations:

- Qt HMI
- Lua HMI
- Unity HMI

The root CMake build controls which HMI projects are enabled.

---

## Project Structure

```text
ClusterHMI/
│
├── CMakeLists.txt
│
├── app/
│
├── qt_hmi/
│
├── lua_hmi/
│
├── unity_hmi/
│
└── README.md
```

---

## Supported Platforms

| Platform | Definition |
|----------|------------|
| Windows | OS_WINDOWS |
| Linux | OS_LINUX |
| QNX | OS_QNX |

Unsupported platforms will stop configuration with a fatal error.

---

## Global Build Variables

### Build All HMIs

```cmake
option(HMI_BUILD_ALL \"Build all HMI projects\" OFF)
```

### Enable Qt HMI

```cmake
option(ENABLE_QT_HMI \"Build Qt HMI\" OFF)
```

### Enable Lua HMI

```cmake
option(ENABLE_LUA_HMI \"Build Lua HMI\" ON)
```

### Enable Unity HMI

```cmake
option(ENABLE_UNITY_HMI \"Build Unity HMI\" OFF)
```

---

## Build Examples

```cmd
cmake -B build -DENABLE_LUA_HMI=ON
cmake --build build
```

```cmd
cmake -B build -DENABLE_QT_HMI=ON
cmake --build build
```

```cmd
cmake -B build -DENABLE_UNITY_HMI=ON
cmake --build build
```

```cmd
cmake -B build -DHMI_BUILD_ALL=ON
cmake --build build
```
