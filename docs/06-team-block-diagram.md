---
title: Team Block Diagram
---

# Team Block Diagram

Walker’s two driver channels give us one output per joint. Elijah’s encoder board has two inputs, so each motor can have its own feedback signal. This leaves Ayaan’s board available for a separate tool motor. Connor’s board needs the two joint positions to update its control loops. The tool can run locally without an angle target.

![Four-board design with Connor’s controller, Elijah’s encoders, Walker’s joint driver and Ayaan’s tool motor](image/system.svg)

*Figure 1. Dashed arrows show our proposed connections. Motor motion and encoder direction were tested separately.*

[Download the editable diagrams and original figures (ZIP)](image/Team103-Diagrams.zip)

## How the boards connect

| Link | Proposed use | Reason |
| --- | --- | --- |
| Main U1 to Walker H4 | One pair of drive values | Walker has both joint outputs, so both commands have the same destination. |
| Elijah J6 to main U2 | Two joint positions | The two counters belong to the same board and can share a position packet. |
| Main U3 to Ayaan J4 | Status request, reply and stop | The third header leaves the first two free for the joint control loop. |
| Ayaan J3 | Auxiliary fault connection only if separately wired | The serial cable on J4 does not carry the hardware fault. |

The [team connection tables](Connections.md) identify both ends of each signal, ground on pin 8 and the numbering difference on Walker’s H4. Connector names U1–U3 come from Connor’s schematic. The physical cable and firmware assignments still need to be checked together.

## How this meets the requirements

Local regulation lets us check one PIC at a time under REQ-HW-01. Separate headers keep the three data paths identifiable under REQ-HW-02. For REQ-SW-01, each drive value must correspond to the correct shaft. We can check that pairing by moving just one joint and watching which encoder count changes. To claim a 90° move, we still need to calibrate the change in counts against a known angle.

The local tool cutoff supports part of REQ-SW-02. An overcurrent on that board clears its own enable latch. A coordinated stop requires an additional connection to both joint channels and a timing measurement. The [requirements table](04-Product-Requirements.md) tracks these tests separately.

## Message structure

We kept the two joint values together because Connor’s program updates both loops when a position packet arrives. Each frame below shows the byte order on the wire in hexadecimal. The lower byte of each angle comes first.

| Sender and destination | Frame | Meaning |
| --- | --- | --- |
| PC to main controller | `A5 lo1 hi1 lo2 hi2 5A` | Two targets, each scaled from 0 to 4095. |
| Position source to main UART4 | `AA lo1 hi1 lo2 hi2 55` | Two measured positions in the same units. Elijah’s checkoff program currently exposes raw counts in the debugger. |
| Main UART4 to driver | `AA drive1 drive2 55` | One unsigned byte per motor. The receiver still needs a direction convention. |
| Main to tool J4 | `3F` or `58` | ASCII `?` requests a text reply beginning with `PITCH`. ASCII `X` stops an active jog. |

Connor’s published code reads the PC packet on UART2. The Nano’s USB serial pins need a [different UART assignment](Connections.md#how-the-serial-ports-fit).

For example, a 90° target maps to 1023 when the host truncates 4095 × 90 / 360. A second target of 180° maps to 2047. The resulting packet is `A5 FF 03 FF 07 5A`. This example checks byte order before a motor is connected. The format uses a fixed length and start and end bytes. A valid frame can still contain a wrong or outdated value.

## Software diagrams

![UML sequence of a proposed joint update and a separate tool query](image/sequence.svg)

*Figure 2. The main controller needs a new position pair before it calculates the next drive packet. A tool status request runs independently.*

![State diagram for the local motor, its button inputs and the injected fault test](image/tool-states.svg)

*Figure 3. The tool controller has separate paths for an ordinary stop, a run fault and a deliberate fault test.*

## Five changes since the software proposal

1. **We separated the two joint outputs from the tool motor.** The original pitch label made it easy to assign two boards to the same joint. Figure 1 puts both joint outputs on Walker’s board and reserves Ayaan’s J6 for the tool. The angle calculations now have two destinations on one driver board.

2. **The main program updates on a complete position packet.** The proposal showed a general loop that calculated position, velocity and acceleration. Connor’s program stores targets when they arrive and runs both controllers when it receives a full measurement pair. Figure 2 shows why sending only a target cannot produce a new drive packet.

3. **We checked the encoder counts before converting them to angles.** The early encoder flowchart went directly from pulses to angles. Elijah’s firmware keeps two signed counts so a reversal can be checked without assuming a gearbox ratio. The missing step before the position message in Figure 2 is calibration against a known shaft angle.

4. **The tool controller checks current locally.** The early proposal expected a temperature reading and an alert from a separate sensor board. Ayaan’s circuit uses the voltage across R3 to monitor its own driver and the comparator can clear the latch directly. Figure 3 shows how the PIC records a fault even after the input returns high.

5. **A status request and a motion command have different effects.** The original plan grouped all motor commands together. The tool program accepts a status query while the board is idle and can stop a jog over UART, but SW1 still starts motion locally. The separate exchange in Figure 2 lets us test communication without starting the tool.

## Original subsystem diagrams

These two drawings show the initial connector assignments. The main drawing labels the third header for the earlier load and heat concept. Use Figure 1 and the connection tables for the revised proposal.

![Original main controller layout](image/MAIN%20Subsystem.drawio%20%282%29.png)

![Original dual motor controller layout](image/MotorControlBlockDiagramWalker.png)

[Software design and tests](07-Software%20Proposal.md) · [Individual datasheets](index.md#team-members-and-individual-datasheets)
