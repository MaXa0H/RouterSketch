# 04 · Подготовка компьютера

[← Веб-панель](03-web.md) · [Все главы](README.md) · [Урок по скетчам →](05-sketches.md)

**Чтобы установить RouterSketch или попробовать [готовый пример](../examples/), хватит браузера и Ethernet.** Инструменты ниже нужны, когда вы меняете исходники и хотите собрать новый `.rsk`.

| Путь | Что установить | Когда подходит |
|---|---|---|
| [Готовый файл](#загрузка-на-модем) | Ничего | Быстро проверить устройство |
| [Сборка в Windows](#windows-и-powershell) | Python 3 и Zig 0.13.0 | Написать скетч в любом текстовом редакторе |
| [Arduino IDE 2](#arduino-ide-2-в-windows) | Те же Python и Zig, IDE и платформа Studio из набора | Редактировать и экспортировать скетч в привычной среде |
| [Сборка в Linux](#linux) | Python 3 и Zig 0.13.0 для Linux | Использовать терминал или свой редактор |

**RouterSketch Studio D3 1.4.1** здесь — комплект библиотек, сборщик и платформа для Arduino IDE. Zig нужен как компилятор и компоновщик для процессора MIPS. Код скетча пишется на C++. Python запускает сборку и упаковывает результат. Сборщик использует стандартную библиотеку Python. В Windows можно работать без WSL. Инструменты сборки целой прошивки для скетчей не требуются.

## Подготовьте папку

Скачайте [ZIP репозитория](https://github.com/MaXa0H/RouterSketch/archive/refs/heads/main.zip) и распакуйте в доступную для записи папку. Ниже все команды начинают работу в **`D-Link DSL-2500U`**. Рядом должны лежать

```text
D-Link DSL-2500U/
├── RouterSketch_Studio_D3/
│   ├── build.py
│   ├── Install-Arduino.ps1
│   ├── core/
│   ├── ide/
│   └── tools/
└── examples/
    └── FirstSketch/
        ├── FirstSketch.ino
        ├── FirstSketch.rsk
        └── sketch.yaml
```

Сначала соберите пример без изменений. Так вы отделите ошибки настройки от ошибок в своём коде.

## Windows и PowerShell

1. Установите [Python 3 для Windows](https://www.python.org/downloads/windows/) с поддержкой команды `py -3`. Для проверки примеров использовался Python 3.13.1. После установки откройте новое окно PowerShell.
2. Скачайте именно [Zig 0.13.0 для Windows x86-64](https://ziglang.org/download/0.13.0/zig-windows-x86_64-0.13.0.zip). Распакуйте **весь** архив. Для примеров ниже положите содержимое папки с `zig.exe` в `C:\Tools\zig-0.13.0`. Рядом с программой должна остаться папка `lib`. Если каталог другой, замените путь в первой строке.
3. Откройте папку `D-Link DSL-2500U` в проводнике. В адресной строке введите `powershell` и нажмите Enter. Выполните

```powershell
$zig = 'C:\Tools\zig-0.13.0\zig.exe'
py -3 --version
& $zig version
Test-Path .\RouterSketch_Studio_D3\build.py
```

Должны появиться версия Python 3, `0.13.0` и `True`. Переменная `$zig` действует в текущем окне. Если `zig.exe` уже в PATH, можно задать `$zig = (Get-Command zig.exe).Source`.

### Соберите FirstSketch

```powershell
py -3 -B .\RouterSketch_Studio_D3\build.py .\examples\FirstSketch\FirstSketch.ino --zig $zig --output .\build
Get-Item .\build\FirstSketch.rsk
```

Сборщик напечатает имя, размер и SHA-256. Успешная сборка создаст **`build\FirstSketch.rsk`**. Оригинальный файл из `examples` остаётся на месте. После изменения исходника каждый раз загружайте свежий файл из `build`. Если сборка завершилась ошибкой, там может оставаться предыдущая версия.

## Arduino IDE 2 в Windows

Установка платы выполняется один раз для данной версии Studio. При обновлении Studio или переносе Zig повторите её. Для обычной работы достаточно выбранной платы, COM-порт не нужен.

1. Установите [Arduino IDE 2](https://www.arduino.cc/en/software/), запустите один раз. Посмотрите **Файл → Настройки → Расположение папки скетчей**. Это [Sketchbook](https://support.arduino.cc/hc/en-us/articles/4412950938514-Open-the-Sketchbook-folder). Закройте IDE.
2. В том же PowerShell, где проверены `$zig` и `py -3`, выполните **одну** из команд. Для стандартного каталога «Документы\Arduino» подходит

```powershell
.\RouterSketch_Studio_D3\Install-Arduino.ps1 -Zig $zig
```

Если Sketchbook в другом месте, например `D:\Sketches`, укажите его явно

```powershell
.\RouterSketch_Studio_D3\Install-Arduino.ps1 -Zig $zig -Sketchbook 'D:\Sketches'
```

3. Установщик создаёт или обновляет `hardware\rsstudio\mips` внутри книги скетчей. Строка `Installed RouterSketch Studio D3 in ...` покажет конечный путь. При запрете запуска сценариев можно продолжить через `build.py`.
4. Откройте IDE заново. В **Инструменты → Плата** выберите **RouterSketch Studio D3 (web .rsk)**. Откройте `examples\FirstSketch\FirstSketch.ino`. Убедитесь, что выбрана именно эта плата.
5. Нажмите **Проверить** для поиска ошибок. Затем **Скетч → Экспортировать скомпилированный бинарный файл** (Sketch → Export Compiled Binary). Если интерфейс на английском, ищите эти названия в меню Sketch.
6. В папке скетча откройте `build` и найдите свежий `FirstSketch.ino.rsk`. В разных версиях IDE путь внутри `build` может различаться. Файл `.elf` служебный. Кнопка **Загрузка** и монитор COM для этого маршрута не требуются.

В PowerShell можно найти экспорт по дате

```powershell
Get-ChildItem .\examples\FirstSketch -Recurse -Filter *.ino.rsk | Sort-Object LastWriteTime -Descending
```

Имена `FirstSketch.ino.rsk` у IDE и `FirstSketch.rsk` у сборщика допустимы. Внутреннее имя программы в обоих случаях `FirstSketch`. Если в меню нет платы, [проверьте установку](07-troubleshooting.md#сборка).

## Linux

Установите Python 3 и скачайте [Zig 0.13.0 для Linux x86-64](https://ziglang.org/download/0.13.0/zig-linux-x86_64-0.13.0.tar.xz). Пример рассчитан на архив в `~/Downloads` и Bash, запущенный в `D-Link DSL-2500U`.

```bash
mkdir -p "$HOME/tools"
tar -xf "$HOME/Downloads/zig-linux-x86_64-0.13.0.tar.xz" -C "$HOME/tools"
zig="$HOME/tools/zig-linux-x86_64-0.13.0/zig"
python3 --version
"$zig" version
python3 -B RouterSketch_Studio_D3/build.py examples/FirstSketch/FirstSketch.ino --zig "$zig" --output build
ls -l build/FirstSketch.rsk
```

Для другого процессора ПК возьмите соответствующий архив версии 0.13.0 из [официального списка Zig](https://ziglang.org/download/index.json). В нём же приведены SHA-256 архивов.

## Загрузка на модем

1. Проверьте, что предыдущий скетч сохранён у вас на ПК. Новая загрузка заменит его. Пока отлаживаете, отключите внешние цепи и автозапуск.
2. В [панели RouterSketch](http://192.168.9.1/) выберите только что собранный `.rsk` и нажмите **Загрузить .rsk**. Скетч стартует сразу. В имени скетча ожидается `FirstSketch`.
3. В **Виртуальный Serial** отправьте `p`, затем `z`, `?` и `r` по одной команде. Должны появиться `ticks=0 paused` и затем растущие значения `running`.
4. Нажмите **Остановить** перед сменой проводов. Включайте автозапуск после проверки поведения при старте и остановке.

[Написать и изменить свой скетч →](05-sketches.md) · [Примеры](../examples/) · [Разбор ошибок](07-troubleshooting.md)
