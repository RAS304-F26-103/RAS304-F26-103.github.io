---
title: Home
---

<center>
<h1>Motor Controller System</h1>
<strong>Team 103</strong><br>
RAS 304 · Fall 2026<br>
Arizona State University<br>
Professor Thangavelu
</center>

## Team Introduction

Our controller is designed for a robotic arm with two joints. The shoulder raises and lowers the arm, and the wrist rotates the tool. Connor’s board calculates how much to drive each motor from the requested angles and the measured shaft positions. Walker designed the two motor outputs, and Elijah’s board reads both shaft encoders. We plan to use Ayaan’s board for a separate motor at the tool end of the arm. It measures its own motor current and can stop that motor locally. The [team block diagram](06-team-block-diagram.md) shows how the boards fit together.

![Team 103 CAD view with four covered electronics bays on the left and the two-axis arm on the right](image/Team103-Arm-and-Enclosure.webp)

*Final CAD layout. The four boards sit in separate bays beside the arm. The wrist holds a removable pointer.* [Robotic arm code](Resources.md#robotic-arm-code) · [Assembly manual and CAD files](Resources.md#arm-and-enclosure) · [Bench tests](Resources.md#subsystem-tests)

## Team Members and Individual Datasheets

| Team member | Subsystem | Individual datasheet |
| --- | --- | --- |
| Ayaan Ahmad | Tool motor drive and current monitoring | [Motor controller](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/) |
| Connor Loos | Main controller and host communication | [Main controller](https://cmloos.github.io/cmloos_RAS304_F26/) |
| Elijah Koiki | Encoder signal conditioning and counting | [Encoder board](https://kek-koiki.github.io/kkoiki_RAS304_F26/) |
| Walker Knaggs | Motor driver for both joints | [Motor driver](https://wknaggs.github.io/wknaggs_RAS304_F26/) |

## Bench tests

Ayaan’s board turned a DC motor at 80% duty. Elijah measured a change in the direction of the counts on both channels when the shafts reversed. We tested these functions separately. The [connection tables](Connections.md) show the proposed wiring for a combined test.

The [software design](07-Software%20Proposal.md) explains what each program sends and receives. The [resources](Resources.md) include diagrams and links to the individual bench photos. Our [reflection](Reflection.md) covers the changes we would make on another build.
