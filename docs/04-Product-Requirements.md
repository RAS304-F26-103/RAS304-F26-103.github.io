---
title: Product Requirements
---

# Product Requirements

**Two-axis robotic arm controller · Team 103 · December 2026**

## What the arm should do

A student enters a target for each of two joints. The controller needs to know where both shafts are before it can decide how to drive the motors. The [arm model](Resources.md#arm-and-enclosure) uses a passive pointer. An optional powered tool would need a separate motor, direction control and a local overcurrent cutoff. Its controller has no angle encoder.

Our [interview and benchmarking](03-User-Needs-and%20Benchmarking.md) identified two problems that make an arm hard to troubleshoot. A user can send a command without knowing whether it arrived, and a stopped shaft can have several causes. The design gives the operator separate ways to check the command, the encoder counts and the tool fault state.

## What changed after the September design

The September 18 proposal assigned one driver to each joint and used another board for a strain gauge and thermistor. Walker’s layout provides two motor channels, so we can use one board for both joints. Elijah’s board supplies and reads both encoders. Connor’s controller works with pairs of targets and positions. Our proposed use for Ayaan’s original pitch board is a separate tool motor.

The original design also treated the eight wires as one shared bus. The main controller has three separate connectors. For example, pin 5 on the tool board’s J3 can carry a fault, while pin 5 on its serial header J4 has no connection. The [pin tables](Connections.md) distinguish these links.

## Requirements and test results

The IDs below follow the September requirements so the original targets can be compared with the hardware.

| ID | Target | How to check it | Current evidence |
| --- | --- | --- | --- |
| REQ-HW-01 | Each board supplies 5.0 ± 0.2 V to its logic from the nominal 9 V input, with local regulation, fuse protection and a power indicator. | Check the regulator and each supply pin against local ground at idle and under load. | The debugger reported 5.02 V at Ayaan’s PIC. The remaining rails and loaded readings need meter checks. |
| REQ-HW-02 | Use eight-pin connections with a common ground on pin 8. | Compare both connector drawings, check the unpowered cable end to end and verify signal direction at each receiver. | Three proposed cables are mapped. Walker’s H4 and the main header use different numbering conventions. |
| REQ-HW-03 | Use the assigned PIC18F57Q43 platform and independent custom circuits for each subsystem. | Compare each assembled board with its schematic, layout and parts list. | The four designs identify the PIC and their local circuits. Final inspection covers substitutions and rework. |
| REQ-SW-01 | Move both axes through at least 90° and complete 10 consecutive coordinated cycles. | Calibrate encoder counts per joint revolution, log both targets and measured angles, and compare starting and ending positions. | Both encoder inputs detected reversals. Coordinated travel and repeatability remain unmeasured. |
| REQ-SW-02 | Disable all motor outputs within 20 ms of a shared fault. | Capture the fault edge and the last active output on each driver with a scope. | Ayaan’s board can inhibit its own output. The proposed serial links do not distribute a hardware stop to all boards. This target remains open. |
| REQ-SN-01 | Originally, produce 0–5 V for a 0–2 kg load using a strain gauge. | The original test required known weights and a calibrated amplifier. | The current build has no load cell or dedicated temperature board. Motor current cannot establish payload mass. |

## Subsystem checks for the revised design

| Function | Acceptance check | Status |
| --- | --- | --- |
| Joint feedback | Each count increases for one shaft direction and decreases for the other. | Both channels passed the direction test in MPLAB X. |
| Joint commands | A known pair of targets and positions produces the expected pair of drive values at the intended receiver. | Packet formats are defined. Delivery and direction handling still need a combined test. |
| Tool control | Select either direction locally and remove the drive command when SW1 is released. | Standalone motor motion was observed at 80% duty. The final program also has a 100% setting. |
| Tool current protection | Measure the threshold and the time between the comparator switching and both drive inputs going low. | The nominal estimate is 0.449 A. The injected fault test checks a different part of the circuit. |

The [software design](07-Software%20Proposal.md) shows where a signed encoder count must be converted to an angle and where the joint drivers need a direction convention.
