# Game Station
Game Station is made up of a display and 4 controllers. The 5 inch IPS display is powered by a esp32 S3, the controllers by a Xiao Seeed esp32C6, which will communicate to each other via esp-now. the display comprises of a esp32 S3 rgb565 driver and the screen. The controllers include 2 sets of D pads (each with 4 buttons), a slider, a small screen and a imu to measure controller tilt.
<img width="1087" height="589" alt="image" src="https://github.com/user-attachments/assets/468669a8-3b51-4231-8b15-723507b3f746" />

## Goal and Purpose 
My Goal and the purpose of the game station is so you can play retro games like Pong but also code your own compatible games. For example you could use the slider for Pong, and the D pads for something like Mario. I also want to integrate the IMU in a useful way, like tilting the controller moves you character side to side for example.

## Iterations
At first I decided I wanted to use batteries to power the controllers. So I created a PCB then did a BOM including the batteries. However once I did the BOM, the batteries were the most expensive thing, costing close to $40, because shipping is expensive. So once I omitted them, I had more money left in budget so I decided I would get more components so I could make 4 controller instead of 2. But losing greater portability, which I didn't mind about. 

## PCB
My final PCB layout has the 0.91 inch oled in the top centre (screen is centred to overall PCB, screen is not centred on breakout board), with the esp32 C6 on the other side. Then I have the capacitors on either side of the screen. Below the screen I have the IMU, so it is almost directly in the middle to give accurate readings. On either side of the IMU, I have the two D pads, these are analog, so whichever button you press, it decreases the voltage output, this was so it didn't use up as many pins on the esp32 C6. Below stretching almost all the way across the PCB is the sliding potentiometer. Below this centred on the middle is the spare pins on the PCB, also the I2C channel. On either side of the spare pins is the resistor for the analog D pad. The PCB file has all 3 versions in editable form if you need it.

<img width="676" height="492" alt="image" src="https://github.com/user-attachments/assets/95673db5-16c0-4f24-a7ec-1d734c01b6db" />
*Final Design

<img width="689" height="552" alt="image" src="https://github.com/user-attachments/assets/59026632-d6ae-484d-b79e-2c4f2fffc115" />
*First Design

## Schematic Diagram 
I did my schematic diagram carefully making sure I wired the components up together. Especially the D pads with them amount of resistors and capacitors they have. Thankfully though when I was changing the PCB layout and getting rid of the batteries, I actually didn't have to change the schematic.

<img width="992" height="654" alt="image" src="https://github.com/user-attachments/assets/aafda7f6-3c4a-4ab4-a8ae-36f869e51bf5" />

## BOM
My bill of materials adds up to quite a lot but is all necessary for the project. All the stuff is within $100 budget as seen below, ordered as of Nov 2026. The below and the BOM.csv file is correct and updated after my order. The old_BOM is the proposed BOM I had before I got funding.


| Item | Qty | Supplier | Cost/item | Total Cost | Link |
| :--- | :---: | :--- | :---: | :---: | :--- |
| Guition ESP32-S3 5 inch screen | 1 | AliExpress | $22.25 | $22.25 | [AliExpress](https://www.aliexpress.com/item/1005006715818797.html) |
| Seeed Studio ESP32c6 | 1 | AliExpress | $35.79 | $35.79 | [AliExpress](https://www.aliexpress.com/item/1005012424312980.html) |
| 6*6*7mm tactile switches | 1 | AliExpress | $1.47 | $1.47 | [AliExpress](https://www.aliexpress.com/item/1005001629177989.html) |
| 10k resistors | 1 | AliExpress | $1.07 | $1.07 | [AliExpress](https://www.aliexpress.com/item/1005006524515359.html) |
| 100nf ceramic capacitors | 1 | AliExpress | $1.42 | $1.42 | [AliExpress](https://www.aliexpress.com/item/32917207284.html) |
| LSM6DS3 IMU | 1 | AliExpress | $5.96 | $5.96 | [AliExpress](https://www.aliexpress.com/item/1005008671494591.html) |
| 75mm Linear faders | 1 | AliExpress | $3.26 | $3.26 | [AliExpress](https://www.aliexpress.com/item/1005006306313902.html) |
| 0.91" I2C display | 1 | AliExpress | $7.72 | $7.72 | [AliExpress](https://www.aliexpress.com/item/1005008640132638.html) |
| Kapton Tape 15mm | 1 | AliExpress | $2.48 | $2.48 | [AliExpress](https://www.aliexpress.com/item/1005012800098863.html) |
| USB C data cable | 1 | AliExpress | $3.31 | $3.31 | [AliExpress](https://www.aliexpress.com/item/1005005933171661.html) |
| USB C Splitter Cable | 1 | AliExpress | $5.70 | $5.70 | [AliExpress](https://www.aliexpress.com/item/1005007411469441.html) |
| Pin Headers | 1 | AliExpress | $1.64 | $1.64 | [AliExpress](https://www.aliexpress.com/item/4000873858801.html) |
| Custom PCB | 1 | JLCPCB | $4.00 | $4.00 | [JLCPCB](https://jlc3dp.com/shopcart/cart) |
| Estimated total shipping | 1 | — | — | $2.60 | — |
| Estimated total  | — | — | — | $98.67 | — |
