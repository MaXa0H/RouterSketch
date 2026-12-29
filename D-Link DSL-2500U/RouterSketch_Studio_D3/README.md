# RouterSketch Studio D3 1.4.1

[Подготовка ПК](../docs/04-setup.md) · [Первый проект](../docs/05-sketches.md) · [API](../docs/06-api.md) · [Примеры](../examples/)

Сборщик скетчей для RouterSketch 1.1.0-rc2 на DSL-2500U/BRU/D D3. Нужны Python 3 и распакованный Zig 0.13.0. В комплекте нет исполняемых файлов самого компилятора.

| Файл | Назначение |
|---|---|
| [build.py](build.py) | Собрать один `.ino` в готовый `.rsk` из командной строки |
| [Install-Arduino.ps1](Install-Arduino.ps1) | Установить платформу в папку скетчей Arduino IDE 2 для Windows |
| [core/](core/) | Заголовки API, реализация функций и код запуска |
| [ide/](ide/) | Настройки платы и команды сборки для Arduino |
| [tools/pack.py](tools/pack.py) | Упаковка программы с ограничением 32 КиБ |

В PowerShell **из этой папки** можно выполнить

```powershell
py -3 -B .\build.py ..\examples\FirstSketch\FirstSketch.ino --zig 'C:\Tools\zig-0.13.0\zig.exe' --output ..\build
```

В результате появится `../build/FirstSketch.rsk`. Передайте его в [панель](../docs/03-web.md). Для программирования устройства по сети не требуется устанавливать на него Python или Zig.

Авторский код RouterSketch распространяется по [MIT](../LICENSE). Сохраняйте также уведомление в [inttypes.h](core/inttypes.h).
