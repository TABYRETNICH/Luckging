# Stage 0.8 — GitHub Actions baseline build

Дата: 2026-12-19. **Результат: сборка клиента, `everything` и `run_tests` прошли** в GitHub Actions для OpenGL-конфигурации; это не проверка Vulkan и не запуск графического приложения.

## Подтверждённый запуск

- Запуск: https://github.com/TABYRETNICH/Luckging/actions/runs/50532401867; событие `push`, job `baseline-linux`, статус `success`.
- Проверенный commit: `9b43785a3d6b80754bd88ad259f08a2b1d6847cb`; исходный BestClient — `521cc654d3709e89b56963168815ae3bf3639525`. Рабочая ветка `arena/5cf4775c-luckging`.
- GitHub API подтвердил успех checkout и рекурсивной проверки подмодулей, установки зависимостей и Rust, конфигурации, сборки `game-client`, сборки `everything`, `run_tests` и загрузки артефакта. `ddnet-libs` закреплён на `c0e6703fbcdbe03df2f26875427ec3951ce4ec21`.
- Полный журнал: артефакт `baseline-linux-logs-50532401867`, ID `17327748471`, в указанном запуске; содержит `submodules.log`, `apt-update.log`, `apt-install.log`, `versions.log`, `configure.log`, `features.log`, `client-build.log`, `everything-build.log`, `tests.log`. GitHub API указал срок до 2027-01-18. Попытка скачать архив в Arena завершилась EOF на внешнем хранилище Actions; результаты проверены через API статусов и аннотаций. Число тестов по доступным аннотациям не установлено. Исторические ошибки и ссылки на их артефакты сохранены в `STAGE_0_8_CI_ERROR_LOG.md`.
- `run_tests` — цель проекта, зависящая от C++ и Rust тестов в этой конфигурации (`CMakeLists.txt`); шаг завершился успешно. Это не подтверждение ручных, сетевых или графических тестов.

## Runner и инструменты

Фактически выведено в аннотации успешного запуска:

| Компонент | Версия |
|---|---|
| ОС | Ubuntu 24.04.5 LTS, runner `ubuntu-24.04` |
| GCC / G++ | 13.3.0 (Ubuntu 13.3.0-6ubuntu2~24.04.1) |
| CMake | 3.31.6 |
| Ninja | 1.13.2 |
| rustc | 1.100.1 (20ddd0171 2026-11-25), stable |
| Cargo | 1.100.1 (3acc79c0c 2026-11-05) |
| Python | пакет python3 3.12.3-0ubuntu2.1 |
| pkg-config | пакет 1.8.1-2build1 |

Фактически выбираемые бинарники CMake/Ninja отличаются от версий пакетов apt (3.28.3 и 1.11.1); выше приведены версии реально выполненных команд. Точные версии и вывод всех инструментов также сохраняются в `versions.log`.

## Системные зависимости

Workflow выполнил успешный `apt-get install -y` следующих пакетов (названия взяты из `.github/workflows/fast-build.yml`, `Dockerfile`, `CMakeLists.txt`/Find-модулей и требований тестов):

```text
build-essential cmake ninja-build pkg-config python3 git
libfreetype6-dev libnotify-dev libsdl2-dev libsqlite3-dev
libavcodec-dev libavformat-dev libavutil-dev libswresample-dev libswscale-dev libx264-dev
libpng-dev libglew-dev libcurl4-openssl-dev libogg-dev libopus-dev libopusfile-dev
libwavpack-dev libssl-dev zlib1g-dev libgl1-mesa-dev libdbus-1-dev libpulse-dev libgtest-dev
```

