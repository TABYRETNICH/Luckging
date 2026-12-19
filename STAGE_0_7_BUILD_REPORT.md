# Stage 0.7 — отчёт о базовой сборке

Дата: 2026-12-19. **Результат: заблокировано окружением; полноценная сборка и тесты не выполнены.** Исходники BestClient не изменялись, функции Luckging не добавлялись.

## Исходное состояние и платформа

- Debian GNU/Linux 12 (bookworm), Linux x86_64; 2 доступных CPU, около 3,8 GiB памяти и 17 GiB свободного места при начале проверки.
- Ветка `arena/5cf4775c-luckging`; перед работой локальный HEAD и `git ls-remote --heads origin arena/5cf4775c-luckging` совпадали: `1e327143aafc605fb9212194cbb0a4f6f3fd5a85`. Рабочее дерево было чистым.
- `git submodule status --recursive`: инициализированный `ddnet-libs` на `c0e6703fbcdbe03df2f26875427ec3951ce4ec21`. `git submodule foreach --recursive 'git status --porcelain=v1'` не показал изменений. URL подмодуля: `https://github.com/ddnet/ddnet-libs`.

## Инструменты и установка

Изначально в PATH не было CMake, Ninja, rustc, Cargo и pkg-config. Найдены GCC C/C++ 12.2.0, Python 3.11.2, Git и `sudo` без пароля. Временная установка из официального PyPI в каталоги вне проекта:

```sh
python3 -m pip install --target /tmp/luckging-build-tools --index-url https://pypi.org/simple --disable-pip-version-check cmake ninja
python3 -m pip install --target /tmp/luckging-pkgconf --index-url https://pypi.org/simple --disable-pip-version-check pkgconf
export PYTHONPATH=/tmp/luckging-build-tools:/tmp/luckging-pkgconf
export PATH=/tmp/luckging-build-tools/bin:/tmp/luckging-pkgconf/bin:$PATH
export PKG_CONFIG_PATH=/usr/lib/x86_64-linux-gnu/pkgconfig:/usr/share/pkgconfig
```

Получены CMake 4.5.1, Ninja `1.13.2.git.kitware.jobserver-pipe-1`, pkgconf 3.0.7. Это временные инструменты; их сохранение между сессиями не гарантируется. Первая попытка `pip install --user ...` остановлена Debian PEP 668; установка `--target` не изменяла системный Python. Первая попытка поставить pkgconf в общий `--target` не установила его исполняемый файл в уже существующий `bin`, поэтому применён отдельный каталог.

`sudo -n apt-get update -o Acquire::Retries=0 -o Acquire::http::Timeout=8 -o Acquire::https::Timeout=8` вернула код 0 **с предупреждениями** о неудачном получении всех индексов Debian (`Connection failed`). Локальных индексов пакетов нет. Источники Debian недоступны из текущего сетевого окружения; устанавливать системные dev-пакеты через apt не удалось. Rust и Cargo отсутствуют. В `cmake/FindRust.cmake` минимум Rust — 1.85.0. Для использования Rust/Cargo и зависимостей Cargo также понадобится доступ к соответствующим источникам; фактическая загрузка пакетов Cargo не проверялась.

## Зависимости по проверенной конфигурации

Изучены `README.md` (Build from source), `docs/BUILDING.md`, `CMakeLists.txt`, `cmake/FindRust.cmake`, `.github/workflows/fast-build.yml` и `Dockerfile`. CMake ищет Curl, Python, Rust/Cargo и SQLite3, а для клиента также PNG, Freetype, Ogg, Opus, Opusfile, SDL2; Vulkan зависит от флага. Дополнительные зависимости зависят от параметров сборки. CMake сообщает название проекта `TClient`, хотя репозиторий BestClient.

В диагностической конфигурации CMake обнаружены Python, Threads, Discord SDK и резервные варианты из дерева/подмодуля для Curl, GLEW, Ogg, Opus, Opusfile, PNG, SQLite3, Wavpack; для zlib CMake также вывел `Found ZLIB: src/engine/external/zlib`, хотя итоговая сводка показала `Zlib not found` — полноценная компоновка не проверена. Не найдены dev-комплекты Freetype, SDL2, OpenGL, OpenSSL Crypto, GTest, DBus; не найдены FFmpeg dev-файлы в первой конфигурации, и CMake автоматически отключил VIDEORECORDER. В кэше диагностической конфигурации VIDEORECORDER остался OFF: для повторной полной проверки использовать свежий каталог или явно проверить опции. Отсутствие OpenSSL Crypto не было выдано как фатальная ошибка Linux-конфигурации; дальнейшее влияние неизвестно.

