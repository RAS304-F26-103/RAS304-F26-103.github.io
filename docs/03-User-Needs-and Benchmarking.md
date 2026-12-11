---
title: User Needs and Benchmarking
---

## 1. Stakeholder Mapping

The proposed arm has two joint motors and a separate motor at the tool end. A student should be able to tell which motor received a command, whether its shaft turned and why the drive stopped.

### Stakeholders list

| Stakeholder | Role | How to find their voice | Technical / Non-Technical |
|---|---|---|---|
| Operator | Person who controls the robot | Technical forums, operator manuals, expert interviews | Technical |
| Maintainer | The person who repairs the robot | Technical forums, service bulletins, parts supplier reviews | Technical |
| Firmware integration lead | Developer who writes drivers and bus communication routines | Microcontroller subreddits, GitHub issues, MCU application notes | Technical |
| Hardware System | The robot itself | specifications, failure mode analysis, industry standards | Technical |
| Manufacturer | The person or group who actually makes the robot | forums, manufacturing documents, schematics | Technical |

---

## 2. Expert user interview

**Interviewer:** Connor Loos  
**Interviewee:** Jake Okun - Robotics Professor at ASU  

**Q1: What functions and features do you desire in a motor controller?**  
A1: I want precise position and speed control, smooth motion, easy tuning, built-in safety features, and reliable communication with the rest of the system. Real-time feedback and fault diagnostics are also very important.  

**Q2: What problems have you found to frequently occur in common motor controllers?**  
A2: The most common issues are difficult configuration, poor documentation, communication errors, and limited diagnostic information when something goes wrong.  

**Q3: What sort of things do you think a student would want to have in a motor controller in a robotic arm? For example, what things do you think would make it better for students to use the Dobot Robotic arms?**  
A3: Students would benefit from a simple, user-friendly interface, clear error messages, built-in safety limits, easy calibration, and example code for common programming languages. Good documentation and visualization tools for motor status and movement would also make learning much easier.  

---

### How the interview shaped the design

Professor Okun identified communication errors and limited diagnostics as problems during setup. Those problems can look identical at the shaft. A motor that stays still could be waiting for a command, blocked by a fault or disconnected. On the tool-end board, the indicators help narrow down the cause before we check the motor leads. D4 and D5 indicate power, D7 indicates a disarmed drive, and a status request reports the operating state and fault input.

For position feedback, the first check is whether the shaft count changes in the expected direction. On the encoder board, both counts rose on the first run and fell on reversal. Encoder 2 went from 46,089 to 10,164. Its reading stayed positive even though the change was −35,925 counts. That distinction matters when a student is trying to check direction. Measuring joint angle still requires a reference position and a conversion from counts to degrees.

