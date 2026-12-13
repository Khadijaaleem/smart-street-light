# Smart Street Light

## My project

For this project, I made a small model of a smart street light using an Arduino Uno. The idea is to show how streetlights can save energy by changing their brightness depending on the surroundings.

I used a light sensor to check if it is dark and an ultrasonic sensor to detect an object nearby. In automatic mode, the lights are off when it is bright. When it is dark, they stay dim and become brighter if something comes within 20 cm of the sensor.

I also made a Node-RED dashboard where I can see the readings and control the lights. An IR remote can be used to change between automatic and manual mode.

## Target tier

I chose **Tier 2** for this project.

### Checklist

- [x] Two sensors: light sensor and ultrasonic sensor
- [x] Three LEDs that react to the sensor readings
- [x] Arduino sends data to Node-RED through the serial port
- [x] Node-RED checks the incoming message format
- [x] Dashboard shows readings, a chart and gauges
- [x] Dashboard shows an average and detection count
- [x] Dashboard has a darkness status and a reset button
- [x] Raw light level and relative light percentage are shown
- [x] IR remote is used as a third input
- [x] Dashboard controls the mode and manual brightness
- [x] Darkness threshold can be changed from the dashboard
- [x] Dashboard has two pages: Live monitoring and Settings
- [x] HTML and CSS are used for the dashboard heading
The IR remote and receiver are components I had not used in class.
## How my system works

### Automatic mode

- When the surroundings are bright, the lights turn off.
- When it is dark and an object is 20 cm or farther away, the lights are dim.
- When it is dark and an object is closer than 20 cm, the lights become bright.
- If the ultrasonic sensor gets no echo, the lights keep their previous brightness.

### Manual mode

In manual mode, the lights follow the brightness slider on the dashboard. The light sensor does not automatically turn them on or off.

## Dashboard statistics

The dashboard shows the **average of the last 10 light readings**. This makes it easier to see the general light level.

It also shows **objects detected**. This counts detection events when something approaches the distance sensor. The reset button clears the statistics so a new count can be started.

## Light percentage

The Arduino reads the light sensor as a number from **0 to 1023**. Node-RED converts it to a relative percentage using:

`raw light reading / 1023 × 100`

For example, a raw reading of about 512 is around 50%. This is a percentage of the Arduino reading range, not a measurement in lux.

## Components and software

### Hardware

- Arduino Uno
- Light-dependent resistor (LDR)
- Ultrasonic distance sensor
- IR receiver and remote
- Three LEDs and resistors
- Breadboard and jumper wires
- Cardboard for the model

### Software and libraries

- Arduino IDE
- IRremote Arduino library
- Node-RED 5.0.10
- FlowFuse Dashboard: `@flowfuse/node-red-dashboard` 1.38.0
- Serial nodes: `node-red-node-serialport` 2.0.3

The original `node-red-dashboard` 3.6.6 is also installed.

## How to run the project

1. Connect the Arduino Uno to the laptop using USB.
2. Open the Arduino sketch from the `arduino` folder and upload it.
3. Start Node-RED by typing `node-red` in Command Prompt.
4. Open `http://localhost:1880` in a browser.
5. Import the flow from the `node-red` folder if it is not already there.
6. Check the serial port settings. I used **COM3** and **9600 baud**, but the port can be different on another computer.
7. Deploy the flow and open `http://localhost:1880/dashboard`.

The Arduino IDE and Node-RED can both use the same serial port, but not at the same time. If the code cannot upload because the port is in use, I stop Node-RED, upload the code and then start Node-RED again.

## My process and reflection

I started by making the sensors and LEDs work with the Arduino. Then I added the Node-RED dashboard, statistics and controls. After that, I built the cardboard street model and attached the LEDs to the lamp posts.

One problem I had was that the Arduino code would not upload because the serial port was already being used by Node-RED. I solved it by stopping Node-RED while uploading the sketch.

The ultrasonic sensor sometimes gave unexpected readings because of its position on the model. I adjusted its position so it could detect objects better. I also noticed a delay in the dashboard readings. It improved during testing, but I would like to investigate it more.

If I did this project again, I would make the wiring neater and find a more secure way to attach the LED wires.

## Documentation

The `docs` folder contains my wiring diagram and photos of the model.

## Sources and tools

I used Arduino IDE, Node-RED, GitHub and ChatGPT while working on this project.
