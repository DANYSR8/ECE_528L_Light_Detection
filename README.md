# ECE 528/L - Robotics and Embedded Systems with Lab
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Light Detection (I2C)

### Overview:


### Components Used:
The Light Detection (I2C) lab interfaces with the following:
* Pololu Gearmotor with Encoder - [Product Link](https://www.pololu.com/product/3675)
* OPT3001 Ambient Light Sensor - TI BP-BASSENSORSMKII BoosterPack - [Product Link](https://www.ti.com/tool/BP-BASSENSORSMKII)


### Analysis and Results: 


---
#### Pre-Lab 
***Prelab Questions***

**1. What is lux? What formula is used to calculate the lux measured by the OPT3001 Ambient Light Sensor] Refer to the [OPT3001 Datasheet](https://www.ti.com/lit/ds/symlink/opt3001.pdf?ts=1795598275466) in the Result Register section (7.6.1.1.1).**


**2. What possible I2C addresses can be used by the OPT3001 Ambient Light Sensor? In a table, list the addresses in hexadecimal format and provide each pin connection. Refer to the [OPT3001 Datasheet](https://www.ti.com/lit/ds/symlink/opt3001.pdf?ts=1795598275466) in the Serial Bus Address section (7.3.4.1).**



**3. What is a struct in C? What can it be used for? Provide an example of using a struct by writing a short program that defines a struct with two int members. Initialize the members of the struct with any values of your choice and print their values.**


---
#### Lab Tasks

##### ***Task 1***

##### ***Task 2***

---
#### Post-Lab
***Post-lab Questions***

**1. What would happen to the shape of the SCL and SDA signals if the values of the pull-up resistors were significantly increased?**



**2. How can multiple peripheral devices use the same I2C bus? How does the main I2C controller know when to transmit or receive data from the peripheral device?**


**3. What are some advantages and disadvantages of using I2C? List at least three reasons for each.**


**4. Based on your results from the Procedure section, what was your measured SCL clock frequency? Is this value higher or lower than the expected SCL frequency? If there is a discrepancy between the measured and expected clock frequency values, explain why.**