После установки временного pkgconf поиск `.pc` по `/usr/lib/x86_64-linux-gnu/pkgconfig:/usr/share/pkgconfig` не нашёл `sdl2`, `freetype2`, `libcurl`, `libpng`, `zlib`, `ogg`, `opus`, `opusfile`, `sqlite3`, `vulkan`, `gl`, `dbus-1`. Это результат поиска по указанным путям, а не доказательство отсутствия всех runtime-библиотек. Использование резервных библиотек CMake выше не гарантирует успешную компоновку.

## Выполненные конфигурации

1. Официальная быстрая конфигурация README (с временными CMake/Ninja в PATH):

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DDEV=ON -DVULKAN=ON
```

Завершилась с кодом 1: `cmake/BuildVulkanShaders.cmake:26` — отсутствует `glslangValidator`. До этого выведены предупреждения об отсутствующих FFmpeg и DBus. Конфигурация остановилась до полной итоговой сводки; `build.ninja` не создан.

2. Дополнительная поддерживаемая диагностическая конфигурация без Vulkan, **не эквивалент полной конфигурации README**:

```sh
cmake -S . -B build-no-vulkan -G Ninja -DCMAKE_BUILD_TYPE=Debug -DDEV=ON -DVULKAN=OFF
```

Первый запуск и повтор после установки pkgconf завершились с кодом 1. Фатальные сообщения CMake: отсутствуют Rust/Cargo, Freetype и SDL2. Также показаны отсутствующие OpenGL, GTest и другие зависимости, перечисленные выше. Компилятор смог выполнить CMake-проверки ABI; это не сборка приложения. Финальные успешные конфигурация/генерация не достигнуты.

## Попытки сборки и тестов

```sh
cmake --build build --target everything
cmake --build build-no-vulkan --target run_tests
```

Обе команды завершились кодом 1: `ninja: error: loading 'build.ninja': No such file or directory`, поскольку конфигурации не завершились. Ни полноценная компиляция исходников, ни запуск автоматических тестов не состоялись. GTest тоже не обнаружен; после установки инструментов для тестов можно использовать документированный README вариант `-DDOWNLOAD_GTEST=ON`, если доступна загрузка зависимости.

## Классификация и дальнейшие действия

- **Отсутствующие зависимости/сеть:** Rust/Cargo, dev-пакеты Freetype/SDL2, Vulkan SDK и `glslangValidator`; для полной конфигурации также проверить OpenGL, FFmpeg, DBus, GTest и другие опциональные возможности. Доступ к Debian package mirrors из этого окружения отсутствует.
- **Конфигурация:** без Vulkan отключён соответствующий backend, а CMake автоматически выключил VIDEORECORDER из-за отсутствия FFmpeg; это диагностика, не эквивалент полноценной базовой сборки. Нужен свежий build-каталог с проверкой итоговых флагов и сохранением нужных возможностей.
- **Исходный код:** ошибок компиляции исходников не обнаружено, но сама компиляция не началась; делать вывод об их отсутствии нельзя.

Для окружения с доступом к системным пакетам исходный `.github/workflows/fast-build.yml` использует `sudo apt-get install pkg-config cmake ninja-build libfreetype6-dev libnotify-dev libsdl2-dev libsqlite3-dev libvulkan-dev glslang-tools spirv-tools libavcodec-dev libavformat-dev libavutil-dev libswresample-dev libswscale-dev libx264-dev libpng-dev valgrind gcovr libglew-dev nasm -y`. `Dockerfile` дополнительно перечисляет другие пакеты и установку Rust через rustup; список CI не является гарантией полноты на любой системе. Установить подходящий Rust >= 1.85.0 и Cargo, проверить доступ загрузки Cargo и GTest, при необходимости добавить dev-пакеты по результатам CMake. После этого повторить команды README из чистого каталога, запустить `everything` и `run_tests`, проверить итоговые возможности и зафиксировать результаты. Не начинать Stage 1 до отдельного решения.

Временные `build/`, `build-no-vulkan/` игнорируются Git; их кэши содержат пути в `/tmp` и не предназначены для переноса или фиксации в репозитории. Установленные временные инструменты тоже не коммитятся.
