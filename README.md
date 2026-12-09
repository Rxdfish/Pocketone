# Pocketone
A compact midi board that fits into any pocket and still has a lot of features 

based of https://github.com/KaiPereira/MIDI-Keypad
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


### Hand soldering/ bought separately

| Ref | Qty | Part | Footprint | Supplier | Cost | Link | Done | funding |
|:----|:---:|:-----|:----------|:---------|-----:|:----:|:----:|:---:|
| U5 | 1 | Waveshare ESP32-S3-Zero | Waveshare ESP32-S3-Zero | Funduino | $5.16 |  | x | no |
| U2, U3 | 2 | MPR121 capacitive touch breakout | Adafruit MPR121 STEMMA QT | Amazon  | $14.99 |  | x | no |
| U1 | 1 | 0.96" OLED 128×64, I²C (SSD1306) | Display_128x64_096_I2C | keycapsss | $5.90 | [Keycapss](https://keycapsss.com/keyboard-parts/parts/168/0.96-oled-lcd-display-128x64-ssd1306-i2c?search=0.96%22%20OLED%20128%C3%9764)  | x | Yes |
| D1–D12 | 12 | SK6812 MINI-E RGB LED | 3.2×2.8 mm reverse mount | keycapsss | $6.80 | [Keycapss](https://keycapsss.com/keyboard-parts/parts/114/sk6812-mini-e-rgb-smd-led) | x | Yes |
| ENC1, ENC2 | 2 | Alps EC11E rotary encoder with switch, 20 mm shaft | EC11E vertical H20mm | keycapsss | $2.21 | [Keycapss](https://keycapsss.com/keyboard-parts/parts/59/rotary-encoder-with-switch-ec11?search=Alps%20EC11E%20rotary%20encoder%20with%20switch) | x | Yes |
| SW1–SW3 | 3 | Kailh Choc V1 switch | Kailh Choc low-profile | keycapsss | $6.90 | [Keycapss](https://keycapsss.com/Kailh-Low-Profile-Choc-Switches-V1/KC10034-WH) | x | Yes |
| SW4–SW8 | 5 | Tactile switch 6×6 mm, THT | SW_PUSH_6mm | --- | $0.00 |  | source | no |
| RV1–RV3 | 3 | Bourns PTA4543 slide pot, 45 mm, 10 kΩ linear (e.g. PTA4543-2015DPB103) | PTA4543 single slide | TBD  | ~$0.00 | | ebay | no |
| C17 | 1 | 470 µF electrolytic, ≥10 V, Ø8 mm, 3.5 mm pitch | CP_Radial_D8.0mm_P3.50mm | TBD | ~$0.00 | | source | no |
| J1–J5, J7–J9 | 8 | FSR402 force sensor (solder pads on PCB) | FSR402_Pad_22mm | TBD | ~$0.00 | | ebay | no |

### non soldering parts

| Item | Qty | Est. cost | Done | funding | link |
|:-----|:---:|----------:|:----:|:---:|:---:|
| Kailh Choc V1 keycaps (for SW1–SW3) | 3 | $2.90 | x | Yes | [Keycapss](https://keycapsss.com/Kailh-Low-Profile-Keycaps-Blank-for-Choc-Switches/KC10225-1U-BK) |
| Encoder knobs (6 mm D-shaft) | 2 | ~$0.00 | ebay | no | |
| Fader caps (Bourns PTA) | 3 | ~$0.00 | ebay | no | |
| Female headers 2.54 mm (if modules are socketed) | 1 set | ~$3.80 | x | no | |
| PCB + assembly (JLCPCB, 5 pcs) incl. shipping | 1 | ~$37 | x | Yes | |
| Rubber feet | 4 | ~$1.00 | | | |

### JLPCB Assembly with PCB

| Ref | Qty | Value / Part | Footprint | JLC Part # | Type | Done |
|:----|:---:|:-------------|:----------|:-----------|:----:|:----:|
| C1–C16, C18, C19 | 18 | 100 nF 50 V X7R (YAGEO CC0805KRX7R9BB104) | 0805 | C49678 | Basic | x |
| R1–R8 | 8 | 10 kΩ 1 % (UNI-ROYAL 0805W8F1002T5E) | 0805 | C17414 | Basic | x |
| R9 | 1 | 330 Ω 1 % (UNI-ROYAL 0805W8F3300T5E) | 0805 | C17630 | Basic | x |
| R10, R11 | 2 | 4.7 kΩ 1 % (UNI-ROYAL 0805W8F4701T5E) | 0805 | C17673 | Basic | x |
| F1 | 1 | Polyfuse 750 mA hold / 1.5 A trip, 6 V (BHFUSE BSMD1206-075-6V) | 1206 | C883127 | Extended | x |
| U4 | 1 | 74AHCT1G125GV level shifter | SOT-23-5 | C52140417 | Extended | x |
| U6 | 1 | MCP23017-E/SO I/O expander | SOIC-28W | C47023 | Extended | x |
| U7 | 1 | CD74HC4067M96 16-ch analog mux | SOIC-24W | C496123 | Extended | x |
 
> JLCPCB charges a one-time fee of ~$3 per unique Extended part (4–5 parts here).

> Case / enclosure and USB-C cable not included.

