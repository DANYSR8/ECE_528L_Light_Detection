# ECE 528/L - Robotics and Embedded Systems with Lab
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Light Detection (I2C)

### Overview:

This lab aims to use the OPT3001 ambient light sensor to measure light intensity and to control the robot's behavior based on varying light conditions. This is done by measuring lux with the OPT3001, which communicates using the I2C protocol.

### Components Used:
The Light Detection (I2C) lab interfaces with the following:
* Pololu Gearmotor with Encoder - [Product Link](https://www.pololu.com/product/3675)
* OPT3001 Ambient Light Sensor - TI BP-BASSENSORSMKII BoosterPack - [Product Link](https://www.ti.com/tool/BP-BASSENSORSMKII)

* Oscilloscope and probes
* Breadboard
* Jumper wires


### Analysis and Results:

---
#### Pre-Lab
***Pre-Lab Questions***

**1. What is lux? What formula is used to calculate the lux measured by the OPT3001 Ambient Light Sensor? Refer to the [OPT3001 Datasheet](https://www.ti.com/lit/ds/symlink/opt3001.pdf?ts=1795598275466) in the Result Register section (7.6.1.1.1).**

Lux is the measure of the intensity of light. The OPT3001 measures this in the range "as visible by the human eye," so other wavelengths are filtered out. The equation used by the OPT3001 to calculate lux is as follows:


$$
lux = LSB_{Size} * R[11:0]
$$

$$
LSB_{Size} = 0.01 * 2^{E[3:0]}
$$

$R[11:0]$ and $E[3:0]$ refer to the bit values that are held in the 'Fractional Result' and 'Exponent' fields of the OPT3001 Result register.

**2. What possible I2C addresses can be used by the OPT3001 Ambient Light Sensor? In a table, list the addresses in hexadecimal format and provide each pin connection. Refer to the [OPT3001 Datasheet](https://www.ti.com/lit/ds/symlink/opt3001.pdf?ts=1795598275466) in the Serial Bus Address section (7.3.4.1).**

The I2C address of the OPT3001 depends on which of 4 pins the ADDR pin is connected to: GND, VDD, SDA, or SCL. The following table shows the pin names and their associated binary and hex address values:

| Address Pin | Binary Address| Hex Address|
|-------------|---------------|------------|
| GND         | 1000100       | 0x44       |
| VDD         | 1000101       | 0x45       |
| SDA         | 1000110       | 0x46       |
| SCL         | 1000111       | 0x47       |



**3. What is a struct in C? What can it be used for? Provide an example of using a struct by writing a short program that defines a struct with two int members. Initialize the members of the struct with any values of your choice and print their values.**

A struct in C is a data type known as a structure. It can be used for creating a custom grouping of data/variables, which can house multiple different data types under a single name. It acts like a grouping that holds these individual items in one area of memory.


```c
#include <stdio.h>
#include <string.h>

struct TeamMember
    {

    int Age ;
    int Pay;

    };

int main()
{

    struct TeamMember Boss;
    struct TeamMember Intern;

    Boss.Age = 24;
    Boss.Pay = 0;

    Intern.Age = 14;
    Intern.Pay = 1000000;

    printf("Current CEO -- Age: %d  Pay: %d \n", Boss.Age,Boss.Pay);
    printf("Current Intern -- Age: %d  Pay: %d \n", Intern.Age,Intern.Pay);


    return 0;
}

```

This code should print out the following:

```
Current CEO -- Age: 24  Pay: 0
Current Intern -- Age: 14  Pay: 1000000
```

---
#### Lab Tasks

##### ***Task 1 - Initial Code Setup***

A majority of the driver code was provided and just needed to be implemented as called out in the lab documentation. Below is a quick summary of what was modified in the CCS project files.

|Folder Location: `Light_Detection/src/EUSCI_B1_I2C.c`| |
|---|---|
| `void EUSCI_B1_I2C_Init()` | Modified |
| `void EUSCI_B1_I2C_Send_A_Byte()` | Modified |
| `void EUSCI_B1_I2C_Send_Multiple_Bytes()` | Modified |
| `uint8_t EUSCI_B1_I2C_Receive_A_Byte()` | Modified |
| `void EUSCI_B1_I2C_Receive_Multiple_Bytes()` | Modified |

|Folder Location: `Light_Detection/src/OPT3001.c`| |
|---|---|
| `static void OPT3001_Write_Data()` | Modified |
| `static void OPT3001_Read_Data()` | Modified |
| `static void OPT3001_Write_Register()` | Modified |
| `static void OPT3001_Write_Configuration()` | Modified |
| `void OPT3001_Init()` | Modified |

|Folder Location: `Light_Detection/main.c`| |
|---|---|
| `int main()` | Updated |
| `void Controller_1()` | Implemented |
| `void Sample_Light_Sensor()` | Implemented |
| `void Timer_A1_Periodic_Task()` | Implemented |


With the initial code and drivers implemented, we can see that the serial output is printing the following to the terminal.

![SerialOutput](./Images/SerialReadOut.png)

This is a brief verification so that we can also connect 3 oscilloscope probes to observe the I2C transaction between the MSP432 LaunchPad and the OPT3001 light sensor. Below is the pin setup we used.

![OScopeSetup](./Images/OScope_Setup.png)

Following this setup, we were able to get the O-Scope shots seen below.

![I2CTransaction](./Images/IC2T_Transaction.jpeg)
![I2CFreq](./Images/Frequecy.jpg)

We can see a rough outline of the I2C transaction, where the top signal is the clock signal, the middle is the data line, and the bottom is the debug signal. When zoomed in, we were not able to get a clean image that would show the address `0x44`. The second image gives a brief view of the transaction, but its main purpose is displaying the frequency of the clock signal, where we can see that it has a clock frequency of around 227 kHz.


##### ***Task 2***
The second and main task of the lab was to implement a more complicated
algorithm for the `Controller_1` function that meets the following design requirements:

1. The speed of the motors should gradually increase as the measured light intensity increases.
2. The duty cycle for the motors should never be above 70%. In other words, the motors should not reach maximum speed if the lux value has reached the upper limit.
3. If the lux value is too low, then the motors should stop running. You must decide which threshold values are appropriate for your algorithm. You are welcome to implement new functions for your algorithm.

With that said, the following is the `Controller_1` function that was implemented:

```c
void Controller_1()
{

    const double LUX_MAX = 50000.0;
    const double MAX_DUTY = 10500.0;


    if (lux >= LUX_MAX)
    {


        Motor_Forward(MAX_DUTY, MAX_DUTY);

    }

    else if (lux >= LUX_THRESHOLD)
    {

        Duty_Cycle_Left = MAX_DUTY * (lux-LUX_THRESHOLD)/(LUX_MAX-LUX_THRESHOLD);
        Duty_Cycle_Right = MAX_DUTY * (lux-LUX_THRESHOLD)/(LUX_MAX-LUX_THRESHOLD);

        Motor_Forward(Duty_Cycle_Left, Duty_Cycle_Right);

    }

    else
    {
        Motor_Stop();
    }



}
```

The algorithm implemented in the `Controller_1` function is relatively simple. First, we measured the max reading the OPT3001 sensor was able to see (`LUX_MAX` = 50000 lux). From there, we also listed the 70% max duty cycle value that we are not supposed to surpass (`MAX_DUTY` = 10500, which is 70% of the 15000 PWM period). With these values, we can implement the scaling formula shown above, where we take the lux value and subtract the minimum threshold (`LUX_THRESHOLD` = 5000 lux) from it, then divide it by the total operating range of the algorithm, which is found by subtracting the minimum lux threshold from the max readable lux value. This gives us a ratio between 0 and 1 that we can multiply against the max duty cycle, which gives us a proportional duty cycle that gradually changes the motor speed. If the lux is below the threshold, the motors stop, and if the lux is at or above `LUX_MAX`, the duty cycle is capped at 70%.

Additionally, to close off this task, we are asked to include a video demo of this implementation.

Video Link: [Light Intensity Controller Demo](https://drive.google.com/drive/folders/1v-LxKISklWY71nW01OV2A8ujWtCw6MLn?usp=sharing)

---
#### Post-Lab
***Post-Lab Questions***

**1. What would happen to the shape of the SCL and SDA signals if the values of the pull-up resistors were significantly increased?**

If we were to increase the pull-up resistors, we would see a more rounded/longer rising edge on the clock and data signals.


**2. How can multiple peripheral devices use the same I2C bus? How does the main I2C controller know when to transmit or receive data from the peripheral device?**

Multiple devices can share the same I2C bus since each device uses a unique address that designates who is talking with it. Every transaction starts with the controller dropping the data line from its idle high state to a low state (the START condition), which is followed by the address of the device it wants to communicate with. The device it wants to communicate with sends back an acknowledgment by pulling the data line low, while all the other devices will not send an acknowledgment back and will leave the data line high. The controller knows whether to transmit or receive based on the R/W bit sent right after the address, where 0 means the controller writes data and 1 means the controller reads data.


**3. What are some advantages and disadvantages of using I2C? List at least three reasons for each.**

The main advantages are that only two wires (SDA and SCL) are needed, it uses acknowledgment of the data being received, and it uses specific addresses to communicate between devices, which ultimately leads to requiring less physical hardware. The disadvantages are that it requires longer communication time (i.e., slow data transfer), it can only communicate in one direction at a time, and it requires additional bits/data to be added to every data packet.

**4. Based on your results from the Procedure section, what was your measured SCL clock frequency? Is this value higher or lower than the expected SCL frequency? If there is a discrepancy between the measured and expected clock frequency values, explain why.**

The measured SCL clock frequency was approximately 227 kHz, which is lower than the expected 400 kHz. The discrepancy can be due to the pull-up resistor values being higher than needed, along with the extra capacitance from the breadboard, jumper wires, and oscilloscope probes. This would increase the rise time, as mentioned in Question 1. The additional rise time makes each clock period longer than it should be, which lowers the clock frequency.

## Known Issues or Limitations

The current lab configuration might have pull-up resistors that are too large, causing the clock frequency to display a lower value. Additionally, the algorithm for `Controller_1` can still be a bit choppy at times and can certainly be smoothed out with better choices of `LUX_MAX` and `LUX_THRESHOLD`.

## Author Contributions

Jamal B. helped with consulting and answering questions that came up during lab time. Code generated individually.


## References

1. MSP432P401R SimpleLink Microcontroller LaunchPad Development Kit User's Guide - [Link](https://docs.rs-online.com/3934/A700000006811369.pdf)

1. MSP432P401R Datasheet - [Link](https://www.ti.com/lit/ds/slas826e/slas826e.pdf)

1. MSP432P4xx SimpleLink Microcontrollers Technical Reference Manual - [Link](https://web.archive.org/web/20200402132841/http:/www.ti.com/lit/ug/slau356i/slau356i.pdf)