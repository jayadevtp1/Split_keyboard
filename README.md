# Split keyboard
<img width="1152" height="568" alt="image" src="https://github.com/user-attachments/assets/51561366-51cf-4623-8f79-814607b7015d" />



<img width="990" height="640" alt="Screenshot from 2026-12-11 13-14-14" src="https://github.com/user-attachments/assets/b7f12e87-ee45-47eb-9cd6-a74b65860de2" />


## Keyboard Architecture

```mermaid
---
title: Split Keyboard Controller Flowchart
config:
  theme: dark
  themeCSS: |
    .flowchartTitleText {
      font-size: 24px !important;
      font-weight: bold !important;
      fill: #ffffff !important;
    }
  flowchart:
    curve: stepAfter
---
flowchart LR
    subgraph RightHalf ["RIGHT HALF — SECONDARY CONTROLLER"]
        direction TB
        R_Switches["⌨️ &nbsp; Right Key Matrix /<br/>Switches"]
        R_MCU["🔲 &nbsp; ESP32-S3-Zero<br/>Scans right switches &<br/>transmits key states"]
        R_Switches --> R_MCU
    end

    subgraph LeftHalf ["LEFT HALF — MAIN CONTROLLER"]
        direction TB
        L_Switches["⌨️ &nbsp; Left Key Matrix /<br/>Switches"]
        L_MCU["🔲 &nbsp; ESP32-S3-Zero<br/>Scans left switches &<br/>receives right-half data"]
        L_Switches --> L_MCU
    end

    Host["🖥️ &nbsp; Computer / Host<br/>PC"]

    R_MCU <-- "ESP-NOW Wireless<br/>2.4 GHz Wi-Fi radio<br/>No router required" --> L_MCU
    L_MCU -- "USB HID<br/>Keyboard output" --> Host

    %% Dark Theme Styling
    style RightHalf fill:#262930,stroke:#666bb2,stroke-width:2px,color:#e0e0e0
    style LeftHalf fill:#262930,stroke:#4db6ac,stroke-width:2px,color:#e0e0e0
    
    style R_Switches fill:#1e2024,stroke:#555555,stroke-width:1px,color:#e0e0e0
    style L_Switches fill:#1e2024,stroke:#555555,stroke-width:1px,color:#e0e0e0
    
    style R_MCU fill:#2b2f3a,stroke:#666bb2,stroke-width:2px,color:#e0e0e0
    style L_MCU fill:#263535,stroke:#4db6ac,stroke-width:2px,color:#e0e0e0
    style Host fill:#332b22,stroke:#d9822b,stroke-width:2px,color:#e0e0e0
    
    linkStyle default stroke:#a0a0a0,stroke-width:1.5px

```

## Core Features

| No. | Feature | Description |
| :--- | :--- | :--- |
| 1 | **Wireless Split Keyboard** | Two keyboard halves operate as one keyboard without a connecting cable. |
| 2 | **Dual ESP32-S3 Controllers** | Uses two ESP32-S3-Zero boards to control the left and right halves. |
| 3 | **ESP-NOW Communication** | Transfers key information wirelessly between controllers using 2.4 GHz Wi-Fi. |
| 4 | **USB HID Support** | Connects to a computer as a standard USB keyboard through the left controller. |
| 5 | **Independent Key Scanning** | Each ESP32 independently scans its own switch matrix. |
| 6 | **5 × 6 Key Matrix** | Supports up to 30 matrix positions per half. |
| 7 | **58 Mechanical Switches** | Supports 29 physical switches per half, according to the proposed layout. |
| 8 | **Custom Key Mapping** | Allows users to assign different functions to individual keys. |


<img width="992" height="800" alt="image" src="https://github.com/user-attachments/assets/dc92b4c3-df93-457b-8e68-b60165523935" />

<img width="2000" height="1647" alt="image" src="https://github.com/user-attachments/assets/452e8d25-450b-4b0f-8adc-41bc92b81b9b" />
