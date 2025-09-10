# Gas-Sensor - TGS-2602

In a project I worked on, I used a TGS-2602 sensor manufactured by Figaro. This sensor has the ability to detect various gases in the environment. This project was carried out to support the FI2271 - Sensor and Actuator Systems course. The sensor was tested by detecting hydrogen sulfide gas, conducted at Mount Tangkuban Parahu.

In this project, two microcontrollers were used because one of the microcontrollers failed while reading sensor data. Therefore, another available microcontroller was used to support the affected function. The Arduino was used as the microcontroller to read the output from the TGS-2602 sensor, then send the data to the ESP32 via serial communication. The ESP32 was then used to send the data obtained by the Arduino to the database via MQTT communication.
