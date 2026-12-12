---
title: Reflection
---

# Reflection

## Lessons learned

1. The name printed on a board can outlast its original job. Ayaan’s PCB says pitch, but Walker’s design has two motor channels and Elijah’s board reads two encoders. Once we drew the whole arm, it made more sense to use the extra drive for the tool.

2. Two connectors can look identical and have different jobs. The tool board has two eight-pin headers, but only J4 carries the serial reply. Looking at the actual pins cleared up which cable could carry a status request and why that cable could never carry the separate fault signal.

3. The schematic and the manufactured board can disagree. Walker’s later copper files show different signal assignments from the earlier drawing. Looking at the pad numbers and the nets saved us from treating the first drawing as a wiring guide for the final layout.

4. A power LED only tells us part of the story. The debugger showed 5.02 V at the tool controller even though a cached programming status file had shown zero. A fresh reading at a known point is more useful than a status window from an earlier connection.

5. A motor command can be present even when the shaft is still. During the tool test the motor made a sound before we saw it turn. Recording which setting produced visible motion gave us a result we could repeat and compare with the selected mode.

6. The change in a count tells us which way a shaft moved. Elijah’s J3 count fell from 46,089 to 10,164 when the shaft reversed. Looking only at the positive final value would have hidden the 35,925 counts in the opposite direction.

7. We need a mechanical reference before we can report a joint angle. The decoder counts valid transitions, while the main board expects a position between 0 and 4095. Without a zero and a measured number of counts per joint revolution, the same number would mean something different on each board.

8. Sending two drive values together keeps the joint order clear, but the values also need to describe direction. When the measured position is above the target, the main program clips a negative result to zero. An explicit direction field would distinguish a reverse request from a stop.

9. A small component substitution changed the expected trip point. The 43 kΩ resistor at R7 lowered the nominal threshold from about 0.486 A to 0.449 A. Updating the calculation alongside the schematic made the difference visible before a current test.

10. A fault test should say exactly what it exercises. Q1 lets us pull the fault input low without stalling a motor. That checks how the circuit and program react to a fault signal. We still need a separate current measurement for the comparator threshold and a timing trace for a stop across all boards.

## Recommendations for future students

1. Draw one complete cable table with both board owners before routing either PCB, and print the connector footprints at actual size.
2. Learn how to measure each supply rail and trace a signal from a connector to the PIC before installing the motor driver.
3. Agree on a sample serial packet, including byte order, units, direction and a stop value, then test the same packet at both ends.
4. Photograph both sides of each bare and assembled board and record component substitutions while the parts are still on the bench.
5. Reserve a lab session for the assembled system after individual checkoffs, with time to repeat the test if a cable or program changes.
