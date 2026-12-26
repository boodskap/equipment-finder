# Equipment Finder

Finds which **room** a thing is in. You put a small bought Bluetooth tag on each trolley, tool case or projector, and hang one of these readers in each room. You can print and build the reader yourself. It runs on a phone charger, has a battery for power cuts, and reports by radio.

<img src="docs/images/front.png" width="380" alt="Front of the equipment finder: battery pack at the top with its turning bar, below it the lid with its name, a ring marked TAG, a red button marked ADD and the slots of the buzzer">

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!IMPORTANT]
> This is a proof of concept, meant for a company to take and develop into a finished product. The program compiles and its logic is tested on a computer, but nothing has been printed, wired or run on real boards yet, and no tag has been tried with it. Have someone qualified check the design and the wiring before you use it.

> [!CAUTION]
> **Never rely on it to find something that somebody's life depends on,** such as a defibrillator, a crash trolley, an oxygen cylinder or a fire extinguisher. Keep those in a fixed, marked place. A tag's battery can be flat, and the room can be wrong.

## Who it is for

| Industry | What it finds |
|---|---|
| Hospitals and clinics | Wheelchairs, infusion pumps, portable scanners, for everyday use and not for emergencies |
| Factories and workshops | Measuring tools, moulds, jigs, tool cases |
| Schools and laboratories | Projectors, laptop trolleys, microscopes |
| Hotels and event halls | Luggage and laundry trolleys, folding stages, sound equipment |
| Construction and facility teams | Drills, lasers, ladders in the site store |
| Warehouses and shops | Pallet trucks, hand scanners, display stands |
| Offices and coworking | Shared screens, cameras, demo kits |

**Do not use it for:**

