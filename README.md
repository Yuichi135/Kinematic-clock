# Kinematic Clock
A kinematic clock HEAVILY inspired by the ClockClock 24 by [Humans since 1982](https://www.humanssince1982.com/en-eu). I started this project because I thought the clock was very cool, but found the price outrageous. And it seemed like a fun hobby project.

It consists of a 8x3 grid, made out of 24 individual clocks. Together they coordinate movements to display time in the 24 hour format. To make this possible I designed a module responsible for 4 sub-clocks.

![img1](/images/digital%20mode.gif)

## Hardware
This kinematic clock consists out of 2 parts, the controller (master) and the modules (slaves). The controller en modules are connected via daisy chained I2C bus

### Module
A module consists of RP2040 microcontroller, 2 AX1201728SG (x12.017) quad drivers, 4 BKA30D-R5C, 5 way dip switch & LED. 6 identical modules are used in the final fixture so I designed a PCB.

See schematic for more details.

##### Motor
Each sub-clock needs to be able to operate their hands independently on the same axis. This would be possible by using 2 separate motors and designing a gearing system resulting in 2 output shafts inside each other like [this one](https://mcuoneclipse.com/2019/08/25/diy-stepper-motor-clock-with-nxp-lpc845-brk/). 
OR one could buy an existing dual shaft motor, one which look suspiciously like the ones HS1982 use and fit perfectly within this project.

These are dual shaft motors used in cars. HS1982 probably use VID28-05 steppers, but these are hard to come by. The BKA30D-R5C is almost identical to the VID28-05, only differing slightly by specs. Luckily these are easier to find. Note that the R5C (continuous) variant is used, the regular R5 has stops (which can be removed but are tedious).

Each BKA30D unit has 2 internal steppers. These can be directly connected to the microcontroller, but this would take a lot of GPIO pins, would stress them, and microstepping would not be possible. To solve all of this a dedicated driver is used, AX1201728SG or VID6606 were a good match (they are functionally identical). These are quad stepper drivers, able to power 2 BKA30D units. The AX1201728SG was used due to availability.

##### Microcontroller
With 4 BKA30D motors in mind an appropriate microcontroller was needed. I landed on the Raspberry Pi Pico (RP2040) due to the available pins, price, availability and it's supposed support for 8 up to stepper motors using the [FastAccelStepper library](https://github.com/gin66/FastAccelStepper) (it did not, I was unable to use both PIO blocks).

#### Schematic
![Schematic](docs/PCB/Schematic%20v0.2.png)

#### PCB
Note: when designing the footprint of the BKA30D motors, I forgot that the motor would be mounted on the back of the PCB, causing it to no longer fit the intended way. The PCB is still usable by flipping the direction internally and by snapping off the mounting pins of the motors.
![PCB layout](docs/PCB/PCB%20layout%20v0.2.png)

### Controller
The controller is responsible to control every module. There were a few requirements:
1. WiFi, for the user interface & time
2. I2C, to communicate to each module
3. Access point (SoftAP) mode, to setup WiFi

Many microcontrollers match these requirements, I had a spare ESP32 so that one was used.

### Power
The whole system runs on a 5V bus due to the motors. The microcontrollers have their own onboard regulators.

| Component            | Estimated max current |
| -------------------- | --------------------- |
| Motors (96 coils)    | 1.7 A                 |
| 6x Raspberry Pi Pico | 0.6 A                 |
| 1x ESP32             | 0.5 A                 |
|                      |                       |
| Total                | ~2.8 A (~14 W)        |

About 5V 2.8A is needed on worst case. I preferred a simple USB C connector. I found Adafruit HUSB238 USB C PD breakout board. This supports up to 5V 3A, which should be enough for this setup.

## Housing & hands
Ideally a aluminium block would have been CNC'd for the backboard, but this was very much not in the budget. For that reason a panel of MDF was used. To carve the sub-clock recesses using a CNC would have been very cool, but also expensive. That is why the backboard was manually carved using a router and various 3D-printed templates. Afterwards the housing was spray painted white.
I experimented with making the housing out of forged carbon fiber by compression molding it, but unfortunately I lacked the clamping force or the specific gear to make this possible. Maybe in the future I'll make the hands out of carbon fiber.

Furthermore the hands and mounting were also 3D-printed.

# Current build
This is the backside of the fixture, **without the controller**.
![Back](/images/kinematic%20clock%20back.png)


![Analog mode](/images/digital%20to%20analog%20mode.gif)