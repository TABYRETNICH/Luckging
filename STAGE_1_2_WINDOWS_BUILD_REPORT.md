# Stage 1.2 — Windows x64 build and artifact

## Результат

Успешный ручной запуск: https://github.com/TABYRETNICH/Luckging/actions/runs/50610809757  
[Артефакт Luckging-Windows-x64-Release](https://github.com/TABYRETNICH/Luckging/actions/runs/50610809757/artifacts/17360317054) (для загрузки может потребоваться вход в GitHub).  
Проверенный исходный commit: `fed4acd2fc49b5d14ca7bee5d750bb1cc98b5289`. Последующий коммит с этим отчётом и контекстом исходный код сборки не меняет. Артефакт истекает 2027-01-19 10:09 UTC; GitHub указывает размер загружаемого артефакта 68 922 571 байт. Он содержит файл `Luckging-Windows-x64-Release.zip`; SHA-256 **внутреннего ZIP**: `FA4CF8D95738A7B1086774265CF4CDDEC0B29BC2887DB23247EA5620A82D14A8`.

Runner: `windows-2022`, образ `win22 20261213.394.1`, Windows Server 2022 Datacenter build 20348. Компилятор MSVC `19.44.35230.0`, x64; установленный redistributable MSVC `14.44.35112`. CMake, Python 3.12, Rust stable MSVC и рекурсивные подмодули настроены в workflow. Версии инструментов печатаются в логах запуска.

## Сборка и упаковка

- `.github/workflows/windows-build.yml`: Visual Studio 17 2022, `-A x64`, `CLIENT=ON`, `VULKAN=OFF`, `PREFER_BUNDLED_LIBS=ON`, `DOWNLOAD_GTEST=OFF`; Release. Собран именно `game-client`, затем штатный `package_default` BestClient/DDNet. Никакие игровые компоненты не отключались; `DOWNLOAD_GTEST=OFF` касается только загрузки тестовой зависимости. Официальный проектный шаблон Windows packaging — `.github/workflows/release.yml`; доп. сведения — `README.md`, `docs/BUILDING.md`, `CMakeLists.txt`.
- В готовый штатный пакет дополнительно добавлены redistributable DLL x64 MSVC из установленного Visual Studio. Бинарники workflow не подписываются; предупреждения Windows о неизвестном издателе возможны. Автообновление BestClient в этом тестовом пакете не адаптировано к Luckging; **не устанавливайте предложенные обновления** при QA.
- `data/`: 953 файла из исходного `data` посчитаны и сверены с распакованным штатным пакетом по SHA-256. Структурно проверены `DDNet.exe`, `SDL2.dll`, `storage.cfg`, `license.txt`, шрифт и перевод BestClient, изображение интерфейса и каталог шейдеров. Все 990 файлов финального архива после упаковки повторно распакованы и сверены по SHA-256 со staging.
- Статические импорты 33 упакованных EXE/DLL проверены `dumpbin /dependents`: каждый обнаруженный импорт найден в пакете, Windows System32 runner либо относится к системным API-set. Это не проверка всех динамических загрузок, кодеков и разных версий Windows.
- Smoke test из распакованного пакета, с отдельным временным `%APPDATA%`: процесс `DDNet.exe` оставался запущенным 20 секунд, после чего был остановлен. Это не подтверждает успешное отображение окна, отсутствие модальных ошибок, работу OpenGL или интерактивную работоспособность. GUI визуально не проверялся.

### Верхний уровень внутреннего ZIP

Внутри одной директории находятся `DDNet.exe` (клиент), `DDNet-Server.exe`, `bestclient-updater.exe`, `data/`, `storage.cfg`, `license.txt`, `steam_appid.txt`, `config_directory.bat`; инструменты `config_retrieve.exe`, `config_store.exe`, `demo_extract_chat.exe`, `dilate.exe`, `map_convert_07.exe`, `map_diff.exe`, `map_extract.exe`. DLL: `SDL2.dll`, `discord_game_sdk.dll`, `libcurl.dll`, `libfreetype.dll`, `libogg.dll`, `libopus.dll`, `libopusfile.dll`, `libpng16-16.dll`, `libwavpack-1.dll`, `libwinpthread-1.dll`, `sqlite3.dll`, `steam_api.dll`, `zlib1.dll`, `concrt140.dll`, `msvcp140.dll`, `msvcp140_1.dll`, `msvcp140_2.dll`, `msvcp140_atomic_wait.dll`, `msvcp140_codecvt_ids.dll`, `vccorlib140.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`, `vcruntime140_threads.dll`.

## Запуск и QA

1. Открыть страницу Actions и скачать артефакт `Luckging-Windows-x64-Release`. При необходимости распаковать внешний ZIP GitHub, затем полностью распаковать внутренний `Luckging-Windows-x64-Release.zip` в отдельную папку; не запускать EXE прямо из архива и не копировать его отдельно от `data/` и DLL.
2. На Windows x64 с поддержкой OpenGL запустить `DDNet.exe` двойным щелчком. Это тестовая сборка; не запускать автообновление. Возможные предупреждения SmartScreen проверять по политике своей системы, не считать их подтверждением безопасности.
3. `storage.cfg` использует `$USERDIR` и может обращаться к существующим пользовательским данным DDNet/BestClient. Перед запуском создать резервную копию данных; для изолированного теста использовать отдельную учётную запись Windows. Точная процедура GUI QA — `STAGE_1_1_QA_REPORT.md`.
4. Сообщить ОС, GPU/драйвер, масштаб, размеры экрана, результат запуска и приложить скриншоты/логи при проблемах. Успешная сборка и smoke test не заменяют этот ручной тест.

## Ограничения

Нет проверки реального GUI, взаимодействия или игровых сценариев; Vulkan и другие архитектуры не собирались. Проверка зависимостей проводится на системе runner и не доказывает совместимость с каждой конфигурацией Windows. Известное предупреждение Actions: использованные версии нескольких actions объявляют Node.js 20 и выполняются принудительно на Node.js 24. Логи через Arena скачать не удалось из-за ошибки соединения с хранилищем GitHub; результаты, версии и список файлов получены из API аннотаций и статуса workflow.