- **Emergency equipment.** See above.
- **People,** openly or in secret, and pets or children. See [Things, not people](#things-not-people).
- **Theft protection.** News takes from half a minute to several minutes, a tag is easily pulled off, and a metal box hides it.
- **A place more exact than a room.** It cannot tell which shelf.
- **Areas with explosive gas or dust.** Neither the reader nor ordinary tags are made for that.
- **Machine safety,** such as keeping vehicles and people apart.

## Things, not people

A tag on a thing that one person always carries, such as their laptop, phone, uniform or key ring, follows that person. **Leave such things out.** Put up a notice that says which things are tagged, why, who can see it and for how long it is kept. Ask what the law of your country and your staff's representatives want. Never hide a tag on somebody else's property.

The reader keeps nothing and reports nothing about other Bluetooth devices, such as phones and headphones. It compares each message that it hears with its six tags and forgets the rest. Only after the button is pressed does it look at everything very near, for 12 seconds.

The tags themselves are not private. Anybody nearby with a phone app can hear them too.

## What it does

- **Listens for up to six tags** and measures how strongly it hears each one.
- **Says how many of them are in its room,** and tells you soon when one comes or goes.
- **Learns a tag with one button:** hold the tag against the lid, press ADD, and it answers with one to six beeps.
- **Only listens on Bluetooth.** It sends nothing there, does not pair, and cannot be connected to.
- **Goes on in a power cut** for about four days, by our calculation, and tells you that the power is off.
- **Uses our receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  T[Bluetooth tag on a trolley] -. strong .-> A[Reader in room 1]
  T -. weak .-> C[Reader in room 2]
  A -- LoRa --> R[LoRa receiver]
  C -- LoRa --> R
  R -- Wi-Fi --> B[Boodskap]
  A -- or LoRaWAN --> G[Gateway and network server]
  G --> B
```

## How it fits together

![Cutaway of the equipment finder on a wall above a shelf: battery pack at the top, radio boards with the USB cable in the middle, buzzer board at the bottom, and a tool case with a round tag on the shelf](docs/images/cutaway.png)

![Exploded view of the equipment finder with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified. In the cutaway, the lid with its button and the turning bar are taken off, the tool case is drawn much too small, and the antenna, the thin wires and the spring contacts are not shown.

The case is 83 × 93 × 24 mm, plus 1.4 mm at the battery latch and about 6 mm at the turning bar and the button. It weighs about 160 g.

## Which tags work

A tag is a small Bluetooth sender with a coin cell. Look for these words in the seller's description:

| Look for | Why |
|---|---|
| **"Beacon", "iBeacon" or "Eddystone"** | It sends all the time by itself, without a phone |
| **A fixed MAC address,** often printed on the back | The reader knows a tag by the last six digits of that address |
| **Sends every 1 to 5 seconds** | More than 10 seconds is too slow for the ADD button. Ten times a second empties the cell within months |
| **Power around 0 dBm, the same on all tags** | Else one tag seems nearer than another |
| **A battery that you can change,** behind a screw or a tight cover | See the warning below |

**These do not work:** Apple AirTag, Samsung SmartTag and other finder tags that belong to a phone network, and phones and watches. They change their address every few minutes, on purpose. The reader answers them with one long beep.

What we saw on Indian shops' pages in December 2026, as an idea of the price. We have not bought or tried any, and could not confirm how often they send:

| Tag | About ₹ each |
|---|---|
| Feasycom BP103 mini beacon, on IndiaMART | 1,400 and GST |
| Minew MBS02, at DigiKey India | 1,120, and high delivery costs |
| Feasycom long-range beacon, on Amazon.in | 4,200 |

Buy one first and try it before you order many.

> [!WARNING]
> **Coin cells kill small children who swallow them,** within hours. Use tags whose cover needs a tool. Do not put them on things that children handle, and keep spare and used cells locked away. If a child may have swallowed one, go to a hospital at once.

Put the tag on the outside, at a plastic or wooden part, or with 5 mm of foam between it and metal. Keep it away from hot parts, moving parts, air slots and cables, and don't open a medical or mains device to fit it. Ordinary tags do not survive a steriliser or a washing machine.

## Parts and cost

About **₹2,450 for one reader** before delivery, if you have a spare phone charger and cable, plus the tags. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your readers and other sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb). Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Push button PBS-110, normally open, 7 mm thread ([FlyRobo](https://www.flyrobo.in/pbs-110-push-button-switch-press-through-green)) | 29 |
| Active buzzer board, 3.3 to 5 V ([Robocraze](https://robocraze.com/products/active-buzzer-module)). Not needed with the [circuit board](#circuit-board) | 25 |
| Resistor 1 kΩ, ¼ W | 2 (est.) |
| Screws: 3 M2.5 × 8 mm pan head, 4 M2.5 × 8 mm countersunk, 1 M3 × 16 mm pan head with a washer | 35 (est.) |
| For the wall: two 4 mm pan head and two 3.5 mm countersunk screws, with plugs | 20 (est.) |
| Only for the circuit board: three M2 × 5 mm screws. The board and its parts are priced by the board maker | 10 (est.) |
| About 85 g of PETG or ASA filament | 95 (est.) |
| Wire, heat-shrink tube, foam and mounting tape, cable ties and clips, epoxy | 170 (est.) |
| USB phone charger with a BIS mark, 5 V, and a USB-A to USB-C cable with a straight plug | have one, or 250 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

## Printing

> [!TIP]
> Measure the button, the spring contacts, the charger board and the battery cell before you print. Their sellers do not state every size. If yours differ, change the button's hole in [`lid.part.txt`](hardware/source/lid.part.txt), `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt), and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm. Do not press in a larger one. The slot for the USB cable is 4.2 mm wide: `cable_d` in `case.part.txt`.

Use PETG or ASA with 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. PLA is not a good choice, because the charger gets warm and the latch bends often. Don't use a filament with metal or carbon in it, which would block both radios.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls | Infill |
|---|---|---|---|
| `case.stl` | 1 | 6 | 50 % |
| `lid.stl`, `pack_shell.stl` | 1 each | 4 | 30 % |
| `pack_cover.stl`, `turning_bar.stl` | 1 each | 4 | 60 % |

[`equipment_finder_plate.3mf`](hardware/equipment_finder_plate.3mf) holds all five with these settings, and [`equipment_finder.step`](hardware/equipment_finder.step) is for changing them in a CAD program. Print one battery pack first and try its latch: its release was calculated, not tried.

**Strength in a simulation** of PETG parts at 40 °C. We asked for a factor of 3 or more. These are estimates, not tests of printed parts:

| Load | Weakest part | Safety factor |
|---|---|---|
| 20 N (about 2 kg) at the battery pack, held by the turning bar | bar / case at the bar's screw | 4.2 / 3.0 |
| 20 N at the lid, with all four screws in the wall | case | 9.9 |
| 1 N for ten years, more than the pack weighs | bar / case | 16 / 12 |

