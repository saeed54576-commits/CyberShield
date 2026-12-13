# CyberShield - Network Threat Simulation & Analysis

## Students

| Name | University ID |
|------|---------------|
| Saeid Ayman ELsaeid | 25030180 |
| Ahmed Ibrahim Hamed | 25030047 |
| Seif Eldin Mahmoud | 25030032 |

Supervisor: Dr. Shaimaa

## Description

CyberShield simulates attacks on a virtual network (1 router, 2 servers, 10 PCs), analyzes the generated events, detects suspicious behavior and reports alerts with a severity level.

The user chooses the attack type (DDoS, Port Scanning, Brute Force, Suspicious Traffic), the attacker, the target and the intensity. Everything is simulated inside the program; no real network is touched.

## Data Structures (implemented by hand)

| Structure | Used for |
|-----------|----------|
| Graph (adjacency list, BFS) | Network topology and attack spread |
| Hash Table (chaining, djb2) | Finding a device by IP |
| Queue | Incoming network events (FIFO) |
| Priority Queue (max-heap) | Alerts ordered by severity |
| Linked List | Full event log |
| Stack | Action history and Undo |

## Project Structure

```
CyberShield/
├── CMakeLists.txt
├── main.cpp
├── mainwindow.h / mainwindow.cpp / mainwindow.ui
├── core/     data structures and shared types
├── sim/      network simulator and attack simulator
├── engine/   detection engine
├── app/      controller (bridge between UI and logic)
└── gui/      network map widget and theme
```

## Requirements

- Qt 6.12.0 (Widgets), MinGW 64-bit kit
- CMake 3.16 or newer
- C++17 compiler
- Qt Creator (recommended)

## How to Run

1. Open Qt Creator, then File > Open File or Project, and select `CMakeLists.txt`.
2. Choose the kit **Desktop Qt 6.12.0 MinGW 64-bit** and press Configure Project.
3. Build (Build > Rebuild Project), then Run (Ctrl+R).
4. Open the **Attack Simulator** page, choose attack type, attacker, target and intensity, then press **Start Attack**.
5. Check **Network Map**, **Live Alerts**, **Attack History** and **Reports**.
6. Use **Undo Last Attack** or **Reset All** to go back.

## Documents

- `Project_Report.pdf`: report, test cases and screenshots
- `Presentation.pptx`: presentation
