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



<img width="1636" height="550" alt="image" src="https://github.com/user-attachments/assets/762907de-a64f-4d19-af96-ab3ec7b21a37" />



