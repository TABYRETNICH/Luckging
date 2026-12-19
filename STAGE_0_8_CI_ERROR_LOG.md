# Stage 0.8 — журнал ошибок baseline CI

Это сохранённые диагностические аннотации GitHub Actions, а не полный журнал. Полные журналы конфигурации, сборки и тестов загружены как артефакты GitHub с хранением 30 дней; их ссылки приведены ниже. Попытка загрузить архив в Arena через `gh run download` завершилась `EOF` при переходе на хранилище GitHub Actions, недоступное из текущего окружения. Поэтому полные файлы здесь не воспроизведены и следующие выдержки не следует считать полным списком предупреждений.

## 1. Линковка с поставляемым curl

Запуск: https://github.com/TABYRETNICH/Luckging/actions/runs/50530246968, commit `4a63f35b5e8ba0347ed841b2ac4b305b037b4ea2`. Артефакт: `baseline-linux-logs-50530246968`, ID `17326423933`.

Аннотации шага сборки клиента:

```text
FAILED: [code=1] DDNet
... twitch_chat.cpp ... error: undefined reference to 'curl_easy_perform'
... twitch_chat.cpp ... error: undefined reference to 'curl_easy_recv'
... twitch_chat.cpp ... error: undefined reference to 'curl_easy_send'
collect2: error: ld returned 1 exit status
ninja: build stopped: subcommand failed.
```

Локальная проверка `nm -D ddnet-libs/curl/linux/lib64/libcurl.so` не нашла эти три символа; код `twitch_chat.cpp` их использует. Следующий запуск использовал системные заголовки и библиотеку curl, не выключая Twitch или меняя исходники. Остальные зависимости по-прежнему предпочитаются bundled.

## 2. GoogleMock при системном GoogleTest

Запуск: https://github.com/TABYRETNICH/Luckging/actions/runs/50531357884, commit `474aa0b22de246f8b37406ed2baacd3ecb712345`. Артефакт: `baseline-linux-logs-50531357884`, ID `17327940057`.

```text
FAILED: [code=1] CMakeFiles/testrunner.dir/src/test/score_test.cpp.o
/home/runner/work/Luckging/Luckging/src/test/score_test.cpp:11:10: fatal error: gmock/gmock.h: No such file or directory
ninja: build stopped: subcommand failed.
```

В этом запуске клиент и `everything` собрались, но `run_tests` остановился при компиляции тестов. Далее использована предусмотренная проектом загрузка закреплённых GoogleTest и GoogleMock; последующий запуск тестов успешен.

## 3. Предупреждения успешного запуска

Запуск: https://github.com/TABYRETNICH/Luckging/actions/runs/50532401867, commit `9b43785a3d6b80754bd88ad259f08a2b1d6847cb`. Артефакт: `baseline-linux-logs-50532401867`, ID `17327748471`, доступен до 2027-01-18 по данным API на момент проверки.

- Аннотация: `CMake Warning at CMakeLists.txt:731 (message):` — по соответствующему месту в исходнике bundled Linux FFmpeg не поддерживает декодирование GIF; приоритет системных библиотек и системный FFmpeg предлагаются проектом для этой функции. Точный полный текст находится в `configure.log` артефакта.
- GitHub предупреждает, что `actions/checkout@v4` и `actions/upload-artifact@v4` нацелены на Node.js 20 и принудительно запускаются на Node.js 24.

Этот список ограничен аннотациями, доступными через API; для полного списка предупреждений следует открыть `baseline-logs/` в артефакте запуска.
