---
title: Team connections
---

# Team connections

In the proposed setup, Walker’s board drives both joint motors and Elijah’s board reads both joint encoders. Ayaan’s board drives a separate motor at the tool end of the arm and monitors that motor’s current. Each board supplies its own power. Pin 8 provides a common signal ground on each link to Connor’s main controller.

**Proposed header assignments.** Connor’s original diagram reserves connector 1 for the joint driver and connector 2 for the encoders. The earlier suggestion to use J1 for the tool motor would put two boards on the same port. One option is to use connector 3 for the tool motor instead. The tables use Connor’s schematic labels U1, U2 and U3 for the three headers his bill of materials lists as J1–J3. The final port selection, firmware routing and assembled cables still need confirmation.

## Main controller to tool motor

Ayaan’s **J4** is the serial header. J6 carries the two tool motor leads. Ayaan’s J3 is an auxiliary header and stays separate from this serial link.

| Pin | From | To | Type | Function |
| --- | --- | --- | --- | --- |
| 1 | Connor U3 · RC1 | Ayaan J4 · RC7 | 5 V UART | Main TX to tool RX |
| 2 | Ayaan J4 · RC6 | Connor U3 · RC4 | 5 V UART | Tool TX to main RX |
| 3–4 | Connor U3 · RC3, RC2 | J4 · no connection | Unused | Leave idle |
| 5–7 | — | — | Unused | No fault wire on J4 |
| 8 | Connor U3 · GND | Ayaan J4 · GND | Ground | Common reference |

The tool motor firmware uses 115200 baud, 8N1. It accepts `?` for status and `X` to stop an active jog. The reply retains the original board name `PITCH` and includes direction, selected duty, fault state and ADC readings. Starting a jog still requires the local controls. The active-low fault line reaches **J3 pin 5** through JP4. A trip can disable the tool motor locally, but this harness has no dedicated shutdown line to Walker’s board.

## Encoders to main controller

| Pin | From | To | Type | Function |
| --- | --- | --- | --- | --- |
| 1 | Elijah J6 · RC6 through JP1 | Connor U2 · RB1 | 5 V UART | Proposed position packets |
| 2 | Connor U2 · RB2 | Elijah J6 · RC7 | Reserved | Encoder RX is available for future commands |
| 3–7 | — | — | Unused | No connection |
| 8 | Elijah J6 · GND | Connor U2 · GND | Ground | Common reference |

Elijah’s J2 and J3 each supply an encoder on pins 1 and 2 (+5 V and ground) and receive phases A and B on pins 3 and 4. The joint connected to J2 must match the first drive value in Connor’s packet, and J3 must match the second. The checkoff firmware leaves J6 idle and exposes signed counts in MPLAB X. Sending positions requires a zero reference, a counts-per-revolution calibration and a packet encoder.

## Main controller to both joint motors

| Pin | From | To | Type | Function |
| --- | --- | --- | --- | --- |
| 1 | Connor U1 · RA1 | Walker H4 · RA3 | 5 V UART | Proposed drive packet to Walker |
| 2–7 | — | — | Unused | No return channel assigned |
| 8 | Connor U1 · GND | Walker H4 · GND | Ground | Common reference |

Walker’s November fabrication files show H4 pins 1–4 routed to RA3, RA4, RF0 and RF1. H2 only routes RA2 on pin 6, RA1 on pin 7 and ground on pin 8. This differs from the October schematic. The two joint motor outputs in the fabrication files are M1 and M3. The proposed packet carries one drive value for each output.

**Check the physical pin order.** Walker’s H4 numbers one row 1–4 and the other 5–8. The main board numbers adjacent pairs across the rows. With power disconnected, identify pin 1 on both boards, verify each intended connection by continuity and check for crossed or shorted lines. Only H4 contacts 1 and 8 are needed here. A matching connector shape alone does not establish the pin map.

## How the serial ports fit

The PIC18F57Q43 can assign UART inputs and outputs separately through Peripheral Pin Select (PPS). The 48-pin device allows UART4 receive on port B and transmit on port A. That lets Connor’s UART4 listen to Elijah on U2 and send the result to Walker on U1 at a common baud rate. Walker could use UART3 RX on RA3. Connor could use UART1 on port C for the separate bidirectional tool link. Connor’s published program uses UART4 for position and drive packets. It does not show the PPS assignments or a tool motor handler.

**Host connection.** Connor’s code reads target angles on UART2. The Curiosity Nano’s USB serial bridge uses RF0 for the PIC’s transmit signal and RF1 for receive. UART2 cannot use that pin pair. To use the onboard bridge, the main firmware would need to map a compatible peripheral such as UART3 to RF0 and RF1 and read the targets from that peripheral. Alternatively, UART2 would need a separate serial adapter on supported pins. The host link still needs a bench test.

The three links still need compatible firmware. The main controller expects two 12-bit position values and sends two unsigned drive bytes. Walker needs a decoder and an agreed direction convention. Ayaan’s board expects single-character commands. The two joint drive bytes carry no command for the tool motor.

## Drawing and code references

- Connor Loos — [original connector allocation](https://cmloos.github.io/cmloos_RAS304_F26/01-Block-Diagram/Block-Diagram/), [main schematic](https://cmloos.github.io/cmloos_RAS304_F26/04-Schematic/MainSubsystemSchematic.pdf), [PCB layout](https://cmloos.github.io/cmloos_RAS304_F26/06-PCB-Layout/MainSubsystemPCB.pdf) and [PID firmware](https://cmloos.github.io/cmloos_RAS304_F26/07-PIC-Programs/PIC-Programs/). U1, U2 and U3 refer to the schematic labels.
- Walker Knaggs — [October schematic](https://wknaggs.github.io/wknaggs_RAS304_F26/04-Schematic/Subsystem%20RAS%20304.pdf) and [November Gerbers](https://wknaggs.github.io/wknaggs_RAS304_F26/04-Schematic/Knaggs_Walker_103.zip). The front copper file records the pad numbers and net names used here.
- Elijah Koiki — [Rev D schematic](https://kek-koiki.github.io/kkoiki_RAS304_F26/04-Schematic/Team103_Encoder_RevD_Schematic.pdf) and [encoder tests](https://kek-koiki.github.io/kkoiki_RAS304_F26/07-Microcontroller-Code/).
- Muhammad Ayaan Ahmad — [tool motor schematic](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/Pitch-Axis-Schematic.pdf) and [SOLO100 firmware](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/SOLO100.c).
- Microchip, [PIC18F57Q43 Curiosity Nano schematic, sheet 1](https://ww1.microchip.com/downloads/en/DeviceDoc/PIC18F57Q43_Curiosity_Nano_Schematics.pdf#page=1), debugger serial connections.
- Microchip, PIC18-Q43 family data sheet — [Table 21-1, PPS inputs](https://onlinedocs.microchip.com/oxy/GUID-61202E6F-BC03-4D81-AAB9-269E87F9B49C-en-US-22/GUID-3916552D-007F-4CDE-862D-269B25EAA2B0.html) and [Table 21-2, PPS outputs](https://onlinedocs.microchip.com/oxy/GUID-61202E6F-BC03-4D81-AAB9-269E87F9B49C-en-US-22/GUID-B6C0BEDD-12B4-491C-B6CE-052CF7FF2360.html), 48-pin columns.