A badly printed case, with weakly joined layers, could break at the first load. The simulation does not cover the screws, the plugs in your wall, or knocks.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

Also as a [PDF to print](docs/wiring_diagram.pdf).

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads, on its underside |
| Phone charger | The XIAO's own USB-C socket |
| 1 kΩ resistor | between 5V and GND. It drains the charger after a cut, so that the cut is noticed soon |
| Buzzer board VCC, GND, I/O | 3V3, GND, D6 |
| ADD button | D0 and GND, either way round |

1. **First, cut the XIAO's D0 pin** flush with its black strip, before you join the two boards. It must not enter the radio board, which has a button and a resistor there. Solder to D0 on the XIAO itself.
2. Solder the battery lead to the BAT pads before the radio board covers them.
3. Join the boards. With no battery and no USB, check with a meter: there **must not be about 10 kΩ between D0 and 3V3**.
4. Insulate every joint.

The radio board uses D1 to D5 and D8 to D10, so leave those free. D7 is not used.

## Circuit board

The pictures of the board are [at the top of this page](#equipment-finder).

The board replaces the wiring above and the buzzer board. The radio boards are the same bought ones, and the program does not change.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/equipment_finder_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

Everything is in [`hardware/pcb`](hardware/pcb): a KiCad 9 project, and in [`fabrication`](hardware/pcb/fabrication) the files for the board maker, the parts list, the [schematic](hardware/pcb/fabrication/equipment_finder_schematic.pdf) and an [assembly drawing](hardware/pcb/fabrication/equipment_finder_assembly_drawing.pdf). Order [`equipment_finder_gerbers.zip`](hardware/pcb/fabrication/equipment_finder_gerbers.zip) with 2 layers, 1.6 mm thick, with a lead-free finish. It is 64 × 47 mm with two corners cut out, and carries no mains voltage. The shop part numbers are left empty, because we have not checked any.

Compared with the hand wiring, it adds protection against a reversed battery (Q1) and two capacitors at the radio's supply, and switches a plain 3 V buzzer with a transistor (Q2). D0 does not reach the radio board, so no pin has to be cut. R6 is the 1 kΩ resistor that drains the phone charger.

| On the board | What goes there |
|---|---|
| BATTERY (JST PH, 2 pins) | Wires from the spring contacts in the case, + and − as marked |
| BUTTON (JST XH, 2 pins) | ADD button in the lid, either way round |
| BZ1 | Active 3 V buzzer, 12 mm wide, pins 7.6 mm apart, at most 30 mA. Its + goes to the hole at the board's + |
| The XIAO's own USB-C socket | Phone charger's cable. Its plug lies above the empty part of the board |

1. Solder the small parts, or have the board maker do it. Then solder the plugs and the buzzer.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with these wires through the two inner holes marked + and −. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut everything below the board to 2 mm or less.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The other way round puts the supply on the wrong pins. Fit the antenna.
4. Before the battery comes near it, check with a meter that BAT+ and GND, and 3V3 and GND, are not joined. Between 5V and GND it should show about 1 kΩ, which is R6, and not a short.
5. Power it from USB alone first, and load the program. Then unplug USB, **check the battery's plus and minus with a meter**, and plug the battery in. From then on, always connect the battery before the phone charger.
6. Put the two wall screws at the ends of the bay in before the board. Then fix the board on the three posts in the case with **M2 × 5 mm** screws. Longer ones can come through the floor.

Not confirmed: the height of the LoRa board's sockets (we assumed 8.5 mm), the thickness of both radio boards, the pins of your buzzer and of the SS8550 (1 B, 2 E, 3 C). Measure them before you order.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**. No Bluetooth library is needed.
3. Open `firmware/equipment_finder`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

It beeps once when it starts. If it beeps all the time instead, your buzzer board works the other way round: change `BUZZER_ON` in `config.h` to `HIGH`. The light on the XIAO blinks green once when the LoRa radio works, and red five times when it does not.

## Putting it together

First load the firmware and try everything on the table, with a tag.

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
3. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
4. Charge the pack through its own USB-C socket until the board's light shows that it is full. The XIAO charges with only about 50 mA. Its charger chip gives up after 10 hours, so it can keep a pack full, but not fill an empty one.
5. Fix the button in the lid with its nut. Leave its wires about 10 cm long, so that the lid can be laid aside.
6. Solder everything as in the wiring diagram, or use the circuit board. Hand-wired: stick in the two radio boards with the **XIAO on top, facing the lid,** and its USB socket toward the cable slot. Its small Bluetooth antenna, at the other end, then lies behind the ring marked TAG. Stick in the buzzer board on foam tape under the slots.
7. Keep the LoRa antenna flat along a wall of the case, away from the battery and from the TAG ring.

### Hanging it

1. Choose a place about 1.5 m high, where you can reach the button, near the middle of the longest wall. Not behind a steel cupboard, not on a metal wall, and not within half a metre of a Wi-Fi router.
2. If two rooms share a wall, don't hang their readers back to back on it.
3. Find out what is inside the wall, such as cables, before you drill.
4. Hang it with the battery at the top. Mark all four holes: two behind the pack, 32 mm apart, and two at the ends of the electronics bay, 71.6 mm apart. Use plugs that suit the wall. The two at the ends of the bay go in before the electronics.
5. Plug the USB cable into the XIAO, lay it into the slot, and put a cable tie round it just inside the wall, so that it cannot be pulled out. Screw on the lid.
6. Put the pack's two tabs into the slots, press the other end down until it clicks, and **turn the bar over it**. Tighten its M3 screw until the bar moves only stiffly.
7. Clip the cable to the wall, so that nobody can catch it. Plug in the charger last.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. Each reader has its own card there. Open the card's settings and **give it the name of its room**.

### Adding tags

Every reader has six places for tags. **The same tag must have the same place on every reader,** so that "Signal of tag 2" means the same trolley everywhere.

1. Write a list: place 1 is the wheelchair, place 2 the projector, and so on. Put the number on the thing too.
2. Keep all other tags at least 2 m away. Hold the first tag flat against the ring marked **TAG** and press **ADD**. You hear one short beep. Hold it there for 12 seconds.
3. Count the beeps that follow: they are the tag's place, one to six. An unused place is taken in order, so the first tag gets place 1.
4. Go to the next reader and do the same tags **in the same order**. The number of beeps must be the same as on the first one.

| You hear | It means |
|---|---|
| 1 to 6 short beeps | The tag is in this place, now or since before |
| One long beep | No tag was near enough, two were equally near, the tag changes its address, or all six places are taken |

Always long? Then your tag may send very weakly: change `LEARN_DBM` in `config.h` to -60.

You can also type the numbers in as settings `tag_number_1` to `tag_number_6`. The number is the last six digits of the tag's address, turned from hexadecimal into decimal. A tag with the address `AC:23:3F:12:AB:34` has `12AB34`, which is 1223476. With a computer on USB and the Arduino IDE's Serial Monitor open, the button does not store a tag but shows its number, ready to copy.

To take a tag out, set its number to 0.

### What it reports

Every 5 minutes, and sooner when a tag comes or goes or the power changes:

| Name | Meaning |
|---|---|
| `count` | how many of its tags are in this room |
| `tag_1` to `tag_6` | how strongly it hears each tag, in dBm. Missing if it has not heard the tag for 3 minutes |
| no `count` at all | the reader is not listening: it has just started, or its battery is nearly empty |
| `mains_on` | whether the phone charger gives power. A change is told after a minute |
| `battery_mv`, `battery_low` | its battery |

### Which room is it in?

**Look for the reader that hears the tag most strongly.** The numbers are below zero, and the one nearer to zero is stronger: -58 is nearer than -83. The readers do not know of each other, so this comparison is made by you, or by a rule in Boodskap.

| Signal | Usually |
|---|---|
| -30 to -60 dBm | within a few metres |
| -60 to -80 dBm | somewhere in the room |
| below -85 dBm | next door, or in a metal cupboard |

These are rough. A person in between takes away 10 dB and more.

`count` uses a fixed limit instead. Walk through each room with a tag, and look at the lowest value inside and the highest value next door. Set the limit, `threshold`, between them. If they overlap, `count` cannot be trusted there. Go by the strongest reader.

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 300 | Time between reports when nothing special happens |
| `threshold` | -80 | A tag heard at least this strongly counts as in the room. It counts as gone 6 dB below that. For a big hall try -88, against a neighbour through a thin wall -70 |
| `tag_number_1` to `tag_number_6` | 0 | The tags. 0 is an empty place |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Serial Monitor with line ending "New Line", and type `help`.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"threshold": -75}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour, so news can be some minutes late.