See the [tool-end motor controls and indicators](https://mahmad62asu.github.io/RAS304-Individual-Datasheet/microcontroller-code.html) and the [encoder bench results](https://kek-koiki.github.io/kkoiki_RAS304_F26/07-Microcontroller-Code/).

## 3. Voice of the customer benchmarking

We compared four products at different points in the control system. The servo test covers mechanical repeatability. The controller documentation covers feedback, setup and reporting faults. The tables summarize the sources and the needs we drew from them. Prices are from the original comparison.

| Benchmark | What stood out | How it applies to our design |
| --- | --- | --- |
| Feetech STS3215 | The test measured the end of a lever as well as the encoder steps. | Counts give us a first indication of motion. To assess repeatability, measure the joint at the same target after approaching from both directions. |
| STEPFOC | The LED shows a general state and a command reports the specific error. | The tool-end board LEDs give a quick check. The `?` reply adds the fault level, mode and raw ADC readings from the current sensor. |
| ODrive S1 | Its absolute feedback and input filtering address startup and noise. | The Rev D encoder board filters its A/B signals. Its incremental counts start at zero, so a known reference is needed after a reset. |
| REV SPARK MAX | USB setup allows testing before the full system is connected. | The Nano debugger gives a way to inspect both shaft counts while the controller link is still being integrated. |

### Search #1

**Keywords:** "Robotic Arm Servomotor"  
**Source:** Robo9, [Testing of Feetech STS3215 Servomotor](https://robonine.com/testing-of-feetech-sts3215-servomotor-backlash-repeatability-and-torque/)

#### Selected Product

**Product Under Discussion:** Robotic arm Serial Bus Servo Motor

* **Price:** $19.90
* **Model:** STS3215 serial bus servo (12 V, 30 kg·cm stall torque, 360° magnetic encoder)

##### Positive Comments

| Benchmark observation | User need | Type |
|---|---|---|
| Robo9 measured ±0.3 mm at the tip of a 10 cm lever, or approximately 0.17°. | 1. Check joint repeatability at a known distance from the axis. | Implicit |
| The observed deviation was about two encoder steps. | 2. Compare actual spread with the smallest change the encoder can resolve. | Explicit |
| The 12 V servo combines a 12-bit encoder with a geared output rated at 30 kg·cm stall torque. | 3. Select a motor and position sensor that fit the joint and supply. | Explicit |

##### Negative Comments

| Benchmark observation | User need | Type |
|---|---|---|
| The probe took up some mechanical slack during the test. | 1. Repeat the test with the intended load on the joint. | Implicit |
| A 0.5° gearbox clearance corresponds to about 0.87 mm at 10 cm. | 2. Limit mechanical play when the joint changes direction. | Implicit |
| One encoder step represents roughly 0.153 mm at the same radius. | 3. Choose resolution based on the required accuracy at the end of the arm. | Explicit |

---

### Search #2

**Keywords:** "Robotic Arm Controller"  
**Guide:** [STEPFOC Docs](https://docs.source-robotics.com/STEPFOC-docs/103/troubleshooting/)

#### Selected Product

**Product Under Discussion:** Robotic arm stepper motor controller

* **Price:** €74.00
* **Vendor:** Source Robotics Website  

##### Positive Comments

| Benchmark observation | User need | Type |
|---|---|---|
| STEPFOC distinguishes normal operation, calibration and a fault with different LED patterns. | 1. Recognize the operating state without opening a terminal. | Implicit |
| A UART query or CAN message returns the active errors. | 2. Read the specific cause of a stop. | Implicit |
| The setup guide specifies a 1 mm gap between the magnet and encoder. | 3. Make the sensor mounting requirements clear during assembly. | Implicit |

##### Negative Comments

| Benchmark observation | User need | Type |
|---|---|---|
| The same fault indicator covers several errors, including current and encoder faults. | 1. Provide enough detail to distinguish power and feedback problems. | Implicit |
| An error can return immediately if the underlying condition remains. | 2. Show whether a fault is still present before restarting. | Implicit |
| The guide lists incorrect magnet alignment as a possible cause of setup problems. | 3. Allow the sensor position to be checked before calibration. | Implicit |

---

### Search #3

**Keywords:** "ODrive S1 robotic motor controller troubleshooting"  
**Sources:** [ODrive S1 Product Page](https://shop.odriverobotics.com/products/odrive-s1) and [Troubleshooting](https://docs.odriverobotics.com/v/latest/troubleshooting/troubleshooting.html)

#### Selected Product

**Product Under Discussion:** ODrive S1 Motor Controller

* **Price:** $149 USD

##### Positive Comments

| Benchmark observation | User need | Type |
|---|---|---|
| The S1 supports two absolute encoders on one axis. | 1. Establish position when the system starts. | Explicit |
| The board includes a motor thermistor input circuit. | 2. Provide a way to monitor heating if the application requires it. | Explicit |
| Its feedback connector has a locking mechanism. | 3. Keep the harness connected during motion. | Explicit |

##### Negative Comments

| Benchmark observation | User need | Type |
|---|---|---|
| ODrive identifies long encoder cables and nearby motor wiring as possible noise sources. | 1. Keep feedback wiring away from high-current leads. | Latent |
| Excessive velocity gain can cause vibration at rest. | 2. Make it possible to tune for a steady hold. | Latent |
| Shaft speed can exceed the encoder’s operating range. | 3. Check the maximum speed the position sensor can track. | Latent |

---

### Search #4

**Keywords:** "Spark max motor controller troubleshooting"  
**Sources:** [REV Robotics SPARK MAX](https://www.revrobotics.com/rev-11-2158/) and [Troubleshooting](https://docs.revrobotics.com/brushless/spark-max/troubleshooting)

#### Selected Product

**Product Under Discussion:** SPARK MAX Motor Controller

* **Vendor:** REV Robotics  
* **Price:** $100

##### Positive Comments

| Benchmark observation | User need | Type |
|---|---|---|
| The controller includes a closed-loop mode. | 1. Run time-sensitive control calculations near the motor. | Implicit |
| A USB-C port allows configuration from a PC. | 2. Make each board testable on its own. | Explicit |
| The SPARK MAX supports PWM, CAN and USB. | 3. Document which interface to use for setup and which to use for operation. | Explicit |

##### Negative Comments

| Benchmark observation | User need | Type |
|---|---|---|
| REV lists platform restrictions for CAN and USB control. | 1. Specify supported tools and message formats before integration. | Explicit |
| The motor must stay within the electrical limits of the driver. | 2. Let an operator identify an overcurrent stop and check the cause before another run. | Explicit |
| The continuous and short-duration current ratings differ. | 3. Account for both startup current and sustained overloads when choosing protection. | Explicit |

---

## 4. Grouped and Prioritized List of 75 Unique User Needs

This list records what we considered at the start of the project. The [product requirements](04-Product-Requirements.md) identify the targets for the final boards. The [design concepts](05-design-ideation.md) explain which ideas we combined and why.

### On-board Computation
*The controller should give the other boards timely access to calculated motor commands.*

1. Forward kinematics solving
2. Inverse kinematics solving
3. Internal PID for ensuring the position of the arm is held
4. Controller should be able to take the fastest "route" to the desired position
5. Controllers should be able to reference one another to achieve a desired position
6. Controller should be able to move smoothly
7. Motor controller should be able to handle as much kinematic computation as possible in order to free up the host computer

### On-board Features
*The controller should be able to act as independently as possible from the main system to ensure that minimal computational power is taken from the main controlling system.*

1. PWM control
2. USB-C connection
3. Direct motor power from controller board
4. Precise control for repeatability
5. Collision detection
6. Self collision prevention
7. Calibration should be stored locally
8. Controller should be able to "understand" if other magnetic fields are messing with the main one
9. Controller should avoid vibrating once it has reached a specified position
10. Controller shouldn't "rubber band" around the set point
11. Poor positional feedback should be able to be sorted out
12. Controller should be able to store a custom ID internally
13. Controller should be able to show that it is receiving power
14. Controller should be able to show what its current state is

### On-board Components
*The controller should include a controller, an angle encoder, error indication LEDs, and a dedicated watchdog timer to ensure proper functioning.*

1. Angle encoders
2. Error indication lights
3. Watchdog timer

### Computational Feedback
*The controller should be able to get data from its sensors and communicate that feedback to the user.*

1. Joint position output
2. Joint torque output
3. Motor temperature feedback
4. Motor current draw feedback
5. Error reporting to computer with specific information
6. Significant quantities of poor positional feedback should throw an error
7. Significant quantities of poor temperature feedback should throw an error
8. Significant electrical noise should throw an error before it damages the controller
9. Significant force feedback errors should throw an error
10. Significant force beyond a settable limit should throw an error, but the current position should be held
11. Significant current feedback errors should throw an error
12. Significant current draw beyond the motor's indicated limit should throw an error
13. Attempts to path to a zone which is sandwiched between two dead zones should throw an error
14. Controller should be able to detect a stall and throw an error

### Safety Functions
*The controller should have safeguards to prevent overheating, shorts, and dangerous movements of the arm.*

1. Errors automatically clear when solved
2. Errors are ranked on their severity
3. Safety boundary constraints
4. Automatic temperature shutoff
5. Protect the controller against excessive current with a fuse. Address overvoltage separately.
6. The controller should be able to understand the position of the arm immediately after being started up
7. Controller should be able to have an emergency shut off command which cuts power to the motor
8. Controller should be able to stop mid-movement from an external command
9. Controller should be able to change movement directions mid-movement from an external command
10. Powering on the controller shouldn't make the arm move sporadically

### Board Specs
*The controller should be small but hardy in order to improve the range of use cases.*

1. Ambient temperature range from 0–50 °C
2. Controller should be capable of withstanding external electrical noise
3. The controller should consume minimal power
4. Controller should be compact
5. Internal wires which may be prone to getting hot should be kept away from other wires which are sensitive to damage

### Quality Control
*The controller's PCB should be designed with reliability in mind to ensure that the end product will last.*

1. Angle encoder should be of good quality
2. The board itself should be thoroughly tested to ensure its capabilities are known

### Customizability
*Each and every parameter should be able to be changed by the end user to improve the range of applications that this controller can be used for.*

1. PID parameters are configurable
2. Different gear ratios should be able to be taken into account
3. Controller code should be open source
4. Controller should be able to take in "deadzones" to avoid
5. Controller should be able to have its rotation speed controlled
6. Controller should be able to have its rotation acceleration controlled
7. Controller should be able to have its rotation jerk controlled

### Quality of Life
*The controller should be easy to install and program from a variety of methods and languages.*

1. Homing/calibration of the controller should be simple
2. It should be possible for the controller to understand if it needs to be recalibrated
3. Controller should be able to work with both degrees and radians
4. Attempts to give dead zones which have a good zone between them should throw a warning
5. Driver should be able to interface with Java
6. Driver should be able to interface with C languages
7. Driver should be able to interface with Python
8. Controller should be able to be easily swapped out with another controller of the same model
9. Controller should be easy to install
10. Components of the PCB should be clearly labelled
11. The controller should have a clear diagram in its manual
12. The controller’s code should be well documented to ensure an end user understands what each function does
13. Parameters which may be dangerous to edit should be clearly identified as such
