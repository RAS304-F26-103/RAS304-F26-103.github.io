---
title: Resources
---

# Resources

## Arm and enclosure

![CAD view of the four vented electronics bays and the robotic arm with the pointer installed](image/Team103-Arm-and-Enclosure.webp)

*Final CAD layout of the arm and enclosure.*

In the rush on the last day, we forgot to take a final photo and record a video of the assembled arm. The photos and video we have show [individual subsystem tests](#subsystem-tests).

The shoulder motor raises the boom in pitch. The wrist motor rolls the pointer about the boom’s axis. The model measures 124 mm from the shoulder to the tool face and 161 mm to the pointer tip. The pointer attaches with two screws. Ayaan’s separate tool motor was tested on the bench and has no mount in this model.

The enclosure has four bays. Elijah’s encoder board uses fixed mounting posts. The other three trays use adjustable supports so each board can line up with its own mounting holes.

- [Arm and enclosure CAD (ZIP)](image/Team103-Robot-Arm.zip) includes 23 part models in STEP and STL, two STEP assemblies, the Blender model, build scripts and print lists.
- [Illustrated assembly manual (PDF)](image/Team103-Illustrated-Assembly-Manual.pdf) covers the arm, cable routing, trays and removable tools. See page 7 for the electronics.

## Robotic arm code

The mechanical design uses two Python scripts. Save them together and run [build_arm.py](arm/build_arm.py) first to generate the arm, the electronics trays and the STEP assembly. Then run [build_accessories.py](arm/build_accessories.py) to generate the optional tools and stands. Both scripts use CadQuery and trimesh.

The controllers run separate programs. The table lists what each program does and which parts of the arm it covers.

| Program | Function |
| --- | --- |
| [Connor’s main controller and PC test program](https://cmloos.github.io/cmloos_RAS304_F26/07-PIC-Programs/PIC-Programs/) | The PC script sends two target angles. The PIC code calculates two drive values when a position packet arrives. |
| [Elijah’s encoder firmware](firmware/Encoder-main.c) | The PIC counts changes on both encoder inputs. The bench version shows signed counts in MPLAB X and leaves its serial port idle. |
| [Ayaan’s tool motor firmware](firmware/Tool-motor.c) | The buttons select direction and duty and control the motor at J6. The PIC monitors its current signal and reports local status over J4. |

The [software design](07-Software%20Proposal.md) explains what still needs to be connected and tested before the joint motors can follow commands from the PC.

## System drawings

![Proposed four-board arrangement for the joint motors, encoders and tool](image/system.svg)

The solid lines show each board’s function. The dashed lines show the connections we still need to verify on the complete arm. The [connection tables](Connections.md) give the pin numbers at both ends.

- [System block diagram, UML and original figures (ZIP)](image/Team103-Diagrams.zip)
- [Concept sketches and editable drawings (ZIP)](image/Team103-Concept-Sketches.zip)

## Subsystem tests

| Tool motor board | Encoder board |
| --- | --- |
| ![Ayaan’s motor controller wired to a DC motor at J6](image/Tool-motor-bench.webp) | ![Elijah’s powered Rev D board with an encoder harness connected](image/Encoder-bench.webp) |
| The tape on the shaft makes rotation visible in the [motor video](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/microcontroller-code.html#bench-demonstration). | The green LED shows power. The [signed counts](07-Software%20Proposal.md#encoder-feedback) show how each shaft responded to reversal. |

Ayaan’s [assembled board](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/pcb.html#finished-front) drove the motor at J6 at 80% duty on the bench. The [tool program](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/SOLO100.c) keeps local button control and supports a status request and stop over serial.

Elijah’s [encoder tests](https://kek-koiki.github.io/kkoiki_RAS304_F26/07-Microcontroller-Code/) show the assembled board and the changes in both counts. On reversal, the J2 count changed by −74,098 and the J3 count by −35,925. Converting those changes to angles requires a calibration for each shaft.

A combined test needs encoder readings in the same units as Connor’s targets and a receiver on Walker’s board.

## Circuit drawings and fabrication files

| Board | Files | What to look for |
| --- | --- | --- |
| Main controller | [Schematic](https://cmloos.github.io/cmloos_RAS304_F26/04-Schematic/MainSubsystemSchematic.pdf) and [PCB](https://cmloos.github.io/cmloos_RAS304_F26/06-PCB-Layout/MainSubsystemPCB.pdf) | Locate the three sets of signal pins on U1, U2 and U3. |
| Motor driver | [Schematic](https://wknaggs.github.io/wknaggs_RAS304_F26/04-Schematic/Subsystem%20RAS%20304.pdf) and [manufacturing ZIP](https://wknaggs.github.io/wknaggs_RAS304_F26/04-Schematic/Knaggs_Walker_103.zip) | Check H4 against the later copper layout before making the cable. |
| Encoder board | [Rev D schematic](https://kek-koiki.github.io/kkoiki_RAS304_F26/04-Schematic/Team103_Encoder_RevD_Schematic.pdf) and [PCB](https://kek-koiki.github.io/kkoiki_RAS304_F26/06-PCB-Design/Team103_Encoder_RevD_PCB_Front_Back.pdf) | Follow the four phases from J2 and J3 through the conditioning stages to RB0–RB3. |
| Tool motor | [Schematic](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/Pitch-Axis-Schematic.pdf) and [PCB](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/pcb.html) | Trace R3 to the amplifier, comparator and latch. J4 is the serial header and J6 is the motor output. |
