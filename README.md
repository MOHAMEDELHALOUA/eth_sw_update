# eth_sw_update
a project for practicing sw update for MCUs like stm32 via ethernet from a single board computer (RPi3 in my case)

# Project overview
- Setup:

![project setup](items/project_overview.png)

# Testing And simulating the STM32 TCP client
1. **start the TCP server on Raspberry Pi**

Compile and run the c++ server:

```bash
cmake -S . -B build

cmake --build build

./build/rpi_server
```

You should see:
```
Waiting for STM32...
```

At this point, the server is listening on port 5000.

2. **Connect from another machine**

- First, find the server IP address:
```bash
hostname -I
```
- Install Netcat if necessary:
```bash
sudo apt install netcat-openbsd
```

- Connect to the server:
```
nc <server-IP-address> <port>
```

- Now type:
```
Hello server !
```

your server should display:
```
STM32 says: Hello server!
```
