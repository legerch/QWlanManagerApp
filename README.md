[QWlanManagerApp][repo-home] is a _Qt application_ allowing to control interface operations, by providing an UI to the library [QWlanManager][qwlanmanager-repo].

> [!TIP]
> Latest development/pull requests will be committed into `main` branch.  
> Each stable release have their dedicated branch:
> - `1.0.x`: branch `dev/1.0`
> - `1.1.x`: branch `dev/1.1`
> - etc...

**Table of contents :**
- [1. Application details](#1-application-details)
  - [1.1. Features](#11-features)
  - [1.2. Supported platforms](#12-supported-platforms)
- [2. Requirements](#2-requirements)
  - [2.1. C++ Standards](#21-c-standards)
  - [2.2. Dependencies](#22-dependencies)
- [3. How to build](#3-how-to-build)
  - [3.1. CMake Usage](#31-cmake-usage)
  - [3.2. CMake options](#32-cmake-options)
  - [3.3. Translations](#33-translations)
- [4. How to use](#4-how-to-use)
  - [4.1. Application version](#41-application-version)
    - [4.1.1. Compilation time](#411-compilation-time)
- [5. License](#5-license)

# 1. Application details
## 1.1. Features

![doc-ui-app]

This application implements all features available via [QWlanManager library][qwlanmanager-repo], see the associated documentation for more informations.

## 1.2. Supported platforms

Supported platforms and their specific behaviours are those of [QWlanManager library][qwlanmanager-repo], please refer to its documentation.

# 2. Requirements
## 2.1. C++ Standards

This application requires at least **C++ 20** standard

## 2.2. Dependencies

Below, list of required dependencies:

| Dependencies | VCPKG package | Comments |
|:-:|:-:|:-:|
| [Qt][qt-official] | / | Compatible with **Qt6.8** or higher<br>Compatible with **Qt5.15.x** |
| [QWlanManager][qwlanmanager-repo] | / | Included as a git submodule |
| [QLogger][qlogger-repo] | / | Included as a git submodule |
| [ToolBoxQt][toolboxqt-repo] | / | Included as a git submodule |

> [!NOTE]
> Dependency manager [VCPKG][vcpkg-tutorial] is not mandatory, this is only a note to be able to list needed packages

# 3. How to build
## 3.1. CMake Usage

This application use **CMake** as build-system, build it from repository root folder (git submodules must be retrieved first):
```shell
git submodule update --init --recursive
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
Application executable (and its dependencies) will be available in `build/bin/` folder.

## 3.2. CMake options

This application provide some **CMake** build options:
- _Currently no custom CMake options_

## 3.3. Translations

Application translations source files (`.ts`) are available in `src/i18n/` folder, they are compiled during build (only when modified) and embedded into application. Application language is chosen at startup according to system language (english is used if language isn't supported).

To update translations files with new strings from sources (existing translations are kept):
```shell
cmake --build build --target qwlanmanagerapp_lupdate
```

> [!TIP]
> From **Qt Creator**, no need to know the build folder: open the _Locator_ (`Ctrl+K`), type `cm qwlanmanagerapp_lupdate` (or simply `cm lupdate`) then press `Enter`.  
> _Qt Linguist_ is available in Qt installation folder: `<qt-install>/<qt-version>/<compiler>/bin/linguist` (no shortcut is created by Qt installer).

Then open updated `.ts` files with _Qt Linguist_ to translate new strings.

To add a new language, add it to `PROJECT_TRANSLATIONS_LANGUAGES` list in `src/CMakeLists.txt`, then run command above: associated `.ts` file will be created.

> [!NOTE]
> With **Qt5**, this command must be run before building the application: build fails otherwise (`.ts` file missing).  
> With **Qt6**, `.ts` file is automatically created during build if missing.

# 4. How to use
## 4.1. Application version
### 4.1.1. Compilation time

In order to easily check at compilation time application version (to manage compatibility between multiple versions for example), macro `QWLANAPP_VERSION_ENCODE` (defined inside _qwlanapp_global.h_ file) can be used:
```cpp
#if QWLANAPP_VERSION >= QWLANAPP_VERSION_ENCODE(2,0,0)
    // Do stuff for version 2.0.0 or higher
#else
    // Do stuff for earlier versions
#endif
```

# 5. License

This application is licensed under [MIT license][repo-license].

<!-- Anchor of this page -->

<!-- Links of this repository -->
[repo-home]: https://github.com/legerch/QWlanManagerApp
[repo-license]: LICENSE.md

[doc-ui-app]: docs/app-ui.png

<!-- External links -->
[qlogger-repo]: https://github.com/legerch/QLogger
[qt-official]: https://www.qt.io/
[qwlanmanager-repo]: https://github.com/legerch/QWlanManager
[toolboxqt-repo]: https://github.com/legerch/ToolBoxQt
[vcpkg-tutorial]: https://github.com/legerch/develop-memo/tree/master/Toolchains/Build%20systems/VCPKG
