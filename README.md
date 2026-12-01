# Pocketone
A compact midi board that fits into any pocket and still has a lot of features 
![smth no workiy :C](IMAGES/MIDI2.PNG)


Inspiration came from this Repo with brilliant tutorial: [have a look]([https://github.com/SharKingStudios/Starbie/tree/main](https://github.com/KaiPereira/MIDI-Keypad/blob/master/README.md))

# What is this

Pocketone is a project, made for the [Half life](https://halflife.hackclub.com) by Hackclub programm. It is an MIDI keyboard with compact design and lots of features. It can be used to create music inputs for a computer or laptop.

The Board features a Microcontroller, display, buttons, and capacitive sensors in a compact PCB design. It is USB powered and easy to build.

# Project status

The project is half finished but more features and maybe tutorial will come soon.

# Motivation

The main motivation is of course the Half Life (LINK) program by hackclub. It was designed in week three of the project where the task was to create a music PCB. Other than that, I really wanted to design a PCB for a long time now and it definitely won’t be my last one. It was quite som challenge to cook that midi board up and its not nearly finished but im proud of my result.

# Project journaling

Via the [Half life](https://halflife.hackclub.com) by Hackclub programm, several Journal entries have been made either in timelaps form or as written entry to track the project. 

# Assembly

![smth no workiy :C](IMAGES/MIDI_PCB.PNG)
The assembly should be quite beginnerfriendly. The board itself has not many part and is partly prefabricated. All remaining components are easy to be soldered by hand.

# Schematic and components

![smth no workiy :C](IMAGES/MIDI_SCHEMATIC.PNG)
The board is powered by the Waveshare ESP32-S3-ZERO. It provides the power and data connector with an onboard USB-receptacle. The board also features a keyboard in form of capacitive sensors and a small OLED display. Furthermore it has 3 fader sliders and 8 preassure sensor pads. Everything is made possible by an GPIO expander and a MUX.

# PCB

![Lunarbie](IMAGES/MIDI2.PNG)
The PCB is a simple 2 layer PCB. NOthing special about it 

# Firmware

Sadly there is no firmware yet.

# BOM

This is the funding BOM but there is another BOM for all parts and the PCB manufacturing, which is out of budget unfortuenately.

![smth no workiy :C](IMAGES/BOM2.PNG)

### Core components (Funded)
 
| Item | Qty | Supplier | Cost/item | Total | Link | stock |
|:-----|:---:|:---------|----------:|------:|:----:|:---:|
| Waveshare ESP32-S3-Zero | 1 | Waveshare | $5.16 | $5.16 | [AliExpress](https://www.aliexpress.com/item/1005009890203011.html) | 1 |
| MPR121 capacitive touch breakout | 2 | Realpoy Electronic | $3.46 | $6.92 | [AliExpress](https://www.aliexpress.com/item/1005006960928952.html) | |
| 0.96" OLED (SSD1306, I²C) | 1 | YouKeyi Store | $2.78 | $2.78 | [AliExpress](https://www.aliexpress.com/item/1005006141235306.html) | |
| MCP23017 I/O expander | 1 | Silicone Patterned Store | $5.42 | $5.42 | [AliExpress](https://www.aliexpress.com/item/1005009034247985.html) | |
| CD74HC4067M96 16-ch analog mux | 1 | EC-Buying Ali Store | $2.35 | $2.35 | [AliExpress](https://www.aliexpress.com/item/1005009412625122.html) | |
| 74AHCT1G125 level shifter (SOT-23-5) | 1 | ITECH Electronic | $4.40 | $4.40 | [AliExpress](https://www.aliexpress.com/item/1005005936926220.html) | |
| SK6812 Mini-E RGB LED | 1 pack | Venuss 777 Store | $5.08 | $5.08 | [AliExpress](https://www.aliexpress.com/item/1005007863635868.html) | |
| Alps EC11E rotary encoder (with switch) | 1 | DQLZV Official Store | $2.21 | $2.21 | [AliExpress](https://www.aliexpress.com/item/1005007644083514.html) | |
| Kailh Choc V1 switches | 1 pack | BQW Enterprise Store | $8.55 | $8.55 | [AliExpress](https://www.aliexpress.com/item/1005006217606250.html) | |
| Tactile switch 6×6 mm | 1 pack | DNIGEF Electronices Store | $4.19 | $4.19 | [AliExpress](https://www.aliexpress.com/item/1005005292705788.html) | |
| | | | **Subtotal** | **$47.06** | | |
| Estimated shipping | | | | $17.54 | | |
| | | | **Total** | **$64.60** | | |

### Still needed (not funded prob.)
 
| Item | Qty | Supplier | Cost/item | Total | Notes |
|:-----|:---:|:---------|----------:|------:|:------|
| FSR pressure sensor (e.g. FSR402 / RP-C10 thin-film) | 8 | TBD | ~$1.20 | ~$9.60 | Drum pads |
| Bourns PTA slide potentiometer (linear, 10 kΩ) | 3 | TBD (LCSC / Mouser) | ~$1.50 | ~$4.50 | Faders |
| Fader caps | 3 | TBD | ~$0.50 | ~$1.50 | Must fit PTA shaft |
| Encoder knobs (6 mm D-shaft) | 2 | TBD | ~$0.75 | ~$1.50 | |
| Kailh Choc V1 keycaps | 1 pack | TBD | ~$5.00 | ~$5.00 | For the Choc switches |
| Resistor assortment 0805 (10 kΩ, 330 Ω, …) | 1 kit | TBD | ~$3.00 | ~$3.00 | FSR dividers, LED data line |
| Capacitor assortment 0805 (100 nF, 10 µF) | 1 kit | TBD | ~$2.00 | ~$2.00 | Decoupling per IC/LED, bulk cap on 5 V |
| Pin headers + female headers 2.54 mm | 1 set | TBD | ~$2.00 | ~$2.00 | ESP32, MPR121, OLED sockets |
| PCB (JLCPCB, 5 pcs) incl. shipping | 1 | JLCPCB | ~$7.00 | ~$7.00 | |
| Rubber feet | 4 | TBD | ~$0.25 | ~$1.00 | |
| | | | **Subtotal** | **~$37.10** | |

> Case / enclosure and USB-C cable not included.