GitHub-аннотация зафиксировала версии пакетов: build-essential 12.10ubuntu1; cmake 3.28.3-1build7; ninja-build 1.11.1-2; pkg-config 1.8.1-2build1; git 1:2.56.1-0ppa1~ubuntu24.04.1; libcurl4-openssl-dev 8.5.0-2ubuntu10.17; libsdl2-dev 2.30.0+dfsg-1ubuntu3.1; libsqlite3-dev 3.45.1-1ubuntu2.12; libgtest-dev 1.14.0-1; libglew-dev 2.2.0-4build1; libgl1-mesa-dev 25.2.8-0ubuntu0.24.04.5; libpng-dev 1.6.43-5ubuntu0.7; libssl-dev 3.0.13-0ubuntu3.18; zlib1g-dev 1:1.3.dfsg-3.1ubuntu2.3; libdbus-1-dev 1.14.10-4ubuntu4.2; libpulse-dev 1:16.1+dfsg1-2ubuntu10.1; libnotify-dev 0.8.3-1build2; libogg-dev 1.3.5-3build1; libopus-dev 1.4-1build1; libopusfile-dev 0.12-4build3; libwavpack-dev 5.6.0-1build1; libx264-dev 2:0.164.3108+git31e19f9-1; FFmpeg dev-пакеты libavcodec, libavformat, libavutil, libswresample, libswscale — 7:6.1.1-3ubuntu5. Для `libfreetype6-dev` аннотация `dpkg-query` не показала версию; установка соответствующего аргумента apt завершилась успешно, точная установленная реализация должна быть уточнена по `apt-install.log`/`versions.log` артефакта.

## Конфигурация и команды

Конфигурация на проверенном commit:

```sh
multiarch=$(gcc -print-multiarch)
cmake -S . -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DVULKAN=OFF \
  -DPREFER_BUNDLED_LIBS=ON -DCLIENT=ON \
  -DDOWNLOAD_GTEST=ON -DCMAKE_DISABLE_FIND_PACKAGE_GTest=TRUE \
  "-DCURL_LIBRARY=/usr/lib/$multiarch/libcurl.so" \
  "-DCURL_INCLUDEDIR=/usr/include/$multiarch"
cmake --build build --target game-client
cmake --build build --target everything
cmake --build build --target run_tests
```

Ограничено двумя параллельными задачами для CMake и Cargo. Проверяются существование `build.ninja`, `CLIENT=ON` и `VIDEORECORDER=ON`. Опция `CMAKE_DISABLE_FIND_PACKAGE_GTest=TRUE` отключает только поиск системного GTest, **не тесты**: вместе с `DOWNLOAD_GTEST=ON` она включает проектный путь с закреплённой версией GoogleTest и GoogleMock, необходимыми `score_test.cpp`. Отключения клиента или других обязательных компонентов нет.

`PREFER_BUNDLED_LIBS=ON` сохранён, но для curl сделано явное исключение: комплектная Linux-заглушка не содержит три требуемых Twitch Chat символа. Системные библиотека и заголовки curl использованы совместно. Это отличие от первой, неудачной конфигурации принципиально: **сборка исключительно с bundled curl не прошла**.

## Ошибки и предупреждения

- Первые запуски завершились ошибкой компоновки `curl_easy_perform`, `curl_easy_recv`, `curl_easy_send` при bundled curl. Исправление ограничено выбором полной системной библиотеки; исходники BestClient не менялись.
- Следующий запуск успешно собрал клиент и `everything`, но тестовый target не собрался из-за отсутствия `gmock/gmock.h` при использовании системного GTest. Проектный вариант загрузки GTest/GMock устранил проблему; в успешном запуске тесты прошли.
- На успешной конфигурации CMake сообщил предупреждение в строке 731: bundled Linux FFmpeg без GIF-декодирования. Флаг VIDEORECORDER включён, но поддержка GIF не подтверждена и по этому предупреждению отсутствует. Это не полностью идентично сборке с полным системным FFmpeg.
- GitHub отметил устаревание Node.js 20 у используемых версий checkout/upload-artifact и принудительный запуск на Node.js 24. Полный список возможных предупреждений следует проверять в артефакте; Arena не смогла загрузить архив из внешнего хранилища.

## Область проверки и дальнейшие действия

Проверены Linux x86_64, Release-клиент, цель `everything` и автоматические тесты в заданном OpenGL-варианте. Vulkan отключён и **не проверен**; запуск клиента в графической среде и остальные платформы не проверялись. Стабильный Rust и версии системных пакетов могут измениться в будущих запусках; для строгой воспроизводимости следует отдельно закрепить окружение.

Workflow `.github/workflows/baseline-build.yml` запускается при push в рабочую ветку и допускает `workflow_dispatch`; оба типа событий были действительно поставлены GitHub в очередь. Текущие настройки оставляют журналы как артефакты на 30 дней. Stage 1 не начат.