## How quickly does it know?

- **A tag comes in:** after about 30 seconds of being clearly there, so that somebody who only walks past is no news.
- **A tag goes next door:** about the same.
- **A tag leaves the building, or its battery dies:** 3 to 4 minutes. Both look the same.
- **Several changes at once:** at most one early report each minute.
- **A lost radio report** can add up to 5 minutes.

These times come from the program and from computer tests with made-up signals. No real room has been tried.

## Battery

While the power is on, the charger runs the reader and keeps the pack full. In a cut it goes on for **about four days**, by calculation: listening takes 10 to 12 mA, plus a reserve, out of about 1500 usable mAh. Listening ends when the battery is nearly empty, at 3.6 V, and the rest is kept for reports about the power. This is not measured. It is made for a charger, not for running on the battery alone.

To take the pack out, turn the bar aside, press the button at the pack's end, and lift that end. It charges from any USB-C charger. To put it back, tabs in first, press down until it clicks, and **turn the bar back over it**.

> [!WARNING]
> - Charge an empty pack where you can see it, on a hard surface, at room temperature. Its charger board gets warm, so keep the slots open.
> - The pack stays on a charger all the time. Look at it every few months. If it bulges or its cover no longer sits flat, stop using it.
> - Do not use a swollen, dented or unprotected cell.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## More cautions

