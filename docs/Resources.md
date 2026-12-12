---
title: Resources
---

# Resources

## Arm and enclosure

![CAD view of the four vented electronics bays and the robotic arm with the pointer installed](image/Team103-Arm-and-Enclosure.webp)

*Final CAD layout of the arm and enclosure.*

In the rush on the last day, we forgot to take a photo and record a video of the assembled system. Our [bench photos, motor video and encoder readings](#subsystem-tests) cover the individual subsystem tests.

The shoulder motor raises the boom in pitch. The wrist motor rolls the pointer about the boom’s axis. The model measures 124 mm from the shoulder to the tool face and 161 mm to the pointer tip. The pointer attaches with two screws. Ayaan’s separate tool motor was tested on the bench and has no mount in this model.

The enclosure has four bays. Elijah’s encoder board uses fixed mounting posts. The other three trays use adjustable supports so each board can line up with its own mounting holes.

- [Arm and enclosure CAD (ZIP)](image/Team103-Robot-Arm.zip) includes 23 part models in STEP and STL, two STEP assemblies, the Blender model, build scripts and print lists.
- [Illustrated assembly manual (PDF)](image/Team103-Illustrated-Assembly-Manual.pdf) covers the arm, cable routing, trays and removable tools. See page 7 for the electronics.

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

Connor’s [main program](https://cmloos.github.io/cmloos_RAS304_F26/07-PIC-Programs/PIC-Programs/) takes angle targets and measured positions in pairs. A combined test needs the encoder readings converted to the same scale and a receiver on Walker’s board.

## Circuit drawings and fabrication files

| Board | Files | What to look for |
| --- | --- | --- |
| Main controller | [Schematic](https://cmloos.github.io/cmloos_RAS304_F26/04-Schematic/MainSubsystemSchematic.pdf) and [PCB](https://cmloos.github.io/cmloos_RAS304_F26/06-PCB-Layout/MainSubsystemPCB.pdf) | Locate the three sets of signal pins on U1, U2 and U3. |
| Motor driver | [Schematic](https://wknaggs.github.io/wknaggs_RAS304_F26/04-Schematic/Subsystem%20RAS%20304.pdf) and [manufacturing ZIP](https://wknaggs.github.io/wknaggs_RAS304_F26/04-Schematic/Knaggs_Walker_103.zip) | Check H4 against the later copper layout before making the cable. |
| Encoder board | [Rev D schematic](https://kek-koiki.github.io/kkoiki_RAS304_F26/04-Schematic/Team103_Encoder_RevD_Schematic.pdf) and [PCB](https://kek-koiki.github.io/kkoiki_RAS304_F26/06-PCB-Design/Team103_Encoder_RevD_PCB_Front_Back.pdf) | Follow the four phases from J2 and J3 through the conditioning stages to RB0–RB3. |
| Tool motor | [Schematic](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/Pitch-Axis-Schematic.pdf) and [PCB](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/pcb.html) | Trace R3 to the amplifier, comparator and latch. J4 is the serial header and J6 is the motor output. |
