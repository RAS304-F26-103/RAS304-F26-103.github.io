---
title: Software Design
---

# Software Design

[Robotic arm code and individual firmware](Resources.md#robotic-arm-code)

The main controller works with angles. The encoder board counts changes on four input pins. The motor driver needs a command for each joint. We kept those jobs separate so a shaft can be checked in the debugger before connecting the control loop. The tool motor has its own buttons, current measurement and shutdown circuit.

## From a target angle to a drive value

![Proposed sequence of position, drive and tool messages](image/sequence.svg)

Connor’s host script converts each target in degrees to a number between 0 and 4095. The main PIC code reads target pairs on UART2. Using the Nano’s USB bridge would require [changing that UART assignment](Connections.md#how-the-serial-ports-fit). When a position pair arrives on UART4, the controller divides each value by 4095 and subtracts the measured position from the target. It updates the two control loops independently.

At startup, `PID_Init` sets both targets to 0.5, halfway through the normalized range. If a position packet arrives before the first PC command, the controller can calculate a nonzero drive value using that default. The proposed startup check in Version 2.0 would keep both outputs disabled until the controller receives a fresh target and a valid position pair.

The published code sets the proportional gain to 1 and the integral and derivative gains to zero. The output is limited to the range 0 to 1 and multiplied by 255. For example, a target of 3072 and a reading of 1024 give an error of 2048 / 4095. The program sends 127 after conversion to an integer. Reversing those values gives zero because the negative part is clipped. This is why reversing a joint needs an agreed direction command.

The [message table](06-team-block-diagram.md#message-structure) shows the two different packet lengths. The PC script listens for a reply over USB, while the main program writes its drive bytes to UART4. For the PC to display the drive bytes, the controller would also need to send a copy over the configured host link.

## Encoder feedback

Elijah’s PIC reads RB0–RB3 in one operation. Each pair of bits represents one encoder. The previous and current states select an entry in a table that adds one, subtracts one or leaves the count unchanged. A jump that changes both bits gives zero because there is no unique direction for the missed transition.

| Input | Start | After first run | After reverse run | Change during reversal |
| --- | ---: | ---: | ---: | ---: |
| J2 | 0 | 31,383 | −42,715 | −74,098 |
| J3 | 0 | 46,089 | 10,164 | −35,925 |

J3 ended above zero after the reverse run. Subtracting 46,089 from 10,164 shows the reversal. This test establishes direction on both inputs. Converting the readings to joint angles still requires a zero reference and counts per joint revolution. The encoder program currently leaves its team UART idle.

## Tool motor and fault handling

![Tool firmware states including the separate fault test](image/tool-states.svg)

A short press of SW0 selects one of four settings. SW1 starts a jog after the inputs settle. Releasing it clears both PWM outputs. Holding SW0 while idle starts a separate test with the drive commands at zero. Q1 then pulls the fault line low. The PIC checks whether the line went low and returned high. A completed test ends in DEMO_TRIP. A fault during motion ends in LOCKED. D6 flashes rapidly in both states. The Nano’s LED0 stays on for DEMO_TRIP and off for LOCKED.

The board still replies with `PITCH` because that is the name in its original firmware. The reply reports the selected direction and duty, the current logic level of the fault input, the latest ADC sample and the peak sample during the jog. A stored lockout can remain after the electrical input clears. The state field and the fault field answer different questions.

## Version 2.0

### Give each cable one job

Connor’s schematic shows three headers with different PIC pins. Ayaan’s J4 uses only two signals and a ground, while Walker’s H4 numbers its rows differently. On a second layout we would put the signal name and pin number beside each header and use the same keyed footprint on all four boards. A small test pad for each transmit and receive line would let us see whether a byte left one PIC and arrived at the other. That would make a missing reply easier to trace than probing an installed ribbon cable.

We would also decide which PIC peripheral serves each header before routing the PCB. The [proposed connections](Connections.md) use separate pins for UART4 receive and transmit. That arrangement works as a design choice only if the position source and the joint driver share serial settings. Giving each link a return path would let the driver acknowledge a command and report a fault. The main board could then send the result to the host on the same USB connection used to enter targets.

### Keep position and direction together

A shaft can be on either side of its target. The current drive format loses that information when the controller clips a negative result to zero. We would add a direction field for each joint and keep zero as a distinct stop command. Each output would have an enable input that defaults to off. A missing packet, startup or a controller reset would leave the outputs disabled until a valid command arrives.

On Elijah’s Rev D schematic, the four conditioned phases reach RB0 through RB3 and are accessible at TP4 through TP7. We would keep those probe points and count transitions with a peripheral or interrupt routine that can keep up while the PIC sends a packet. We would apply a known number of pulses to both inputs and compare the expected and recorded totals at increasing rates. That gives us a measured speed limit for the decoder. We would also add a reference switch per joint so a reset has a known mechanical starting position.

### Make a shared fault measurable

Ayaan’s U5 can clear U6 locally, but J4 has no fault connection. The optional fault at J3 pin 5 does not reach both joint drivers through the proposed harness. We would reserve a dedicated fault conductor on the next board set and route it to the enable circuitry on every driver. A single defined pull-up and compatible open-collector outputs would let any participating board request a stop without two outputs driving opposite levels.

We would give the main controller a separate way to record which board requested the stop. It could report that cause after the drivers are disabled, even if the serial messages arrive late. To test the 20 ms requirement we would capture the fault edge and each driver’s enable signal on the same scope trace. The last output to turn off determines whether the whole system meets the target. We would repeat the check while the host is sending commands and require a deliberate reset before motion can resume.

## Original software diagrams

These proposal figures show how the project started. The temperature flowchart records an earlier idea. The current tool board measures motor current.

![Original main loop and calculations](image/MainController.png)

![Original temperature proposal](image/thermalsoftware.png)

![Original motor and encoder flowcharts](image/MotorControlandEncoder.png)

[Diagram sources (ZIP)](image/Team103-Diagrams.zip) · [Board drawings and programs](Resources.md)
