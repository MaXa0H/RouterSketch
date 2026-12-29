# 14 скетчей для RouterSketch D3

[О проекте](../readme.md) · [Карта платы](../docs/02-pins.md) · [Установка Studio](../docs/04-setup.md) · [Урок](../docs/05-sketches.md) · [API](../docs/06-api.md)

Начните с **FirstSketch**. В каждом каталоге есть исходник `.ino`, собранный `.rsk` для 1.1.0-rc2 и короткая инструкция с ожидаемым результатом. Откройте название примера, чтобы узнать, какие команды отправлять. В GitHub откройте нужный `.rsk` и выберите **Download raw file** или распакуйте ZIP всего проекта.

## Как попробовать пример

1. Сохраните нужный исходник предыдущей программы на ПК. В [панели](http://192.168.9.1/) отключите автозапуск на время отладки и нажмите **Остановить**.
2. Прочитайте карточку примера. Номера рассчитаны на [стандартную карту](../docs/02-pins.md) без инверсии. Проверьте стартовые уровни. При необходимости меняйте проводку только на выключенной плате.
3. В форме **Загрузить .rsk** выберите файл. Скетч заменит предыдущий и начнёт работать сразу. Откройте **Виртуальный Serial**, отправляйте команды по одной и сравните ответ с описанием.
4. Для возврата к встроенному `Idle` нажмите **Вернуть заводской скетч**. Режим LAN, стартовые уровни и автозапуск проверьте отдельно.

## Без пайки

| Пример | Что делает | Подключение | Скачать |
|---|---|---|---|
| [FirstSketch](FirstSketch/) | Счётчик с командами | Без внешних цепей | [код](FirstSketch/FirstSketch.ino) · [файл](FirstSketch/FirstSketch.rsk) |
| [Idle](Idle/) | Исходный скетч прошивки | Без внешних цепей | [код](Idle/Idle.ino) · [файл](Idle/Idle.rsk) |
| [LanLink](LanLink/) | Состояние кабеля Ethernet | LAN в любом режиме | [код](LanLink/LanLink.ino) · [файл](LanLink/LanLink.rsk) |
| [PinButton](PinButton/) | Счётчик коротких нажатий | Штатная кнопка RESET | [код](PinButton/PinButton.ino) · [файл](PinButton/PinButton.rsk) |
| [LanOut](LanOut/) | Индикатор LAN по команде | Пин 8 · программный LAN | [код](LanOut/LanOut.ino) · [файл](LanOut/LanOut.rsk) |
| [WebCounter](WebCounter/) | Секундомер в браузере | Без периферии · Sketch-Web | [код](WebCounter/WebCounter.ino) · [файл](WebCounter/WebCounter.rsk) |

## Внешние контакты и выходы

| Пример | Что делает | Подключение | Скачать |
|---|---|---|---|
| [Blink](Blink/) | Выход на Status | 4 → GPIO4 | [код](Blink/Blink.ino) · [файл](Blink/Blink.rsk) |
| [ButtonCount](ButtonCount/) | Внешняя кнопка с подавлением дребезга | 4 → GPIO4 · вход | [код](ButtonCount/ButtonCount.ino) · [файл](ButtonCount/ButtonCount.rsk) |
| [InternetOut](InternetOut/) | Второй канал Internet | 6 → Internet 2 · выход | [код](InternetOut/InternetOut.ino) · [файл](InternetOut/InternetOut.rsk) |
| [UsbOut](UsbOut/) | Выход USB на R1 | 7 → USB · выход | [код](UsbOut/UsbOut.ino) · [файл](UsbOut/UsbOut.rsk) |

## Датчик и дисплей

| Пример | Что делает | Подключение | Скачать |
|---|---|---|---|
| [I2cCheck](I2cCheck/) | Отклик устройства I²C | SDA 2 · SCL 3 | [код](I2cCheck/I2cCheck.ino) · [файл](I2cCheck/I2cCheck.rsk) |
| [Lcd1602Test](Lcd1602Test/) | Тест надписи на LCD1602 | SDA 2 · SCL 3 · 0x27 | [код](Lcd1602Test/Lcd1602Test.ino) · [файл](Lcd1602Test/Lcd1602Test.rsk) |
| [LcdUptime](LcdUptime/) | Время работы и анимация на LCD | SDA 2 · SCL 3 · 0x27 | [код](LcdUptime/LcdUptime.ino) · [файл](LcdUptime/LcdUptime.rsk) |
| [Dht11Test](Dht11Test/) | Температура и влажность | DATA 2 · DHT11 · Sketch-Web | [код](Dht11Test/Dht11Test.ino) · [файл](Dht11Test/Dht11Test.rsk) |

Для LCD используйте прилагаемый `Lcd1602.h`. Для двух примеров с сайтом [WebCounter](WebCounter/) и [Dht11Test](Dht11Test/) файлы из `sketch-web/` копируются на устройство отдельно. Для вывода только в Serial сайт не обязателен.

## Что проверено

Все 14 исходников собраны через Studio 1.4.1 с Zig 0.13.0 и через Arduino CLI с платформой `rsstudio:mips:d3`. Готовые файлы в папках получены через `build.py`. Их размеры, заголовки RSK и контрольные суммы проверены. В QEMU для MIPS проверены старт и ответы программ с имитацией обмена с системной службой. Для I²C проверены подтверждение и отказ в подтверждении адреса, для датчика — тестовые данные, для LCD — диагностика отсутствующего экрана. Эмуляция не проверяет распайку, реальные электрические уровни или работу вашей модели дисплея.
