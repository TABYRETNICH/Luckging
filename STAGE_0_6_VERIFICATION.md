# Stage 0.6 — сохранение и проверка проекта

Дата: 2026-12-19. Проверка статическая; функции Luckging на этом этапе не добавлялись.

## Git и исходники

- Ветка: `arena/5cf4775c-luckging`; origin: `https://github.com/TABYRETNICH/Luckging.git`. GitHub сообщил `viewerPermission: ADMIN`, до отправки удалённая одноимённая ветка отсутствовала.
- Последний merge: `257b27593e2ba47bfdc4f5c28859d9f96865e59a`, родители: `5de0fc074d42d3563f2f9d2319f53e5fc125397e` (Luckging и аудит) и `521cc654d3709e89b56963168815ae3bf3639525` (BestClient). Проверки `git merge-base --is-ancestor` для базового коммита Luckging `4b5523aff9cd57d70882a01ba0f9f9e7d501044c` и коммита BestClient успешны; обе истории включены. GitHub API вернул те же SHA родителей merge.
- Сравнение дерева merge с BestClient `521cc654...`: только добавлены `AUDIT_STAGE_0.md`, `LUCKGING_README.md` и `PROJECT_CONTEXT.md`; отслеживаемые файлы BestClient не менялись и не удалялись. В корне проверены `CMakeLists.txt`, `src`, `data`, `datasrc`, `LICENSE`, `license.txt`, `.gitmodules` и документы аудита.
- Перед документальным коммитом проверены `git diff -- PROJECT_CONTEXT.md`, содержимое отчёта интеграции и `git diff --check`; `AUDIT_STAGE_0.md` уже отслеживался и не имел изменений. Файлы добавлены в индекс. Создан `460957072df729051b930543a59a7222da40956d` — `docs: finalize Luckging source integration`.
- Рабочее дерево на начало 0.6: изменённый `PROJECT_CONTEXT.md`, неотслеживаемый `STAGE_0_5_INTEGRATION.md`; после первого коммита было чистым. Этот отчёт и дополнение контекста — новые документальные изменения этапа 0.6, фиксируемые отдельным коммитом. Его актуальный SHA определяется по `git rev-parse HEAD`.

## Удалённое сохранение

Обычный `git push origin arena/5cf4775c-luckging` успешно создал ветку GitHub. После отправки `git ls-remote --heads origin arena/5cf4775c-luckging` вернул `460957072df729051b930543a59a7222da40956d`. Через GitHub API проверены сам merge и оба родителя, а blob SHA `PROJECT_CONTEXT.md`, `AUDIT_STAGE_0.md`, `STAGE_0_5_INTEGRATION.md` на ветке совпали с локальными на отправленной вершине. Ветки `main` и другие не отправлялись; force push и PR не выполнялись.

GitHub выдал предупреждение: файл `other-clients/rushie/engine/external/rnnoise/src/rnnoise_data.c` размером 74,39 МБ присутствует в отправленной истории и превышает рекомендуемые 50 МБ. Push принят; переписывание истории и миграция на LFS не выполнялись. Для определения актуальности документов 0.6 необходимо сравнить `git rev-parse HEAD` и `git ls-remote --heads origin arena/5cf4775c-luckging`, а также файлы на текущей удалённой ветке; хеш документа не может заранее включать хеш собственного коммита.

## Подмодуль

`git submodule status --recursive` показал инициализированный `ddnet-libs` на `c0e6703fbcdbe03df2f26875427ec3951ce4ec21`; `git submodule foreach --recursive 'git status --porcelain=v1'` не показал изменений. Gitlink на HEAD совпадает с указанным SHA, `.gitmodules` сохраняет `https://github.com/ddnet/ddnet-libs`; `git ls-remote` подтвердил доступность upstream. Содержимое подмодуля не хранится в объектной базе Luckging: новый клон должен получить его отдельно.

## Инструменты и зависимости

Проверка `command -v` на Linux x86_64: CMake, Ninja, Cargo, rustc, pkg-config отсутствуют. Доступны `/usr/bin/c++` (GCC 12.2.0) и `/usr/bin/python3` (3.11.2). Наличие SDL2, Curl, Freetype, PNG, zlib, Ogg, Opus/Opusfile, SQLite, Vulkan и остальных библиотек не установлено: pkg-config отсутствует, конфигурация CMake не выполнялась. Их перечень и условия зависят от опций `CMakeLists.txt` и `docs/BUILDING.md`; наличие подмодуля само по себе не подтверждает готовность зависимостей.

Нужно установить CMake, Ninja, Rust/Cargo, pkg-config и зависимости соответствующей конфигурации. Точные пакеты зависят от дистрибутива; в `docs/BUILDING.md` для Debian явно упомянут `sudo apt install ninja-build`. Для Vulkan README-варианта необходим Vulkan SDK; установку и оставшиеся зависимости уточнять по официальной документации и сообщениям CMake.

Официальные команды BestClient из корневого `README.md` (представлены для будущего запуска, **не запускались**):

```sh
git submodule update --init --recursive
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DDEV=ON -DVULKAN=ON
cmake --build build --target everything
cmake --build build --target run_tests
```

README также содержит CI-вариант с `-DDOWNLOAD_GTEST=ON` и headless-вариант; подробности и опции — в `docs/BUILDING.md`. Ни конфигурация, ни сборка, ни тесты не запускались. Успех сборки не заявляется.

## Готовность и ограничения

Исходный проект и обе Git-истории сохранены в GitHub на проверенной ветке; это позволяет получить отправленную версию вне текущей сессии при доступе к репозиторию и подмодулю. Перед Stage 1 необходима установка средств сборки, проверка зависимостей и базовая сборка/тесты; целевые платформы дополнительно согласовать. Stage 1 не начат. Прежнее предупреждение об ограничении снимка Arena остаётся актуальным для локальных артефактов, но подтверждённый push защищает отправленные коммиты независимо от снимка.

### Дополнительная независимая проверка

После публикации коммита `80e835c454fc6e1819668947ef722461669dfc8a` (`docs: verify integration persistence`) выполнен отдельный неглубокий клон удалённой ветки в `/tmp/luckging-remote-check`: получен тот же commit, на месте `CMakeLists.txt` и этот отчёт. В клоне успешно выполнена `git submodule update --init --recursive`, получен чистый `ddnet-libs` на `c0e6703fbcdbe03df2f26875427ec3951ce4ec21`. Через GitHub API проверено совпадение blob SHA всех четырёх документов с локальной версией этого коммита. Клон неглубокий; наличие полной истории проверялось отдельно через родителей merge в GitHub API, а не по неглубокому клону. Данное дополнение фиксируется следующим документационным коммитом.
