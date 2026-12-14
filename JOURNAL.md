---
title: "Wireless Split keyboard "
github: "https://github.com/jayadevtp1/Split_keyboard"
description: "I want a Wireless Split keyboard  , so I decided to build it and also I can add custom keys and new features in it. "
created_at: "2026-12-07"
total_time: "15h 12m"
---

# December 9, 2026: Schematic completed
<!-- fabricate:entry 5587 -->

Created 58 key split keyboard with 58 RGB led and 2 esp32 s3 zero as the mcu .A tp4056 module battery charging and if I want to connect both keyboard together i add a audio jack for better communication and conection.

I am thinking that can I use one PCB with single side for both right and left part . It will reduce the cost .

![](https://fabricate.hackclub-assets.com/6983cbc3c075cb4825edab041408b13ad71302a7a6519a30ce8972f7667649e8/image-png/115.png)

**Total time spent: 2h 30m**

# December 10, 2026: Routed pcb
<!-- fabricate:entry 5703 -->

PCB routing sucessful completed. I placed the left and right of the split keyboard in one PCB there occurs so may drc error some of the important error I solved .

![](https://fabricate.hackclub-assets.com/ce1448c356948dd676623a74d104ea45a9fa23216e281e91a355c213832e01ae/image-png/116.png)

**Total time spent: 4h**

# December 11, 2026: Cad works completely
<!-- fabricate:entry 5880 -->

Created a better and professional looking case for split keyboard is completed and also create dthe full fully assembled rendered keyboard in blender .

![](https://fabricate.hackclub-assets.com/b32d9c7e62fe28d61237ca95b8a6321b7c06f617100bda70400fb92e51c9a0af/image-png/120.png)
![](https://fabricate.hackclub-assets.com/d8957cb94d4325bbd99fb0ebc31cf9511e3aa36317acde06fe36a3c83369a10d/image-png/119.png)

**Total time spent: 5h**

# December 13, 2026: Solve some error and bom
<!-- fabricate:entry 6144 -->

Some some issues related to routing like placed diodes above the switches  solve that . Create bom file and added all file to the git . I think the project is completed.

![](https://fabricate.hackclub-assets.com/9b22ef074e3b9c0fd94eb2876780d99d5de97ba38b37c5c8c3ca78177b4d3064/image-png/image.png)

**Total time spent: 2h 30m**

# December 13, 2026 (entry 2): Firmware
<!-- fabricate:entry 6166 -->

Created a Firmware for the  split keyboard. Create Arduino code for both left and right esp32. The left works as  master and right as slave.left connect with device using Bluetooth hid .
![](https://fabricate.hackclub-assets.com/87ed359677a46d50f42f727eb1af8aaeb6cc6857ccf9665abac5ca1a5c3200ed/image-png/image.png)

![](https://fabricate.hackclub-assets.com/3069e0d65e8d9d56a80b247b3d86babda499b4e8ef52def64fa017c83f223097/image-jpeg/124.jpg)

**Total time spent: 1h 12m**
