# Pulse and Speed Counter

A battery counter for machines and meters that you can print and build yourself. It counts pulses from a contact, a magnet switch or a proximity sensor, and reports the count, the rate, the speed and whether the machine runs.

| The counter, and the bracket with a proximity sensor | Battery pack tipped out to charge |
|---|---|
| ![The counter in its case, beside the printed bracket that holds a proximity sensor](docs/images/closed.png) | ![The battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 84 × 75 × 24 mm.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## Contents

[What it is for](#what-it-is-for) · [How it fits together](#how-it-fits-together) · [Choosing the sensor](#choosing-the-sensor) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Firmware](#loading-the-firmware) · [Putting it together](#putting-it-together) · [Fitting it](#fitting-it-to-the-machine) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery) · [Outdoor version](#outdoor-version-with-a-solar-panel) · [Limits](#limits) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## What it is for

- **Counts** pieces, strokes, turns, litres or anything else that gives a pulse. It keeps counting while the rest of the chip sleeps.
- **Works out the rate and the speed,** in units per minute and turns per minute.
- **Tells you when the machine starts and stops,** normally within a few seconds of the second pulse, and some minutes after the last one.
- **Keeps the total** through a restart. [What can be lost](#limits).
- **Runs for most of a year on one charge.** The battery pack snaps out and charges from a USB charger. [More below](#battery).
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

**Industries:** factories and workshops, packaging, printing, textiles, food and drink, farms, water supply and building services. Examples are a press, a conveyor, a loom, a fan, a filling line, or a water meter with a pulse output.

```mermaid
flowchart LR
  M[Machine or meter] -- pulses --> S[Pulse counter]
  S -- LoRa --> R[Home receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- Wi-Fi --> B[Boodskap]
  G --> B
```

> [!CAUTION]
> **What it must not be used for**
> - **Protecting people or machines.** Reports take minutes and can be lost. It is no emergency stop, overspeed trip, guard switch, zero-speed switch or lift control, and "not running" on a screen never means that a machine is safe to touch.
> - **Explosive areas.** It is not certified for places with explosive gas, vapour or dust, such as fuel stores, paint booths, flour and grain dust, mines or sewers.
> - **Mains or high voltage.** The contact input takes no voltage at all, and the sensor input 5 to 30 V DC. An electrician does any work inside an electrical cabinet.
> - **Gas meters' insides, and other people's meters.** Never put wires or a magnet switch into a gas meter's housing. Connect to a meter only through the pulse output its maker made for this, with the permission of the owner or the utility.

## How it fits together

![Cutaway of the counter beside a machine: a proximity sensor on its bracket looks at the bolts of a wheel](docs/images/cutaway.png)

![Exploded view of the counter with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model and show the version with the [circuit board](#circuit-board). You can also [wire it by hand](#wiring). Small details on the bought boards are simplified, and screws and most wires are left out. The wheel stands for your machine, and its guard is not drawn.

## Choosing the sensor

The counter has two inputs. **Use only one of them.**

| You have | Input | Good for |
|---|---|---|
| A meter or machine with a **dry contact**, or an open collector output without any voltage of its own | CONTACT | Water meters, relay contacts, cycle counters |
| A **magnet switch** (MC-38) and a magnet on something that moves slowly | CONTACT | Doors, arms, slow wheels |
| A **proximity sensor**, or another sensor with its own 5 to 30 V DC supply | 5-30V | Shafts, gears, conveyors, presses. It looks at an existing bolt head, so nothing has to be fixed to the moving part |

The 5-30V input is separated from the rest by an optocoupler. That keeps out noise and lets the machine's supply stay apart from the battery. It is made for supplies up to 30 V DC. It is not a safety barrier against mains.

**How fast.** About 50 pulses a second as delivered, if each pulse is followed by a pause of at least 5 ms. With `debounce_ms` at 2 it is about 100 a second. These are calculated from the circuit and tested in a simulation. It is not made for encoders with hundreds of pulses in a turn.

## Parts and cost

About **₹2,300** for one counter with a magnet switch, or **₹2,450** with a proximity sensor, before delivery. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The receiver is separate and costs about ₹3,100. One receiver serves all your sensors. The list is for the hand-wired version. The [circuit board](#circuit-board) and its small parts come on top, and we have no price for them yet.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| **Either** an inductive proximity sensor, M12, NPN, 6 to 36 V, such as LJ12A3-4-Z/BX ([Robocraze](https://robocraze.com/products/lj12a3-4-z-bx-npn-24v-approach-sensor-inductive-proximity-switch), [iFuture](https://ifuturetech.org/product/3d-printer-lj12a3-4-z-bx-lj12a3-4-z-lj12a3-inductive-proximity-sensor-detection-switch-three-wire-npn-npn-dc6-36v4mm-button-normally-open)) | 159 |
| **or** an MC-38 magnet switch ([Robocraze](https://robocraze.com/products/mc-38-wired-magnetic-house-security-alarm-sensor-for-door-and-windows)), **or** the contact that your meter or machine already has | 32 |
| PC817 optocoupler ([Electropi](https://www.electropi.in/pc817-optocoupler)), 1N4148 diode and 4.7 kΩ 0.5 W resistor, only for the 5-30V input | 10 (est.) |
| Resistors 100 kΩ and 1 kΩ, capacitor 10 nF | 5 (est.) |
| M2.5 × 8 mm screws: 3 pan head, 4 countersunk | 30 (est.) |
| Wall screws: two 4 mm pan head, two 3.5 mm countersunk | 10 (est.) |
| About 85 g of PETG or ASA filament, bracket included | 90 (est.) |
| Three M2 × 5 mm screws, only with the circuit board | 10 (est.) |
| Wire, heat-shrink tube, foam tape, small cable ties, epoxy | 100 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

The makers' own data sheets could not be opened from where this was designed. The figures for the PC817 and the proximity sensor come from sellers' pages and search results, so check them against the parts you buy.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board and the battery cell before you print. Their sellers do not state every size. If yours differ, change `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one.

Use PETG or ASA with 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. PLA is not a good choice, because the charger gets warm and the latch bends often. Print one battery pack first and try its latch, because its strength and release were only calculated.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls and infill |
|---|---|---|
| `case.stl`, `lid.stl` | 1 each | 4 walls |
| `pack_shell.stl`, `pack_cover.stl` | 1 each, and 1 more of each for a spare pack | 4 walls |
| `sensor_bracket.stl` | 1, if you use a proximity sensor or a magnet switch | **5 walls, 40% infill** |

Print the bracket **on its side, as the file lies.** Standing up, its layers would pull apart at the foot. The hole is for an M12 sensor, and the two small slots are for an MC-38 switch. For another sensor, change `sensor_d` in [`bracket.part.txt`](hardware/source/bracket.part.txt).

[`pulse_counter_plate.3mf`](hardware/pulse_counter_plate.3mf) holds the parts together, and [`pulse_counter.step`](hardware/pulse_counter.step) is for changing them in a CAD program.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| 100 kΩ | Between 3V3 and D6 |
| 10 nF | Between D6 and GND |
| 1 kΩ | Between D6 and the input's + |
| **Contact:** its two wires | The input's + and GND. If the output is marked, − goes to GND |
| **Or optocoupler PC817:** pin 4, pin 3 | The input's +, GND |
| 4.7 kΩ, 0.5 W | Between "sensor +" and PC817 pin 1 |
| PC817 pin 2 | "Sensor −" |
| 1N4148 | Between pins 1 and 2, with its band at pin 1. It protects the PC817 if plus and minus are swapped |

> [!WARNING]
> **Never connect a voltage to the CONTACT input.** It leads to the processor, which takes 3.3 V at most. If you don't know whether an output is free of voltage, measure it first, or use the 5-30V input.

**A proximity sensor** is powered by the machine's own DC supply and not by the counter, whose battery would be empty within days. Its brown wire goes to the supply's plus and its blue wire to 0 V. These are the usual colours, but makers differ, so go by the drawing on the sensor.

| Type | "Sensor +" goes to | "Sensor −" goes to |
|---|---|---|
| NPN | the supply's plus | the sensor's black wire |
| PNP | the sensor's black wire | the supply's 0 V |

Join nothing from the sensor's side to the XIAO's GND.

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

## Circuit board

The pictures of the board are [at the top of this page](#pulse-and-speed-counter).

The board replaces the wiring above. The radio boards are the same bought ones, simplified in the pictures, and the program does not change.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/pulse_counter_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**Differences from the hand wiring.** A transistor protects the XIAO against a reversed battery. A protection chip (USBLC6-2SC6) at the CONTACT socket takes static from the cable. The copper of the 5-30V side keeps at least 1.2 mm away from everything else. The XIAO and the LoRa board lie side by side, so never plug them onto each other here.

**Ordering.** Everything is in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, and in [`fabrication`](hardware/pcb/fabrication) the Gerber files, parts list, placement file, schematic and assembly drawing. Order 2 layers, 1.6 mm, with a lead-free finish. The shop's part numbers are left empty, because we could not check them. Look at the maker's preview for each part's direction.

| Socket | What plugs in |
|---|---|
| BATTERY, JST PH, 2 pins | The lead from the case's spring contacts, + and − as marked |
| CONTACT, JST XH, 2 pins | A contact or an open collector, **without any voltage**. If it is marked, − goes to − |
| 5-30V, JST XH, 3 pins, the outer two used | A sensor with its own supply, + and − as in the table above |

1. Solder the small parts, or have the board maker do it. Then solder the optocoupler, with its dot or notch as on the drawing, and the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with these wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and the two wires, and cut them short.
3. Solder two 1 × 7 pin rows for the LoRa board. Do not plug it on yet: one of the board's screws sits under it. Cut all soldered pins to 2 mm or less, because there is only 2.5 mm under the board.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined. Check also that neither outer pin of the 5-30V socket is joined to GND.
5. Plug the LoRa board on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna. Power it from USB only, without the battery, and load the program. Then take USB off.
6. Take the LoRa board off again. Screw the board to the three small posts in the case with **M2 × 5 mm screws**. Longer ones can come through the floor. Plug the LoRa board back on.
7. Check the battery wires' polarity with a meter, and only then plug them in, without USB.

The height of the LoRa board's sockets (8.5 mm) and the thickness of both radio boards (1.2 mm) are our estimates. Measure yours before you order.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/pulse_counter`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

**Test it on the table:** touch the two wires of the CONTACT input together ten times, about once a second. The next report should show a count of 10 and a machine that runs.

## Putting it together

First load the firmware and try everything on the table.

![Inside of the case with the circuit board: two cable holes in the left end wall, then the sockets, the XIAO and the LoRa board](docs/images/inside.png)

The steps are for hand wiring. With the [circuit board](#circuit-board), its own steps replace step 3.

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Bring the sensor's cable in through one of the two holes in the end wall. They take cables up to 5 mm. Put a cable tie round the cable just inside the wall, so that a pull cannot reach the solder. Close the unused hole with tape.
3. Solder everything as in the wiring diagram, insulate every joint, and stick in the radio with foam tape. Keep the antenna flat along a side wall, away from the battery. **Finish all soldering before the battery goes in.** Leave the lid off until the case is on the wall.
4. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, do not solder onto the cell itself, and if it has a plug that has to go, change it **one wire at a time**. Hold the cell with one strip of thin foam tape, so that it has room to swell a little.
5. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover with the three pan head screws.
6. Put the pack's two tabs into the slots, and press the other end down until it clicks.

## Fitting it to the machine

> [!WARNING]
> **Stop the machine, switch it off and lock it out before you reach near it,** also for a short adjustment. Someone who may work on this machine should do this part. Put every guard back before it runs again, and lead the cable where nothing can catch it. Do not drill into a part that carries a load.

1. **Choose what to count.** A bolt head, a key or a gear tooth that is already there is best. Don't glue magnets or other loose parts onto a fast shaft: they fly off.
2. **Fix the bracket** to the machine's fixed frame with two M4 screws and washers. Its slots allow about 10 mm of adjustment.
3. **Set the gap.** The sensor in the parts list sees steel up to 4 mm away, by its sellers' data. Set 2 to 3 mm from the bolt head, and turn the shaft by hand one full turn to see that nothing touches. Aluminium, brass and copper are seen only from much closer. Tighten the sensor's two nuts by hand and a little more, because the bracket is plastic.
4. **Connect the sensor** to the machine's DC supply and to the counter. An electrician does this if it means opening an electrical cabinet.
5. **Put the counter on a wall or a fixed panel** beside the machine and not on a part that shakes, in the dry and out of the sun. Take the pack out and use **four screws**: two 4 mm pan head screws behind the pack, and two 3.5 mm countersunk ones at the ends of the electronics bay. With the two behind the pack alone, a pull at the lid can crack the floor. Then screw on the lid. A steel cabinet blocks the radio, so keep the counter outside it.
6. Put the guards back, run the machine, and compare the speed with a hand tachometer or the machine's own display.

The bracket holds a sensor. It is not a guard and must not carry anything else. In a simulation of the bracket in PETG at 40 °C, a push of 30 N at the sensor's tip stayed 2.3 times below what breaks it, and a push from the side 3.3 times. A pull of 20 N at the case's lid stayed about 8 times below. These are estimates for well-printed parts under a short load. A badly printed bracket could break at that push, so push yours by hand before you trust it, and look at it again now and then. Shaking over months has not been looked at.

**A meter with a pulse output** needs no bracket. Join its two pulse wires to CONTACT. Some outputs have a plus and a minus, among them the S0 outputs of electricity meters: if nothing is counted, swap the two wires. On an electricity meter, an electrician makes the connection.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The counter has its own card there. Open the card's settings to give it a name and to change these:

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 600 | Seconds between reports. Starts and stops are told at once |
| `scale_per_mille` | 1000 | Thousandths of a unit for each pulse. 1000 counts the pulses themselves, 10000 is for a meter with 10 litres a pulse, 500 for two pulses a piece |
| `pulses_per_turn` | 1 | Pulses in one turn, for the speed: 4 for a wheel with four bolts. 0 leaves the speed out |
| `hold_min` | 5 | The machine stands still when no pulse came for this many minutes. Set it longer than the longest normal pause |
| `debounce_ms` | 5 | A pulse counts only if the contact was open for at least this long before. More for an old, chattering relay, less for a fast shaft |
| `offset` | 0 | Added to the count. Type in the meter's dial when you fit the counter, and the count follows the dial |

It reports:

| Name | Meaning |
|---|---|
| `count` | pulses times the scale, plus the offset |
| `running` | whether the machine runs: two pulses came within `hold_min` |
| `rate_per_min` | units per minute, over about the last 10 seconds of pulses |
| `speed_rpm` | turns per minute, over the same time |
| `battery_mv`, `battery_low` | its battery |

Settings can also be changed over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the counter again. A setting sent by radio arrives with the counter's next report.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"pulses_per_turn": 4}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour. Far from the gateway, or on a machine that starts and stops often, some reports are therefore late. The count still has every pulse.

## Battery

**Expected life: about 11 months on one charge with a report every 10 minutes, and about 16 months with one every hour.** This is a calculation and not a measurement, from about 1500 usable mAh:

| Use | mAh a day |
|---|---|
| The cell's own loss | 1.5 |
| Sleeping | 0.5 |
| 144 reports | 1.5 |
| A contact that stays closed, or many pulses | up to 0.8 |
| **Together** | **about 4.3** |

Sums like these tend to be hopeful, and a weak radio link shortens the life, so expect less until you have measured it. A machine that starts and stops often sends more reports. There is no solar panel, because most workshops are too dark for one. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out. The counter stays on the wall.
2. Plug a standard USB cable and charger into the pack. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks.

**Charging the pack in its place, without taking it out, loses nothing.** While it is out, nothing is counted, and up to about 2 hours of counting from before can be lost. If you swap packs, do it half an hour after the machine has stopped, when the count has been saved. The receiver says when the battery is low. It cannot show that the pack is charging: the light on the charger board does that.

> [!WARNING]
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins, and keep it away from metal chips. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.
> - Do not use a swollen, dented or unprotected cell.

## Outdoor version with a solar panel

For a contact outdoors, use the solar case, the battery and the circuit board of the [water flow sensor](https://github.com/boodskap/flow-sensor), and load the program from this repository. Its METER input is wired to the same pin in the same way. Two things differ:

- It has the contact input only, not the 5-30V one.
- Its input is slower. Expect about 40 pulses a second at most, by calculation.

Nobody has tried this combination yet.

## Limits

- **A standstill and a fault look the same.** With a cut cable, a stuck contact, a sensor that has moved or a sensor without power, no pulses come and it reports "not running". Look at the sensor when that surprises you.
- **What a restart can lose.** The count is saved every 2 hours, at a stop, when the battery gets low and before a restart by a setting. Pulses since the last saving are lost if the pack is pulled out.
- **While it saves,** for less than a tenth of a second, a few pulses of a fast shaft can be missed.
- **Slow machines.** With fewer pulses than one in `hold_min`, it never shows "running". The count is right all the same.
- **Not for billing.** It is not a certified meter, and it can differ from the dial.
- **Dry indoor places only,** without metal dust, oil spray or washing down. The case has open slots.
- **No receiver, no message.** If the receiver was off, the next report has the full count, but not when each pulse came.
- **Privacy.** A machine's running times say when people work. Tell them that it is measured, and what for. Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the pulse and speed counter and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 200 x 135 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print and its snap fit, the wiring, the radio range beside large machines, the battery life, the highest speed, the noise from motors and inverters on the sensor's cable, and months of shaking.

**What to improve**

- The next step after the [circuit board](#circuit-board) here: one board with its own certified radio module, the charger and screw terminals, in place of three bought boards and plugs.
- A hardware counter in place of an interrupt for each pulse, which would allow thousands of pulses a second and use less power.
- A memory chip that can be written without end (FRAM), so that no pulse is lost when the battery is taken out.
- Finding a cut cable: a sensor of the NAMUR type, or a resistor at the contact's end, as in our [flood sensor](https://github.com/boodskap/flood-sensor).
- A closed case, IP54 or better, with cable glands, and a metal bracket.
- Counting per shift and per hour in the counter itself, with a clock.
- A battery and charger with a temperature sensor, and a USB-C socket that works with every cable.
- A different key in each unit, set at the factory, and encryption on the home link too.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Radio in India | Equipment Type Approval (ETA) from the WPC wing |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for this kind of radio |
| Safety of measuring equipment | IEC 61010-1 |
| Disturbance in factories | IEC 61000-6-2 and IEC 61000-6-4 |
| Proximity sensors | IEC 60947-5-2 |
| Pulse outputs of electricity meters | IEC 62053-31, which we could not open to check the values |
| Explosive areas | IEC 60079. It would need another design |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/pulse_counter`](firmware/pulse_counter) | The program. `pulse_counter.ino` and `pulse_math.h` are about pulses. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model in `source`, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The 3D models of the board's standard parts come from KiCad's library (CC BY-SA 4.0 with an exception for designs). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT licence too.
