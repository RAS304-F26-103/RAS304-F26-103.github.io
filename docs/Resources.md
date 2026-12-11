---
title: Resources
---

# Resources

## System drawings

![Proposed four-board arrangement for the joint motors, encoders and tool](image/system.svg)

The solid lines show each board’s function. The dashed lines show the connections we still need to verify on the complete arm. The [connection tables](Connections.md) give the pin numbers at both ends.

- [System block diagram, UML and original figures (ZIP)](image/Team103-Diagrams.zip)
- [Concept sketches and editable drawings (ZIP)](image/Team103-Concept-Sketches.zip)

## Subsystem tests

Ayaan’s [motor demonstration](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/microcontroller-code.html#bench-demonstration) shows the motor connected to J6. The board drove it at 80% duty on the bench. The [tool program](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/SOLO100.c) keeps local button control and supports a status request and stop over serial.

Elijah’s [encoder tests](https://kek-koiki.github.io/kkoiki_RAS304_F26/07-Microcontroller-Code/) show the assembled board and the changes in both counts. Connor’s [main program](https://cmloos.github.io/cmloos_RAS304_F26/07-PIC-Programs/PIC-Programs/) takes angle targets and measured positions in pairs. A combined test needs the encoder readings converted to the same scale and a receiver on Walker’s board.

## Circuit drawings and fabrication files

| Board | Files | What to look for |
| --- | --- | --- |
| Main controller | [Schematic](https://cmloos.github.io/cmloos_RAS304_F26/04-Schematic/MainSubsystemSchematic.pdf) and [PCB](https://cmloos.github.io/cmloos_RAS304_F26/06-PCB-Layout/MainSubsystemPCB.pdf) | Locate the three sets of signal pins on U1, U2 and U3. |
| Motor driver | [Schematic](https://wknaggs.github.io/wknaggs_RAS304_F26/04-Schematic/Subsystem%20RAS%20304.pdf) and [manufacturing ZIP](https://wknaggs.github.io/wknaggs_RAS304_F26/04-Schematic/Knaggs_Walker_103.zip) | Check H4 against the later copper layout before making the cable. |
| Encoder board | [Rev D schematic](https://kek-koiki.github.io/kkoiki_RAS304_F26/04-Schematic/Team103_Encoder_RevD_Schematic.pdf) and [PCB](https://kek-koiki.github.io/kkoiki_RAS304_F26/06-PCB-Design/Team103_Encoder_RevD_PCB_Front_Back.pdf) | Follow the four phases from J2 and J3 through the conditioning stages to RB0–RB3. |
| Tool motor | [Schematic](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/Pitch-Axis-Schematic.pdf) and [PCB](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/pcb.html) | Trace R3 to the amplifier, comparator and latch. J4 is the serial header and J6 is the motor output. |