- **In hospitals,** ask the biomedical engineers before you hang a reader or put a tag on anything. The reader sends short LoRa messages at up to 100 mW, and tags send all the time. Keep both away from patients' devices until they agree, and out of MRI rooms.
- **Dry rooms only,** 0 to 40 °C. Not for bathrooms, cold stores or outdoors.
- **Change tag batteries by the calendar.** The reader cannot see how full they are.
- **Tags can be imitated.** They send their address openly, so somebody could copy one. Do not open doors or bill anybody by it.
- **Readings can be seen.** Those to our receiver are signed, so they cannot be forged without your key, but they are not encrypted. They hold no names, only places 1 to 6 and strengths. LoRaWAN encrypts them.
- **Radio rules.** The link to our receiver uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the equipment finder and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 175 x 150 x 85 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

It is meant as a starting point that a company can take further.

- **Test first:** several kinds of tags; a real floor with ten rooms, thin and thick walls, and people moving about; how far the Bluetooth antenna hears with the LoRa board behind it; whether listening goes on without gaps for months; the latch and the contacts over a thousand changes; what years on the charger do to the cell.
- **Improve:** compare the readers in the receiver or in Boodskap, so that it says "projector: room 12" by itself. More than six tags for each reader, sent as one short list that is kept in one place for all readers. Tags that also tell their battery and whether they move. A mount for the ceiling.
- **More exact than a room:** Bluetooth direction finding or channel sounding, or ultra-wideband tags. Those need other radios.
- **Electronics:** one circuit board with its own certified radio module and a better placed Bluetooth antenna, a charger made for standby use that holds the cell below 4.2 V and reads its temperature, and encryption on the link to our receiver. A different key in each unit.
- **Case:** an injection-moulded, flame-retardant plastic such as UL 94 V-0, that stands up to disinfectants if it is for hospitals.
- **Look into, for India:** WPC equipment type approval for the radios of readers and tags, BIS registration for the cell (IS 16046 Part 2) and for the charger if you supply one, the rules for battery and electronic waste, and the Digital Personal Data Protection Act if a tag can be joined with a person. **Elsewhere:** CE with the Radio Equipment Directive, or FCC, and rules for coin cells such as Reese's Law in the USA. IEC 60601-1-2 covers radio interference around medical devices. UN 38.3 applies to shipping the cells. Rules change, so ask a test laboratory for the current list.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/equipment_finder`](firmware/equipment_finder) | The program. `tag_watch.h` decides which tags are in the room, `ble_listener.h` receives Bluetooth messages and `ble_advert.h` takes them apart. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model in `source`, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license.
