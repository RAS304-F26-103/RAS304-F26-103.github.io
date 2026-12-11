---
title: Team Organization
---

## Team Charter

> We share the work across four boards. Each member is responsible for the design, testing and documentation of their own board. When a change affects a connector, a message or another member’s test, we share it with the group before connecting the boards.

## Product Mission Statement

> Build a robotic arm controller that students can test one board at a time. A student should be able to follow a command from the computer to a joint motor, see how the encoder measures motion and explain what stops a motor during a fault.

## Roles and responsibilities

| Member | Team role | Hardware and software |
| --- | --- | --- |
| Elijah Koiki | Team coordinator | Conditions the four encoder signals and counts changes in both directions. |
| Ayaan Ahmad | Project planner | Controls a separate DC motor, measures the driver return current and handles local shutdown. |
| Connor Loos | Assignment leader | Reads position targets and calculates a drive value for each joint. |
| Walker Knaggs | Project monitor | Provides the motor driver channels for the two arm joints. |

The main controller has three headers for the other three boards. Our [connection table](Connections.md) lists both ends of each proposed cable. The [organization appendix](Appendix/App-Team-Org.md) records our meeting schedule and communication plan.
