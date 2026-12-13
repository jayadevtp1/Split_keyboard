# Split keyboard
<img width="1152" height="568" alt="image" src="https://github.com/user-attachments/assets/51561366-51cf-4623-8f79-814607b7015d" />



<img width="990" height="640" alt="Screenshot from 2026-12-11 13-14-14" src="https://github.com/user-attachments/assets/b7f12e87-ee45-47eb-9cd6-a74b65860de2" />


## Keyboard Architecture

```mermaid
flowchart LR
    subgraph RightHalf ["RIGHT HALF — SECONDARY CONTROLLER"]
        direction TB
        R_Switches["Right Key Matrix / Switches"]
        R_MCU["ESP32-S3-Zero<br/>(Scans right switches &<br/>transmits key states)"]
        R_Switches --> R_MCU
    end

    subgraph LeftHalf ["LEFT HALF — MAIN CONTROLLER"]
        direction TB
        L_Switches["Left Key Matrix / Switches"]
        L_MCU["ESP32-S3-Zero<br/>(Scans left switches &<br/>receives right-half data)"]
        L_Switches --> L_MCU
    end

    Host["Computer / Host PC"]

    R_MCU -- "ESP-NOW Wireless<br/>(2.4 GHz Wi-Fi radio,<br/>no router required)" --> L_MCU
    L_MCU -- "USB HID<br/>(Keyboard Output)" --> Host

    %% Styling
    style RightHalf fill:#f4f6f8,stroke:#5c6bc0,stroke-width:2px
    style LeftHalf fill:#f4f6f8,stroke:#26a69a,stroke-width:2px
    style R_MCU fill:#e8eaf6,stroke:#3f51b5,stroke-width:2px
    style L_MCU fill:#e0f2f1,stroke:#00897b,stroke-width:2px
    style Host fill:#fff3e0,stroke:#fb8c00,stroke-width:2px
```



<img width="992" height="800" alt="image" src="https://github.com/user-attachments/assets/dc92b4c3-df93-457b-8e68-b60165523935" />

<img width="2000" height="1647" alt="image" src="https://github.com/user-attachments/assets/452e8d25-450b-4b0f-8adc-41bc92b81b9b" />
